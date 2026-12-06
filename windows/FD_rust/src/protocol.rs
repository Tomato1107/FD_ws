//! FD 1.9.8.5 serial protocols, reconstructed from 0x414DE0..0x416350.
//! Modbus register data at this API is little-endian, as in FD host memory.
use serde::{Deserialize, Serialize};
use serialport::{ClearBuffer, DataBits, FlowControl, Parity, SerialPort, StopBits};
use std::{
    io::{self, Read, Write},
    time::{Duration, Instant},
};

#[derive(Clone, Copy, Debug, PartialEq, Eq, Serialize, Deserialize)]
pub enum Protocol {
    ScServo,
    Modbus,
    Pwm,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, Serialize, Deserialize)]
pub enum WriteMode {
    Normal,
    Sync,
    Deferred,
}

pub struct Bus {
    port: Box<dyn SerialPort>,
    pub protocol: Protocol,
    pub tx_bytes: u64,
    pub rx_bytes: u64,
    /// SCServo status flags describe device state, not packet integrity.
    pub last_status: u8,
    response_level: bool,
    timeout: Duration,
}

fn sc_id(id: u8, broadcast: bool) -> Result<(), String> {
    if id == 255 || (!broadcast && id == 254) {
        Err("SCServo requires ID 0..253, or 254 for broadcast writes".into())
    } else {
        Ok(())
    }
}

fn mb_id(id: u8, broadcast: bool) -> Result<(), String> {
    if id > 247 || (!broadcast && id == 0) {
        Err("Modbus requires ID 1..247, or 0 for broadcast writes".into())
    } else {
        Ok(())
    }
}

fn address_span(address: u16, count: usize, maximum: usize) -> Result<(), String> {
    if count == 0 || count > maximum + 1 || usize::from(address) > maximum + 1 - count {
        Err("Register range is empty or exceeds the protocol address space".into())
    } else {
        Ok(())
    }
}

/// 0x415B00: LENGTH includes instruction and checksum, not the header bytes.
pub fn sc_frame(id: u8, instruction: u8, parameters: &[u8]) -> Result<Vec<u8>, String> {
    sc_id(id, true)?;
    if parameters.len() > 253 {
        return Err("SCServo parameters exceed 253 bytes".into());
    }
    let mut frame = Vec::with_capacity(parameters.len() + 6);
    frame.extend_from_slice(&[255, 255, id, (parameters.len() + 2) as u8, instruction]);
    frame.extend_from_slice(parameters);
    frame.push(
        !frame[2..]
            .iter()
            .fold(0u8, |sum, byte| sum.wrapping_add(*byte)),
    );
    Ok(frame)
}

pub fn sc_read_frame(id: u8, address: u16, count: u16) -> Result<Vec<u8>, String> {
    sc_id(id, false)?;
    address_span(address, usize::from(count), 255)?;
    if count > 253 {
        return Err("SCServo reads are limited to 253 bytes".into());
    }
    sc_frame(id, 2, &[address as u8, count as u8])
}

pub fn sc_write_frame(
    id: u8,
    address: u16,
    data: &[u8],
    deferred: bool,
) -> Result<Vec<u8>, String> {
    address_span(address, data.len(), 255)?;
    if data.len() > 252 {
        return Err("SCServo writes are limited to 252 bytes".into());
    }
    let mut parameters = Vec::with_capacity(data.len() + 1);
    parameters.push(address as u8);
    parameters.extend_from_slice(data);
    sc_frame(id, if deferred { 4 } else { 3 }, &parameters)
}

/// 0x415BC0 sends the same data to each selected device.
pub fn sc_sync_frame(ids: &[u8], address: u16, data: &[u8]) -> Result<Vec<u8>, String> {
    address_span(address, data.len(), 255)?;
    if ids.is_empty() || data.len() > 250 || ids.len() > 251 / (data.len() + 1) {
        return Err("SCServo sync-write packet exceeds its one-byte length or has no IDs".into());
    }
    let mut parameters = Vec::with_capacity(2 + ids.len() * (data.len() + 1));
    parameters.extend_from_slice(&[address as u8, data.len() as u8]);
    for (index, &id) in ids.iter().enumerate() {
        sc_id(id, false)?;
        if ids[..index].contains(&id) {
            return Err("Sync-write IDs must be unique".into());
        }
        parameters.push(id);
        parameters.extend_from_slice(data);
    }
    sc_frame(254, 0x83, &parameters)
}

/// A valid response can carry nonzero device status; the caller must display it.
pub fn parse_sc_response(frame: &[u8], id: u8, count: usize) -> Result<(u8, Vec<u8>), String> {
    if count > 253 || frame.len() != count + 6 || frame[..2] != [255, 255] {
        return Err("SCServo response has an invalid header or length".into());
    }
    if frame[2] != id {
        return Err(format!(
            "SCServo response ID {} differs from {id}",
            frame[2]
        ));
    }
    if usize::from(frame[3]) != count + 2 {
        return Err("SCServo response length field does not match the request".into());
    }
    if frame[2..]
        .iter()
        .fold(0u8, |sum, byte| sum.wrapping_add(*byte))
        != 255
    {
        return Err("SCServo response checksum failed".into());
    }
    Ok((frame[4], frame[5..frame.len() - 1].to_vec()))
}

/// 0x414E50 without FD's final byte swap; wire CRC is low byte first.
pub fn crc16_modbus(bytes: &[u8]) -> u16 {
    let mut crc = 0xffffu16;
    for &byte in bytes {
        crc ^= u16::from(byte);
        for _ in 0..8 {
            crc = if crc & 1 != 0 {
                (crc >> 1) ^ 0xa001
            } else {
                crc >> 1
            };
        }
    }
    crc
}

fn mb_crc(mut frame: Vec<u8>) -> Vec<u8> {
    frame.extend_from_slice(&crc16_modbus(&frame).to_le_bytes());
    frame
}

pub fn modbus_read_frame(id: u8, address: u16, count: u16) -> Result<Vec<u8>, String> {
    mb_id(id, true)?;
    address_span(address, usize::from(count), 65535)?;
    // 0x414DE0 accepts at most 64 response bytes, including CRC.
    if count > 29 {
        return Err("FD Modbus reads are limited to 29 registers".into());
    }
    let [hi, lo] = address.to_be_bytes();
    let [ch, cl] = count.to_be_bytes();
    Ok(mb_crc(vec![id, 3, hi, lo, ch, cl]))
}

pub fn modbus_write_single_frame(id: u8, address: u16, value: u16) -> Result<Vec<u8>, String> {
    mb_id(id, true)?;
    let [ah, al] = address.to_be_bytes();
    let [vh, vl] = value.to_be_bytes();
    Ok(mb_crc(vec![id, 6, ah, al, vh, vl]))
}

/// Data contains little-endian pairs; function 16 sends each register big-endian.
pub fn modbus_write_frame(id: u8, address: u16, data: &[u8]) -> Result<Vec<u8>, String> {
    mb_id(id, true)?;
    if data.len() % 2 != 0 {
        return Err("Modbus data must contain complete 16-bit registers".into());
    }
    address_span(address, data.len() / 2, 65535)?;
    // Avoid FD's boundary overwrite when CRC is appended to 28-register frames.
    if data.len() > 54 {
        return Err("FD Modbus writes are limited to 27 registers per frame".into());
    }
    let [ah, al] = address.to_be_bytes();
    let mut frame = vec![id, 16, ah, al, 0, (data.len() / 2) as u8, data.len() as u8];
    for pair in data.chunks_exact(2) {
        frame.extend_from_slice(&[pair[1], pair[0]]);
    }
    Ok(mb_crc(frame))
}

fn check_modbus(frame: &[u8], id: u8, function: u8) -> Result<(), String> {
    if !(5..=64).contains(&frame.len()) {
        return Err("Modbus response length is outside 5..64 bytes".into());
    }
    let end = frame.len() - 2;
    if crc16_modbus(&frame[..end]) != u16::from_le_bytes([frame[end], frame[end + 1]]) {
        return Err("Modbus response CRC failed".into());
    }
    if id != 0 && frame[0] != id {
        return Err(format!("Modbus response ID {} differs from {id}", frame[0]));
    }
    if frame[1] == (function | 0x80) {
        if frame.len() != 5 {
            return Err("Modbus exception response has invalid length".into());
        }
        return Err(format!(
            "Modbus exception 0x{:02X} for function 0x{function:02X}",
            frame[2]
        ));
    }
    if frame[1] != function {
        return Err(format!(
            "Modbus response function 0x{:02X} differs from 0x{function:02X}",
            frame[1]
        ));
    }
    Ok(())
}

pub fn parse_modbus_read(frame: &[u8], id: u8, count: u16) -> Result<Vec<u8>, String> {
    check_modbus(frame, id, 3)?;
    let bytes = usize::from(count) * 2;
    if count == 0 || count > 29 || frame.len() != bytes + 5 || usize::from(frame[2]) != bytes {
        return Err(
            "Modbus response byte count does not match the requested register count".into(),
        );
    }
    let mut data = Vec::with_capacity(bytes);
    for pair in frame[3..3 + bytes].chunks_exact(2) {
        data.extend_from_slice(&[pair[1], pair[0]]);
    }
    Ok(data)
}

pub fn parse_modbus_ack(frame: &[u8], request: &[u8]) -> Result<(), String> {
    if request.len() < 8 || ![6, 16].contains(&request[1]) {
        return Err("Invalid Modbus write request".into());
    }
    check_modbus(frame, request[0], request[1])?;
    if frame.len() != 8 || frame[..6] != request[..6] {
        return Err(
            "Modbus acknowledgement does not echo the requested address and value/count".into(),
        );
    }
    Ok(())
}

fn parity(value: u8) -> Result<Parity, String> {
    match value {
        0 => Ok(Parity::None),
        1 => Ok(Parity::Odd),
        2 => Ok(Parity::Even),
        _ => Err("Parity must be 0 (none), 1 (odd), or 2 (even)".into()),
    }
}

#[cfg(windows)]
fn registry_port_names(mut read: impl FnMut(u32) -> Result<Option<String>, ()>) -> Vec<String> {
    let mut names = Vec::new();
    for index in 0..u32::MAX {
        match read(index) {
            Ok(Some(name)) => names.push(name),
            Ok(None) => {}
            Err(()) => break,
        }
    }
    // Original 0x405570/0x405D00 insert each registry entry at combo index zero.
    names.reverse();
    names
}

#[cfg(windows)]
fn prefer_single_usb(mut ports: Vec<String>, usb: impl IntoIterator<Item = String>) -> Vec<String> {
    let candidates = usb
        .into_iter()
        .filter(|name| ports.contains(name))
        .collect::<std::collections::BTreeSet<_>>();
    if candidates.len() == 1 {
        let name = candidates.into_iter().next().unwrap();
        let index = ports.iter().position(|port| port == &name).unwrap();
        ports.remove(index);
        ports.insert(0, name);
    }
    ports
}

#[cfg(windows)]
fn registry_port_label(kind: u32, value: &[u16]) -> Option<String> {
    if kind != windows_sys::Win32::System::Registry::REG_SZ {
        return None;
    }
    let end = value
        .iter()
        .position(|&unit| unit == 0)
        .unwrap_or(value.len());
    String::from_utf16(&value[..end])
        .ok()
        .filter(|name| !name.is_empty())
}

#[cfg(windows)]
fn registry_ports(root: windows_sys::Win32::System::Registry::HKEY, path: &str) -> Vec<String> {
    use std::ptr::{null, null_mut};
    use windows_sys::Win32::{Foundation::*, System::Registry::*};
    struct Key(HKEY);
    impl Drop for Key {
        fn drop(&mut self) {
            unsafe {
                RegCloseKey(self.0);
            }
        }
    }
    let path: Vec<u16> = path.encode_utf16().chain(Some(0)).collect();
    let mut key = null_mut();
    if unsafe { RegOpenKeyExW(root, path.as_ptr(), 0, KEY_READ, &mut key) } != ERROR_SUCCESS {
        return Vec::new();
    }
    let key = Key(key);
    let mut value_name = vec![0u16; 256];
    let mut data = vec![0u16; 128];
    registry_port_names(|index| loop {
        let mut name_len = value_name.len() as u32;
        let mut data_len = (data.len() * 2) as u32;
        let mut kind = 0;
        let status = unsafe {
            RegEnumValueW(
                key.0,
                index,
                value_name.as_mut_ptr(),
                &mut name_len,
                null(),
                &mut kind,
                data.as_mut_ptr().cast(),
                &mut data_len,
            )
        };
        if status == ERROR_MORE_DATA {
            value_name.resize(value_name.len() * 2, 0);
            data.resize((data_len as usize).div_ceil(2).max(data.len() * 2), 0);
            continue;
        }
        if status != ERROR_SUCCESS {
            return Err(());
        }
        if data_len % 2 != 0 {
            return Ok(None);
        }
        return Ok(registry_port_label(kind, &data[..data_len as usize / 2]));
    })
}

#[cfg(windows)]
pub fn ports() -> Vec<String> {
    let names = registry_ports(
        windows_sys::Win32::System::Registry::HKEY_LOCAL_MACHINE,
        r"HARDWARE\DEVICEMAP\SERIALCOMM",
    );
    let usb = serialport::available_ports()
        .unwrap_or_default()
        .into_iter()
        .filter(|port| matches!(port.port_type, serialport::SerialPortType::UsbPort(_)))
        .map(|port| port.port_name);
    prefer_single_usb(names, usb)
}

#[cfg(not(windows))]
pub fn ports() -> Vec<String> {
    let mut ports = serialport::available_ports()
        .unwrap_or_default()
        .into_iter()
        .map(|p| p.port_name)
        .collect::<Vec<_>>();
    ports.sort_by(|a, b| {
        let number = |s: &str| s.strip_prefix("COM").and_then(|v| v.parse::<u32>().ok());
        match (number(a), number(b)) {
            (Some(a), Some(b)) => a.cmp(&b),
            _ => a.cmp(b),
        }
    });
    ports.dedup();
    ports
}

impl Bus {
    pub fn open(
        name: &str,
        baud: u32,
        parity_value: u8,
        timeout_ms: u64,
        protocol: Protocol,
    ) -> Result<Self, String> {
        if baud == 0 {
            return Err("Baud rate must be positive".into());
        }
        // 0x415530 adds a baud-dependent allowance to the configured timeout.
        let timeout =
            Duration::from_millis(timeout_ms.saturating_add(0x157c00 / u64::from(baud)).max(1));
        let port = serialport::new(name, baud)
            .data_bits(DataBits::Eight)
            .stop_bits(StopBits::One)
            .flow_control(FlowControl::None)
            .parity(parity(parity_value)?)
            .timeout(timeout)
            .open()
            .map_err(|e| format!("Cannot open {name}: {e}"))?;
        let mut bus = Self::from_port(port, protocol);
        bus.set_dtr(true)?;
        bus.set_rts(false)?;
        bus.port
            .clear(ClearBuffer::All)
            .map_err(|e| e.to_string())?;
        Ok(bus)
    }

    /// Accept an already configured port, including a scripted peer for tests.
    pub fn from_port(port: Box<dyn SerialPort>, protocol: Protocol) -> Self {
        let timeout = port.timeout().max(Duration::from_millis(1));
        Self {
            port,
            protocol,
            tx_bytes: 0,
            rx_bytes: 0,
            last_status: 0,
            response_level: true,
            timeout,
        }
    }

    pub fn set_response_level(&mut self, enabled: bool) {
        self.response_level = enabled;
    }
    pub fn baud(&self) -> Result<u32, String> {
        self.port.baud_rate().map_err(|e| e.to_string())
    }
    pub fn parity(&self) -> Result<u8, String> {
        self.port
            .parity()
            .map(|v| match v {
                Parity::None => 0,
                Parity::Odd => 1,
                Parity::Even => 2,
            })
            .map_err(|e| e.to_string())
    }
    pub fn timeout_ms(&self) -> u64 {
        self.timeout.as_millis().min(u128::from(u64::MAX)) as u64
    }
    pub fn set_baud(&mut self, baud: u32) -> Result<(), String> {
        if baud == 0 {
            return Err("Baud rate must be positive".into());
        }
        self.port.set_baud_rate(baud).map_err(|e| e.to_string())
    }
    pub fn set_parity(&mut self, value: u8) -> Result<(), String> {
        self.port
            .set_parity(parity(value)?)
            .map_err(|e| e.to_string())
    }
    pub fn set_timeout(&mut self, milliseconds: u64) -> Result<(), String> {
        let timeout = Duration::from_millis(milliseconds.max(1));
        self.port.set_timeout(timeout).map_err(|e| e.to_string())?;
        self.timeout = timeout;
        Ok(())
    }
    pub fn set_dtr(&mut self, asserted: bool) -> Result<(), String> {
        self.port
            .write_data_terminal_ready(asserted)
            .map_err(|e| e.to_string())
    }
    pub fn set_rts(&mut self, asserted: bool) -> Result<(), String> {
        self.port
            .write_request_to_send(asserted)
            .map_err(|e| e.to_string())
    }
    pub fn clear_rx(&mut self) -> Result<(), String> {
        self.port
            .clear(ClearBuffer::Input)
            .map_err(|e| e.to_string())
    }

    /// A timeout returns zero; disconnected ports and other I/O failures return Err.
    pub fn read_raw(&mut self, buffer: &mut [u8]) -> Result<usize, String> {
        match self.port.read(buffer) {
            Ok(size) => {
                self.rx_bytes = self.rx_bytes.saturating_add(size as u64);
                Ok(size)
            }
            Err(e)
                if matches!(
                    e.kind(),
                    io::ErrorKind::TimedOut | io::ErrorKind::WouldBlock
                ) =>
            {
                Ok(0)
            }
            Err(e) => Err(format!("Serial read failed: {e}")),
        }
    }

    pub fn write_raw(&mut self, mut bytes: &[u8]) -> Result<(), String> {
        let start = Instant::now();
        while !bytes.is_empty() {
            if start.elapsed() >= self.timeout {
                return Err("Serial write timed out".into());
            }
            match self.port.write(bytes) {
                Ok(0) => return Err("Serial write returned zero bytes".into()),
                Ok(size) => {
                    self.tx_bytes = self.tx_bytes.saturating_add(size as u64);
                    bytes = &bytes[size..];
                }
                Err(e) if e.kind() == io::ErrorKind::Interrupted => continue,
                Err(e) => return Err(format!("Serial write failed: {e}")),
            }
        }
        self.port
            .flush()
            .map_err(|e| format!("Serial flush failed: {e}"))
    }

    fn read_until(&mut self, buffer: &mut [u8], start: Instant) -> Result<(), String> {
        let mut used = 0;
        while used < buffer.len() {
            let remaining = self
                .timeout
                .checked_sub(start.elapsed())
                .filter(|d| !d.is_zero())
                .ok_or_else(|| {
                    format!(
                        "Serial response timed out after {used}/{} bytes",
                        buffer.len()
                    )
                })?;
            self.port
                .set_timeout(remaining.max(Duration::from_millis(1)))
                .map_err(|e| e.to_string())?;
            let received = self.read_raw(&mut buffer[used..]);
            let restored = self
                .port
                .set_timeout(self.timeout)
                .map_err(|e| e.to_string());
            let size = received?;
            restored?;
            if size == 0 {
                return Err(format!(
                    "Serial response timed out after {used}/{} bytes",
                    buffer.len()
                ));
            }
            used += size;
        }
        Ok(())
    }

    fn sc_response(&mut self, id: u8, count: usize) -> Result<Vec<u8>, String> {
        let start = Instant::now();
        let mut previous = 0;
        // The original searches indefinitely through noise; impose a finite search.
        for _ in 0..4096 {
            let mut byte = [0];
            self.read_until(&mut byte, start)?;
            if previous == 255 && byte[0] == 255 {
                let mut header = [0; 2];
                self.read_until(&mut header, start)?;
                if header[1] < 2 {
                    return Err("SCServo response has an invalid length".into());
                }
                let mut frame = vec![255, 255, header[0], header[1]];
                frame.resize(usize::from(header[1]) + 4, 0);
                self.read_until(&mut frame[4..], start)?;
                // Action has no required ACK. A valid late empty ACK can race the
                // next read; consume it without treating it as register data.
                if count > 0 && header[1] == 2 && parse_sc_response(&frame, id, 0)?.0 == 0 {
                    previous = 0;
                    continue;
                }
                let (status, data) = parse_sc_response(&frame, id, count)?;
                self.last_status = status;
                return Ok(data);
            }
            previous = byte[0];
        }
        Err("SCServo response header was not found within 4096 bytes".into())
    }

    fn mb_response(&mut self) -> Result<Vec<u8>, String> {
        let start = Instant::now();
        let mut header = [0; 3];
        self.read_until(&mut header, start)?;
        let length = if header[1] & 0x80 != 0 {
            5
        } else {
            match header[1] {
                3 => usize::from(header[2]) + 5,
                6 | 16 => 8,
                _ => return Err("Unsupported Modbus response function".into()),
            }
        };
        if !(5..=64).contains(&length) {
            return Err("Modbus response exceeds FD's 64-byte capacity".into());
        }
        let mut frame = header.to_vec();
        frame.resize(length, 0);
        self.read_until(&mut frame[3..], start)?;
        Ok(frame)
    }

    pub fn read(&mut self, id: u8, address: u16, count: u16) -> Result<Vec<u8>, String> {
        let frame = match self.protocol {
            Protocol::Modbus => modbus_read_frame(id, address, count)?,
            _ => sc_read_frame(id, address, count)?,
        };
        self.clear_rx()?;
        self.write_raw(&frame)?;
        if self.protocol == Protocol::Modbus {
            parse_modbus_read(&self.mb_response()?, id, count)
        } else {
            self.sc_response(id, usize::from(count))
        }
    }

    pub fn write(
        &mut self,
        id: u8,
        address: u16,
        data: &[u8],
        mode: WriteMode,
    ) -> Result<(), String> {
        if mode == WriteMode::Sync {
            return self.sync_write(&[id], address, data);
        }
        if self.protocol == Protocol::Modbus {
            if mode == WriteMode::Deferred {
                return Err("Modbus does not support SCServo deferred writes".into());
            }
            let frame = if data.len() == 2 {
                modbus_write_single_frame(id, address, u16::from_le_bytes([data[0], data[1]]))?
            } else {
                modbus_write_frame(id, address, data)?
            };
            return self.mb_write(&frame);
        }
        let frame = sc_write_frame(id, address, data, mode == WriteMode::Deferred)?;
        self.clear_rx()?;
        self.write_raw(&frame)?;
        if id != 254 && self.response_level {
            self.sc_response(id, 0)?;
        }
        Ok(())
    }

    /// Force function 16 even for one register, for FD parameter bulk-write paths.
    pub fn write_registers(&mut self, id: u8, address: u16, data: &[u8]) -> Result<(), String> {
        if self.protocol != Protocol::Modbus {
            return Err("write_registers requires Modbus".into());
        }
        self.mb_write(&modbus_write_frame(id, address, data)?)
    }

    fn mb_write(&mut self, frame: &[u8]) -> Result<(), String> {
        self.clear_rx()?;
        self.write_raw(frame)?;
        if frame[0] != 0 {
            parse_modbus_ack(&self.mb_response()?, frame)?;
        }
        Ok(())
    }

    pub fn sync_write(&mut self, ids: &[u8], address: u16, data: &[u8]) -> Result<(), String> {
        if self.protocol == Protocol::Modbus {
            return Err("Modbus does not support SCServo sync-write packets".into());
        }
        let frame = sc_sync_frame(ids, address, data)?;
        self.clear_rx()?;
        self.write_raw(&frame)
    }

    pub fn action(&mut self, id: u8) -> Result<(), String> {
        self.command(id, 5)
    }

    pub fn command(&mut self, id: u8, instruction: u8) -> Result<(), String> {
        if self.protocol == Protocol::Modbus {
            if instruction != 65 {
                return Err("Only the observed Modbus boot command 0x41 is supported here".into());
            }
            mb_id(id, true)?;
            self.clear_rx()?;
            return self.write_raw(&mb_crc(vec![id, 65]));
        }
        if ![1, 5, 6, 8, 9, 11, 13].contains(&instruction) {
            return Err("Unsupported parameterless SCServo instruction".into());
        }
        let frame = sc_frame(id, instruction, &[])?;
        self.clear_rx()?;
        self.write_raw(&frame)?;
        if [1, 6, 9, 11].contains(&instruction) && id != 254 && self.response_level {
            self.sc_response(id, 0)?;
        }
        Ok(())
    }
}

impl crate::firmware::FirmwareTransport for Bus {
    fn settings(&self) -> Result<crate::firmware::SerialSettings, String> {
        Ok(crate::firmware::SerialSettings {
            baud: self.baud()?,
            parity: self.parity()?,
            timeout_ms: self.timeout_ms(),
        })
    }
    fn configure(&mut self, settings: crate::firmware::SerialSettings) -> Result<(), String> {
        self.set_baud(settings.baud)?;
        self.set_parity(settings.parity)?;
        self.set_timeout(settings.timeout_ms)
    }
    fn boot_command(&mut self, mode: crate::firmware::FirmwareMode, id: u8) -> Result<(), String> {
        use crate::firmware::FirmwareMode;
        let frame = match mode {
            FirmwareMode::Bus => sc_frame(id, 8, &[])?,
            FirmwareMode::Pwm => sc_frame(254, 13, &[])?,
            FirmwareMode::Modbus => {
                mb_id(id, true)?;
                mb_crc(vec![id, 65])
            }
            FirmwareMode::Open => {
                return Err("Open bootloaders use DTR/RTS entry, not a packet".into())
            }
        };
        self.clear_rx()?;
        self.write_raw(&frame)
    }
    fn set_dtr(&mut self, asserted: bool) -> Result<(), String> {
        Bus::set_dtr(self, asserted)
    }
    fn set_rts(&mut self, asserted: bool) -> Result<(), String> {
        Bus::set_rts(self, asserted)
    }
    fn clear_rx(&mut self) -> Result<(), String> {
        Bus::clear_rx(self)
    }
    fn read_byte(&mut self) -> Result<Option<u8>, String> {
        let mut byte = [0];
        Ok(if self.read_raw(&mut byte)? == 1 {
            Some(byte[0])
        } else {
            None
        })
    }
    fn exchange(&mut self, data: &[u8], pwm: bool) -> Result<u8, String> {
        self.clear_rx()?;
        self.write_raw(data)?;
        let mut response = vec![0; if pwm { 7 } else { 1 }];
        self.read_until(&mut response, Instant::now())?;
        // 0x40EA10 extracts byte 5 but establishes no wrapper checksum semantics.
        Ok(response[if pwm { 5 } else { 0 }])
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn original_scservo_golden_frames() {
        assert_eq!(
            sc_read_frame(1, 56, 2).unwrap(),
            [255, 255, 1, 4, 2, 56, 2, 190]
        );
        assert_eq!(
            sc_write_frame(1, 42, &[0, 8], false).unwrap(),
            [255, 255, 1, 5, 3, 42, 0, 8, 196]
        );
        assert_eq!(
            sc_write_frame(1, 42, &[0, 8], true).unwrap(),
            [255, 255, 1, 5, 4, 42, 0, 8, 195]
        );
        assert_eq!(sc_frame(254, 5, &[]).unwrap(), [255, 255, 254, 2, 5, 250]);
        assert_eq!(sc_frame(254, 13, &[]).unwrap(), [255, 255, 254, 2, 13, 242]);
        assert_eq!(
            sc_sync_frame(&[1, 2], 42, &[0, 8]).unwrap(),
            [255, 255, 254, 10, 131, 42, 2, 1, 0, 8, 2, 0, 8, 53]
        );
    }

    #[test]
    fn scservo_rejects_invalid_packets_and_preserves_status() {
        let frame = sc_frame(1, 0x20, &[0x34, 0x12]).unwrap();
        assert_eq!(
            parse_sc_response(&frame, 1, 2).unwrap(),
            (0x20, vec![0x34, 0x12])
        );
        assert!(parse_sc_response(&frame, 2, 2).is_err());
        assert!(parse_sc_response(&frame, 1, 1).is_err());
        for length in 0..frame.len() {
            assert!(parse_sc_response(&frame[..length], 1, 2).is_err());
        }
        for index in 0..frame.len() {
            let mut broken = frame.clone();
            broken[index] ^= 1;
            assert!(parse_sc_response(&broken, 1, 2).is_err());
        }
        assert!(sc_read_frame(254, 0, 1).is_err());
        assert!(sc_read_frame(1, 255, 2).is_err());
        assert!(sc_sync_frame(&[1, 1], 42, &[0, 8]).is_err());
        assert!(sc_sync_frame(&[1; 128], 0, &[0]).is_err());
        assert!(sc_write_frame(1, 0, &[0; 253], false).is_err());
        assert!(sc_write_frame(1, 0, &[0; 252], false).is_ok());
    }

    #[test]
    fn original_modbus_golden_frames() {
        assert_eq!(crc16_modbus(b"123456789"), 0x4b37);
        assert_eq!(
            modbus_read_frame(1, 0, 10).unwrap(),
            [1, 3, 0, 0, 0, 10, 197, 205]
        );
        assert_eq!(
            modbus_write_single_frame(1, 1, 3).unwrap(),
            [1, 6, 0, 1, 0, 3, 152, 11]
        );
        assert_eq!(
            modbus_write_frame(1, 1, &[10, 0, 2, 1]).unwrap(),
            [1, 16, 0, 1, 0, 2, 4, 0, 10, 1, 2, 146, 48]
        );
        assert!(modbus_read_frame(0, 0, 1).is_ok()); // Original discovery accepts any replying ID.
        assert!(modbus_read_frame(1, 0, 30).is_err());
        assert!(modbus_read_frame(1, 65535, 2).is_err());
        assert!(modbus_write_frame(1, 0, &[0; 56]).is_err());
        assert!(modbus_write_frame(1, 0, &[0; 54]).is_ok());
    }

    #[test]
    fn modbus_checks_echo_count_crc_function_and_exceptions() {
        let response = mb_crc(vec![1, 3, 4, 0x12, 0x34, 0x56, 0x78]);
        assert_eq!(
            parse_modbus_read(&response, 1, 2).unwrap(),
            [0x34, 0x12, 0x78, 0x56]
        );
        assert!(parse_modbus_read(&response, 1, 1).is_err());
        assert!(parse_modbus_read(&response, 2, 2).is_err());
        assert!(parse_modbus_read(&mb_crc(vec![1, 4, 4, 0, 0, 0, 0]), 1, 2).is_err());
        assert!(parse_modbus_read(&mb_crc(vec![1, 0x83, 2]), 1, 2)
            .unwrap_err()
            .contains("exception 0x02"));
        for length in 0..response.len() {
            assert!(parse_modbus_read(&response[..length], 1, 2).is_err());
        }
        for index in 0..response.len() {
            let mut bad = response.clone();
            bad[index] ^= 1;
            assert!(parse_modbus_read(&bad, 1, 2).is_err());
        }
        let request = modbus_write_frame(1, 128, &[0, 8, 1, 0]).unwrap();
        assert!(parse_modbus_ack(&mb_crc(request[..6].to_vec()), &request).is_ok());
        let mut bad_echo = request[..6].to_vec();
        bad_echo[3] ^= 1;
        assert!(parse_modbus_ack(&mb_crc(bad_echo), &request).is_err());
    }
}

#[cfg(test)]
#[path = "protocol_tests.rs"]
mod io_tests;
