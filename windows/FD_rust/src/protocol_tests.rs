use super::*;
use std::{
    collections::VecDeque,
    sync::{Arc, Mutex},
};

#[derive(Default)]
struct State {
    received: VecDeque<u8>,
    replies: VecDeque<Vec<u8>>,
    sent: Vec<u8>,
    reads: usize,
    clears: usize,
    flushes: usize,
    dtr: bool,
    rts: bool,
}

#[derive(Clone)]
struct Peer {
    state: Arc<Mutex<State>>,
    timeout: Duration,
    baud: u32,
    parity: Parity,
}

impl Read for Peer {
    fn read(&mut self, buffer: &mut [u8]) -> io::Result<usize> {
        let mut state = self.state.lock().unwrap();
        state.reads += 1;
        if buffer.is_empty() {
            return Ok(0);
        }
        match state.received.pop_front() {
            Some(byte) => {
                buffer[0] = byte;
                Ok(1)
            }
            None => Err(io::Error::new(io::ErrorKind::TimedOut, "script ended")),
        }
    }
}
impl Write for Peer {
    fn write(&mut self, data: &[u8]) -> io::Result<usize> {
        let count = data.len().min(3);
        self.state
            .lock()
            .unwrap()
            .sent
            .extend_from_slice(&data[..count]);
        Ok(count)
    }
    fn flush(&mut self) -> io::Result<()> {
        let mut state = self.state.lock().unwrap();
        state.flushes += 1;
        if let Some(reply) = state.replies.pop_front() {
            state.received.extend(reply);
        }
        Ok(())
    }
}
impl SerialPort for Peer {
    fn name(&self) -> Option<String> {
        Some("scripted-peer".into())
    }
    fn baud_rate(&self) -> serialport::Result<u32> {
        Ok(self.baud)
    }
    fn data_bits(&self) -> serialport::Result<DataBits> {
        Ok(DataBits::Eight)
    }
    fn flow_control(&self) -> serialport::Result<FlowControl> {
        Ok(FlowControl::None)
    }
    fn parity(&self) -> serialport::Result<Parity> {
        Ok(self.parity)
    }
    fn stop_bits(&self) -> serialport::Result<StopBits> {
        Ok(StopBits::One)
    }
    fn timeout(&self) -> Duration {
        self.timeout
    }
    fn set_baud_rate(&mut self, value: u32) -> serialport::Result<()> {
        self.baud = value;
        Ok(())
    }
    fn set_data_bits(&mut self, _: DataBits) -> serialport::Result<()> {
        Ok(())
    }
    fn set_flow_control(&mut self, _: FlowControl) -> serialport::Result<()> {
        Ok(())
    }
    fn set_parity(&mut self, value: Parity) -> serialport::Result<()> {
        self.parity = value;
        Ok(())
    }
    fn set_stop_bits(&mut self, _: StopBits) -> serialport::Result<()> {
        Ok(())
    }
    fn set_timeout(&mut self, value: Duration) -> serialport::Result<()> {
        self.timeout = value;
        Ok(())
    }
    fn write_request_to_send(&mut self, value: bool) -> serialport::Result<()> {
        self.state.lock().unwrap().rts = value;
        Ok(())
    }
    fn write_data_terminal_ready(&mut self, value: bool) -> serialport::Result<()> {
        self.state.lock().unwrap().dtr = value;
        Ok(())
    }
    fn read_clear_to_send(&mut self) -> serialport::Result<bool> {
        Ok(false)
    }
    fn read_data_set_ready(&mut self) -> serialport::Result<bool> {
        Ok(false)
    }
    fn read_ring_indicator(&mut self) -> serialport::Result<bool> {
        Ok(false)
    }
    fn read_carrier_detect(&mut self) -> serialport::Result<bool> {
        Ok(false)
    }
    fn bytes_to_read(&self) -> serialport::Result<u32> {
        Ok(self.state.lock().unwrap().received.len() as u32)
    }
    fn bytes_to_write(&self) -> serialport::Result<u32> {
        Ok(0)
    }
    fn clear(&self, _: ClearBuffer) -> serialport::Result<()> {
        let mut state = self.state.lock().unwrap();
        state.received.clear();
        state.clears += 1;
        Ok(())
    }
    fn try_clone(&self) -> serialport::Result<Box<dyn SerialPort>> {
        Ok(Box::new(self.clone()))
    }
    fn set_break(&self) -> serialport::Result<()> {
        Ok(())
    }
    fn clear_break(&self) -> serialport::Result<()> {
        Ok(())
    }
}
fn bus(protocol: Protocol, replies: Vec<Vec<u8>>) -> (Bus, Arc<Mutex<State>>) {
    let state = Arc::new(Mutex::new(State {
        replies: replies.into(),
        ..State::default()
    }));
    let peer = Peer {
        state: state.clone(),
        timeout: Duration::from_millis(50),
        baud: 115200,
        parity: Parity::None,
    };
    (Bus::from_port(Box::new(peer), protocol), state)
}

#[test]
fn fragmented_reads_and_writes_preserve_status_and_counters() {
    let mut response = vec![0, 1, 0xff, 0];
    response.extend(sc_frame(1, 0x20, &[0x34, 0x12]).unwrap());
    let (mut bus, state) = bus(Protocol::ScServo, vec![response]);
    assert_eq!(bus.read(1, 56, 2).unwrap(), [0x34, 0x12]);
    assert_eq!(bus.last_status, 0x20);
    assert_eq!(bus.tx_bytes, 8);
    assert_eq!(bus.rx_bytes, 12);
    assert_eq!(state.lock().unwrap().sent, [255, 255, 1, 4, 2, 56, 2, 190]);
    assert_eq!(bus.port.timeout(), Duration::from_millis(50));
}

#[test]
fn write_ack_broadcast_and_response_disabled_behavior() {
    let (mut bus, state) = bus(Protocol::Pwm, vec![sc_frame(1, 0, &[]).unwrap()]);
    bus.write(1, 42, &[0, 8], WriteMode::Deferred).unwrap();
    let reads = state.lock().unwrap().reads;
    bus.write(254, 42, &[0, 8], WriteMode::Normal).unwrap();
    bus.action(254).unwrap();
    bus.command(254, 13).unwrap();
    bus.sync_write(&[1, 2], 42, &[0, 8]).unwrap();
    bus.set_response_level(false);
    bus.write(1, 42, &[0, 8], WriteMode::Normal).unwrap();
    assert_eq!(state.lock().unwrap().reads, reads);
}

#[test]
fn modbus_streaming_exception_broadcast_and_echo() {
    let (mut bus, state) = bus(
        Protocol::Modbus,
        vec![
            mb_crc(vec![1, 3, 4, 0x12, 0x34, 0x56, 0x78]),
            modbus_write_single_frame(1, 128, 2048).unwrap(),
            mb_crc(vec![1, 0x83, 2]),
        ],
    );
    assert_eq!(bus.read(1, 0, 2).unwrap(), [0x34, 0x12, 0x78, 0x56]);
    bus.write(1, 128, &[0, 8], WriteMode::Normal).unwrap();
    assert!(bus
        .read(1, 65535, 1)
        .unwrap_err()
        .contains("exception 0x02"));
    let reads = state.lock().unwrap().reads;
    bus.write(0, 128, &[0, 8], WriteMode::Normal).unwrap();
    assert_eq!(state.lock().unwrap().reads, reads);
}

#[test]
fn timeouts_and_bad_arguments_do_not_hang_or_write() {
    let (mut bus, state) = bus(Protocol::ScServo, vec![]);
    assert!(bus.read(1, 0, 0).is_err());
    assert!(bus.write(255, 0, &[1], WriteMode::Normal).is_err());
    assert!(state.lock().unwrap().sent.is_empty());
    assert!(bus.read(1, 0, 1).unwrap_err().contains("timed out"));
    assert_eq!(bus.port.timeout(), Duration::from_millis(50));
    let mut raw = [0];
    assert_eq!(bus.read_raw(&mut raw).unwrap(), 0);
}

#[test]
fn firmware_adapter_emits_original_boot_frames_and_extracts_pwm_byte() {
    use crate::firmware::{FirmwareMode, FirmwareTransport, SerialSettings};
    let (mut bus, state) = bus(Protocol::ScServo, vec![]);
    bus.boot_command(FirmwareMode::Bus, 1).unwrap();
    bus.boot_command(FirmwareMode::Pwm, 1).unwrap();
    bus.boot_command(FirmwareMode::Modbus, 1).unwrap();
    let mut expected = sc_frame(1, 8, &[]).unwrap();
    expected.extend(sc_frame(254, 13, &[]).unwrap());
    expected.extend(mb_crc(vec![1, 65]));
    assert_eq!(state.lock().unwrap().sent, expected);
    state
        .lock()
        .unwrap()
        .replies
        .push_back(vec![255, 255, 1, 3, 0, 6, 245]);
    assert_eq!(bus.exchange(&[1], true).unwrap(), 6);
    bus.configure(SerialSettings {
        baud: 500000,
        parity: 2,
        timeout_ms: 500,
    })
    .unwrap();
    assert_eq!(bus.settings().unwrap().baud, 500000);
    assert_eq!(bus.settings().unwrap().parity, 2);
    assert_eq!(bus.settings().unwrap().timeout_ms, 500);
}

#[cfg(windows)]
#[test]
fn port_registry_order_labels_and_error_boundaries() {
    let raw = ["COM3", "COM6", "COM4", "COM7", "COM5"];
    let ordered = registry_port_names(|i| {
        raw.get(i as usize)
            .map(|v| Some((*v).to_string()))
            .ok_or(())
    });
    assert_eq!(ordered, ["COM5", "COM7", "COM4", "COM6", "COM3"]);
    assert!(registry_port_names(|_| Err(())).is_empty());
    let partial = registry_port_names(|i| match i {
        0 => Ok(Some("COM007".into())),
        1 => Ok(None),
        2 => Ok(Some("串口-".to_string() + &"x".repeat(80))),
        _ => Err(()),
    });
    assert_eq!(partial[1], "COM007");
    assert_eq!(partial[0], "串口-".to_string() + &"x".repeat(80));
    use windows_sys::Win32::System::Registry::{HKEY_LOCAL_MACHINE, REG_DWORD, REG_SZ};
    let text: Vec<u16> = "COM007\0ignored".encode_utf16().collect();
    assert_eq!(registry_port_label(REG_SZ, &text), Some("COM007".into()));
    assert_eq!(registry_port_label(REG_DWORD, &text), None);
    assert_eq!(registry_port_label(REG_SZ, &[0]), None);
    assert_eq!(registry_port_label(REG_SZ, &[0xd800]), None);
    assert!(registry_ports(
        HKEY_LOCAL_MACHINE,
        r"HARDWARE\DEVICEMAP\SERIALCOMM\FD_Rust_Missing_Test_Key"
    )
    .is_empty());
    println!(
        "Read-only SERIALCOMM order reversed: {:?}",
        registry_ports(HKEY_LOCAL_MACHINE, r"HARDWARE\DEVICEMAP\SERIALCOMM")
    );
    println!(
        "Read-only serialport metadata: {:?}",
        serialport::available_ports()
    );
    println!("Read-only ports() selection order: {:?}", ports());
}

#[cfg(windows)]
#[test]
fn port_unique_usb_preference_and_hotplug_fallback() {
    let names = || {
        ["COM7", "COM4", "COM6", "COM3", "COM5"]
            .map(str::to_string)
            .to_vec()
    };
    assert_eq!(
        prefer_single_usb(names(), ["COM5".into()]),
        ["COM5", "COM7", "COM4", "COM6", "COM3"]
    );
    assert_eq!(
        prefer_single_usb(names(), ["COM5".into(), "COM5".into()]),
        ["COM5", "COM7", "COM4", "COM6", "COM3"]
    );
    assert_eq!(
        prefer_single_usb(names(), ["COM5".into(), "COM6".into()]),
        names()
    );
    assert_eq!(prefer_single_usb(names(), Vec::<String>::new()), names());
    assert_eq!(prefer_single_usb(names(), ["COM99".into()]), names());
    let unplugged = ["COM7".into(), "COM3".into()].to_vec();
    assert_eq!(
        prefer_single_usb(unplugged.clone(), ["COM5".into()]),
        unplugged
    );
    assert!(prefer_single_usb(Vec::new(), ["COM5".into()]).is_empty());
}
