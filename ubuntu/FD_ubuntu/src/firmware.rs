//! FD.exe 1.9.8.5 firmware transfer: 0x40E930..0x40EDBF.
use std::{
    io::Read,
    sync::atomic::{AtomicBool, Ordering},
    time::Duration,
};

pub const BLOCK_SIZE: usize = 64;
pub const FRAME_SIZE: usize = 70;
pub const MAX_FIRMWARE_SIZE: usize = u16::MAX as usize;
pub const MAX_ONLINE_RESPONSE: usize = 2 * 1024 * 1024;
pub const ONLINE_ENDPOINT: &str = "http://www.scservo.com:9048/ftgetzuixinwenjian/";

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum FirmwareMode {
    Bus,
    Pwm,
    Modbus,
    Open,
}

#[derive(Debug, Clone, Copy)]
pub struct UploadOptions {
    pub device_id: u8,
    pub mode: FirmwareMode,
    /// Frame byte 2: 1 for binary files, 0 for Intel HEX.
    pub binary: bool,
    /// Additional attempts allowed after a NAK.
    pub max_retries: u16,
}
impl Default for UploadOptions {
    fn default() -> Self {
        Self {
            device_id: 1,
            mode: FirmwareMode::Bus,
            binary: true,
            max_retries: 10,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct SerialSettings {
    pub baud: u32,
    pub parity: u8,
    pub timeout_ms: u64,
}

/// Runs the same transfer state machine against the serial bus and a scripted peer.
pub trait FirmwareTransport {
    fn settings(&self) -> Result<SerialSettings, String>;
    fn configure(&mut self, settings: SerialSettings) -> Result<(), String>;
    /// Send the reboot command without requiring a normal status reply.
    fn boot_command(&mut self, mode: FirmwareMode, id: u8) -> Result<(), String>;
    fn set_dtr(&mut self, asserted: bool) -> Result<(), String>;
    fn set_rts(&mut self, asserted: bool) -> Result<(), String>;
    fn clear_rx(&mut self) -> Result<(), String>;
    /// None means timeout; serial failures remain errors.
    fn read_byte(&mut self) -> Result<Option<u8>, String>;
    /// Clear RX, write, then read a byte (PWM uses a 7-byte reply's byte 5).
    fn exchange(&mut self, data: &[u8], pwm: bool) -> Result<u8, String>;
    fn delay(&mut self, duration: Duration) {
        std::thread::sleep(duration);
    }
}

/// CRC-16/XMODEM: init=0, xorout=0, poly=0x1021, no reflection (0x411D50).
pub fn crc16_xmodem(data: &[u8]) -> u16 {
    let mut crc = 0u16;
    for &byte in data {
        crc ^= (byte as u16) << 8;
        for _ in 0..8 {
            crc = if crc & 0x8000 != 0 {
                (crc << 1) ^ 0x1021
            } else {
                crc << 1
            };
        }
    }
    crc
}

/// Build one block, with 0xFF padding, as 0x40E930 does.
pub fn make_frame(
    payload: &[u8],
    sequence: u8,
    binary: bool,
    open: bool,
    last: bool,
) -> Result<[u8; FRAME_SIZE], String> {
    if payload.is_empty() || payload.len() > BLOCK_SIZE {
        return Err("Firmware block must contain 1 to 64 bytes".into());
    }
    let mut frame = [0xff; FRAME_SIZE];
    frame[0] = sequence;
    frame[1] = !sequence;
    frame[2] = u8::from(binary);
    frame[3..3 + payload.len()].copy_from_slice(payload);
    // Normal FD mode covers the header and only 61 payload bytes.
    let crc = crc16_xmodem(if open { &frame[3..67] } else { &frame[..64] });
    frame[67..69].copy_from_slice(&crc.to_be_bytes());
    frame[69] = if last { 4 } else { 6 };
    Ok(frame)
}

fn cancelled(cancel: &AtomicBool) -> Result<(), String> {
    if cancel.load(Ordering::Relaxed) {
        Err("Firmware upgrade cancelled; the device may remain in its bootloader".into())
    } else {
        Ok(())
    }
}

fn prepare<T: FirmwareTransport>(
    transport: &mut T,
    options: &UploadOptions,
    saved: SerialSettings,
    cancel: &AtomicBool,
) -> Result<(), String> {
    cancelled(cancel)?;
    let mut settings = SerialSettings {
        baud: if options.mode == FirmwareMode::Pwm {
            saved.baud
        } else {
            500_000
        },
        parity: 0,
        timeout_ms: 500,
    };
    if options.mode == FirmwareMode::Open {
        settings.timeout_ms = 50;
        transport.configure(settings)?;
        transport.set_dtr(false)?;
        transport.set_rts(true)?;
        transport.delay(Duration::from_millis(100));
        transport.set_dtr(true)?;
        transport.set_rts(false)?;
        cancelled(cancel)?;
        transport.clear_rx()?;
        let mut ready = false;
        for _ in 0..20 {
            cancelled(cancel)?;
            if transport.read_byte()? == Some(b'C') {
                ready = true;
                break;
            }
        }
        if !ready {
            return Err("Open bootloader did not send 'C' within 20 reads".into());
        }
        settings.timeout_ms = 500;
        transport.configure(settings)?;
    } else {
        let id = if options.mode == FirmwareMode::Pwm {
            254
        } else {
            options.device_id
        };
        transport.boot_command(options.mode, id)?;
        if options.mode != FirmwareMode::Pwm {
            transport.delay(Duration::from_millis(15));
        }
        cancelled(cancel)?;
        transport.configure(settings)?;
        transport.delay(Duration::from_millis(100));
    }
    cancelled(cancel)
}

/// Upload raw file bytes, not FD's internal length-prefixed buffer.
/// Progress counts acknowledged blocks. All transfer exits restore serial settings.
pub fn upload<T: FirmwareTransport>(
    transport: &mut T,
    image: &[u8],
    options: &UploadOptions,
    cancel: &AtomicBool,
    mut progress: impl FnMut(usize, usize),
) -> Result<(), String> {
    if image.is_empty() || image.len() > MAX_FIRMWARE_SIZE {
        return Err(format!(
            "Firmware size must be 1 to {MAX_FIRMWARE_SIZE} bytes"
        ));
    }
    if options.mode == FirmwareMode::Bus && options.device_id >= 254 {
        return Err("Bus firmware upgrade requires a device ID from 0 to 253".into());
    }
    if options.mode == FirmwareMode::Modbus && !(1..=247).contains(&options.device_id) {
        return Err("Modbus firmware upgrade requires a device ID from 1 to 247".into());
    }
    cancelled(cancel)?;
    let saved = transport.settings()?;
    let result = (|| {
        let total = image.len().div_ceil(BLOCK_SIZE);
        progress(0, total);
        prepare(transport, options, saved, cancel)?;
        let pwm = options.mode == FirmwareMode::Pwm;
        let open = options.mode == FirmwareMode::Open;
        if !pwm {
            transport.exchange(if open { b"ABV1f" } else { b"1fBVA" }, false)?;
        }
        cancelled(cancel)?;
        transport.exchange(&[1], pwm)?;
        let mut sequence = 1u8;
        for (index, payload) in image.chunks(BLOCK_SIZE).enumerate() {
            let mut retries = 0u16;
            loop {
                cancelled(cancel)?;
                let frame =
                    make_frame(payload, sequence, options.binary, open, index + 1 == total)?;
                // Original FD increments on every attempt, including NAK retries.
                sequence = sequence.wrapping_add(1);
                match transport.exchange(&frame, pwm)? {
                    6 => {
                        progress(index + 1, total);
                        break;
                    }
                    21 if retries < options.max_retries => retries += 1,
                    21 => {
                        return Err(format!(
                            "Block {} exceeded {} NAK retries",
                            index + 1,
                            options.max_retries
                        ))
                    }
                    response => {
                        return Err(format!(
                            "Block {} returned unexpected byte 0x{response:02X}",
                            index + 1
                        ))
                    }
                }
            }
        }
        Ok(())
    })();
    match (result, transport.configure(saved)) {
        (Ok(()), Ok(())) => Ok(()),
        (Err(error), Ok(())) => Err(error),
        (Ok(()), Err(error)) => Err(format!(
            "Firmware sent, but serial settings could not be restored: {error}"
        )),
        (Err(error), Err(restore)) => Err(format!(
            "{error}; serial settings could not be restored: {restore}"
        )),
    }
}

/// Model bytes form major.minor. Original shortcut channels are T/U/Y.
pub fn firmware_identifier(major: u8, minor: u8, channel: Option<char>) -> Result<String, String> {
    match channel.map(|value| value.to_ascii_lowercase()) {
        None | Some(' ') => Ok(format!("{major}.{minor}")),
        Some(prefix @ ('t' | 'u' | 'y')) => Ok(format!("{prefix}{major}.{minor}")),
        _ => Err("Firmware channel must be T, U, Y, or the default channel".into()),
    }
}
pub fn parameter_identifier(major: u8, minor: u8) -> String {
    format!("s{major}.{minor}")
}

pub fn online_url(identifier: &str) -> Result<String, String> {
    if identifier.is_empty()
        || identifier.len() > 128
        || identifier.contains("..")
        || !identifier
            .bytes()
            .all(|b| b.is_ascii_alphanumeric() || b"._-".contains(&b))
    {
        return Err(
            "Online identifier must be a single ASCII name, without paths or query parameters"
                .into(),
        );
    }
    Ok(format!("{ONLINE_ENDPOINT}{identifier}"))
}
fn read_bounded(reader: impl Read) -> Result<Vec<u8>, String> {
    let mut bytes = Vec::new();
    reader
        .take(MAX_ONLINE_RESPONSE as u64 + 1)
        .read_to_end(&mut bytes)
        .map_err(|error| format!("Cannot read online response: {error}"))?;
    if bytes.len() > MAX_ONLINE_RESPONSE {
        return Err(format!(
            "Online response exceeds {MAX_ONLINE_RESPONSE} bytes"
        ));
    }
    if bytes.is_empty() {
        return Err("Online server returned an empty response".into());
    }
    Ok(bytes)
}

/// Called only for an explicit online action. formats handles JSON/Base64 parsing.
pub fn fetch_online(identifier: &str) -> Result<Vec<u8>, String> {
    let url = online_url(identifier)?;
    let agent = ureq::AgentBuilder::new()
        .timeout_connect(Duration::from_secs(3))
        .timeout_read(Duration::from_secs(3))
        .timeout_write(Duration::from_secs(3))
        .timeout(Duration::from_secs(10))
        .redirects(0)
        .build();
    let response = agent
        .get(&url)
        .call()
        .map_err(|error| format!("Online request failed: {error}"))?;
    if response.status() != 200 {
        return Err(format!("Online server returned HTTP {}", response.status()));
    }
    if response
        .header("Content-Length")
        .and_then(|value| value.parse::<u64>().ok())
        .is_some_and(|length| length > MAX_ONLINE_RESPONSE as u64)
    {
        return Err(format!(
            "Online response exceeds {MAX_ONLINE_RESPONSE} bytes"
        ));
    }
    read_bounded(response.into_reader())
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::collections::VecDeque;

    #[derive(Debug, PartialEq, Eq)]
    enum Event {
        Configure(SerialSettings),
        Boot(FirmwareMode, u8),
        Dtr(bool),
        Rts(bool),
        Clear,
        Delay(u64),
        Write(Vec<u8>, bool),
        Read,
    }
    struct Peer {
        current: SerialSettings,
        events: Vec<Event>,
        replies: VecDeque<Result<u8, String>>,
        ready: VecDeque<Option<u8>>,
        fail_restore: bool,
    }
    const ORIGINAL: SerialSettings = SerialSettings {
        baud: 115_200,
        parity: 2,
        timeout_ms: 75,
    };
    impl Peer {
        fn new(replies: &[u8]) -> Self {
            Self {
                current: ORIGINAL,
                events: Vec::new(),
                replies: replies.iter().copied().map(Ok).collect(),
                ready: VecDeque::new(),
                fail_restore: false,
            }
        }
        fn writes(&self) -> Vec<&[u8]> {
            self.events
                .iter()
                .filter_map(|event| match event {
                    Event::Write(bytes, _) => Some(bytes.as_slice()),
                    _ => None,
                })
                .collect()
        }
    }
    impl FirmwareTransport for Peer {
        fn settings(&self) -> Result<SerialSettings, String> {
            Ok(self.current)
        }
        fn configure(&mut self, settings: SerialSettings) -> Result<(), String> {
            self.events.push(Event::Configure(settings));
            if self.fail_restore && settings == ORIGINAL {
                return Err("restore failed".into());
            }
            self.current = settings;
            Ok(())
        }
        fn boot_command(&mut self, mode: FirmwareMode, id: u8) -> Result<(), String> {
            self.events.push(Event::Boot(mode, id));
            Ok(())
        }
        fn set_dtr(&mut self, asserted: bool) -> Result<(), String> {
            self.events.push(Event::Dtr(asserted));
            Ok(())
        }
        fn set_rts(&mut self, asserted: bool) -> Result<(), String> {
            self.events.push(Event::Rts(asserted));
            Ok(())
        }
        fn clear_rx(&mut self) -> Result<(), String> {
            self.events.push(Event::Clear);
            Ok(())
        }
        fn read_byte(&mut self) -> Result<Option<u8>, String> {
            self.events.push(Event::Read);
            Ok(self.ready.pop_front().unwrap_or(None))
        }
        fn exchange(&mut self, data: &[u8], pwm: bool) -> Result<u8, String> {
            self.events.push(Event::Write(data.to_vec(), pwm));
            self.replies
                .pop_front()
                .unwrap_or_else(|| Err("scripted peer has no reply".into()))
        }
        fn delay(&mut self, duration: Duration) {
            self.events.push(Event::Delay(duration.as_millis() as u64));
        }
    }
    #[test]
    fn crc_and_frames_match_independent_vectors() {
        assert_eq!(crc16_xmodem(b"123456789"), 0x31c3);
        let payload: Vec<u8> = (0..64).collect();
        let ordinary = make_frame(&payload, 1, true, false, false).unwrap();
        assert_eq!(&ordinary[..3], &[1, 254, 1]);
        assert_eq!(&ordinary[3..67], payload);
        assert_eq!(&ordinary[67..], &[0x17, 0xc8, 6]);
        let open = make_frame(&payload, 1, true, true, true).unwrap();
        assert_eq!(&open[67..], &[0x2b, 0xf5, 4]);
        let padding = make_frame(&[255], 255, false, false, true).unwrap();
        assert_eq!(&padding[..3], &[255, 0, 0]);
        assert_eq!(&padding[3..67], &[255; 64]);
        assert_eq!(&padding[67..], &[0xb4, 0xeb, 4]);
    }
    #[test]
    fn nak_reuses_payload_increments_sequence_and_restores_settings() {
        let mut peer = Peer::new(&[0x43, 0x43, 21, 6, 6]);
        let mut progress = Vec::new();
        upload(
            &mut peer,
            &[0x55; 65],
            &UploadOptions::default(),
            &AtomicBool::new(false),
            |done, total| progress.push((done, total)),
        )
        .unwrap();
        let writes = peer.writes();
        assert_eq!(writes[0], b"1fBVA");
        assert_eq!(writes[1], &[1]);
        assert_eq!(writes[2][0], 1);
        assert_eq!(writes[3][0], 2);
        assert_eq!(&writes[2][3..67], &writes[3][3..67]);
        assert_eq!(writes[4][0], 3);
        assert_eq!(writes[4][69], 4);
        assert_eq!(progress, [(0, 2), (1, 2), (2, 2)]);
        assert_eq!(peer.current, ORIGINAL);
    }
    #[test]
    fn pwm_skips_string_handshake_and_keeps_baud() {
        let mut peer = Peer::new(&[6, 6]);
        let options = UploadOptions {
            mode: FirmwareMode::Pwm,
            ..Default::default()
        };
        upload(
            &mut peer,
            &[1],
            &options,
            &AtomicBool::new(false),
            |_, _| {},
        )
        .unwrap();
        assert_eq!(peer.events[0], Event::Boot(FirmwareMode::Pwm, 254));
        assert!(peer.events.contains(&Event::Configure(SerialSettings {
            baud: ORIGINAL.baud,
            parity: 0,
            timeout_ms: 500
        })));
        assert_eq!(peer.writes()[0], &[1]);
        assert!(peer
            .events
            .iter()
            .all(|event| !matches!(event, Event::Write(_, false))));
    }
    #[test]
    fn open_toggles_lines_waits_for_c_and_uses_open_handshake() {
        let mut peer = Peer::new(&[6, 6, 6]);
        peer.ready = [None, Some(0), Some(b'C')].into_iter().collect();
        let options = UploadOptions {
            mode: FirmwareMode::Open,
            ..Default::default()
        };
        upload(
            &mut peer,
            &[7],
            &options,
            &AtomicBool::new(false),
            |_, _| {},
        )
        .unwrap();
        assert_eq!(
            &peer.events[1..7],
            &[
                Event::Dtr(false),
                Event::Rts(true),
                Event::Delay(100),
                Event::Dtr(true),
                Event::Rts(false),
                Event::Clear
            ]
        );
        assert_eq!(peer.writes()[0], b"ABV1f");
        assert_eq!(peer.current, ORIGINAL);
    }
    #[test]
    fn retry_limit_timeout_and_bad_response_restore_settings() {
        for replies in [&[6, 6, 21, 21][..], &[6, 6, 0][..], &[6][..]] {
            let mut peer = Peer::new(replies);
            let options = UploadOptions {
                max_retries: 1,
                ..Default::default()
            };
            assert!(upload(
                &mut peer,
                &[1],
                &options,
                &AtomicBool::new(false),
                |_, _| {}
            )
            .is_err());
            assert_eq!(peer.current, ORIGINAL);
            assert_eq!(peer.events.last(), Some(&Event::Configure(ORIGINAL)));
        }
    }
    #[test]
    fn missing_open_ready_stops_before_firmware_write() {
        let mut peer = Peer::new(&[]);
        let options = UploadOptions {
            mode: FirmwareMode::Open,
            ..Default::default()
        };
        assert!(upload(
            &mut peer,
            &[1],
            &options,
            &AtomicBool::new(false),
            |_, _| {}
        )
        .unwrap_err()
        .contains("20 reads"));
        assert!(peer.writes().is_empty());
        assert_eq!(peer.current, ORIGINAL);
    }
    #[test]
    fn cancellation_after_ack_stops_next_block_and_restores_settings() {
        let mut peer = Peer::new(&[6, 6, 6]);
        let cancel = AtomicBool::new(false);
        let result = upload(
            &mut peer,
            &[1; 65],
            &UploadOptions::default(),
            &cancel,
            |done, _| {
                if done == 1 {
                    cancel.store(true, Ordering::Relaxed);
                }
            },
        );
        assert!(result.unwrap_err().contains("cancelled"));
        assert_eq!(peer.writes().len(), 3);
        assert_eq!(peer.current, ORIGINAL);
    }
    #[test]
    fn invalid_images_and_precancel_do_not_touch_device() {
        for image in [Vec::new(), vec![0; 65536]] {
            let mut peer = Peer::new(&[]);
            assert!(upload(
                &mut peer,
                &image,
                &UploadOptions::default(),
                &AtomicBool::new(false),
                |_, _| {}
            )
            .is_err());
            assert!(peer.events.is_empty());
        }
        for (mode, id) in [
            (FirmwareMode::Bus, 254),
            (FirmwareMode::Modbus, 0),
            (FirmwareMode::Modbus, 248),
        ] {
            let mut peer = Peer::new(&[]);
            let options = UploadOptions {
                mode,
                device_id: id,
                ..Default::default()
            };
            assert!(upload(
                &mut peer,
                &[1],
                &options,
                &AtomicBool::new(false),
                |_, _| {}
            )
            .is_err());
            assert!(peer.events.is_empty());
        }
        let mut peer = Peer::new(&[]);
        assert!(upload(
            &mut peer,
            &[1],
            &UploadOptions::default(),
            &AtomicBool::new(true),
            |_, _| {}
        )
        .is_err());
        assert!(peer.events.is_empty());
    }
    #[test]
    fn sequence_wraps_at_256() {
        let mut peer = Peer::new(&vec![6; 259]);
        upload(
            &mut peer,
            &vec![1; 64 * 257],
            &UploadOptions::default(),
            &AtomicBool::new(false),
            |_, _| {},
        )
        .unwrap();
        let writes = peer.writes();
        assert_eq!(writes[256][0], 255);
        assert_eq!(writes[257][0], 0);
        assert_eq!(writes[258][0], 1);
    }
    #[test]
    fn restore_failure_is_reported_after_success() {
        let mut peer = Peer::new(&[6, 6, 6]);
        peer.fail_restore = true;
        assert!(upload(
            &mut peer,
            &[1],
            &UploadOptions::default(),
            &AtomicBool::new(false),
            |_, _| {}
        )
        .unwrap_err()
        .contains("Firmware sent"));
    }
    #[test]
    fn online_names_and_size_limits() {
        assert_eq!(firmware_identifier(9, 3, Some('T')).unwrap(), "t9.3");
        assert_eq!(firmware_identifier(9, 3, None).unwrap(), "9.3");
        assert_eq!(parameter_identifier(9, 3), "s9.3");
        assert!(firmware_identifier(9, 3, Some('/')).is_err());
        assert_eq!(
            online_url("setup.log").unwrap(),
            format!("{ONLINE_ENDPOINT}setup.log")
        );
        for name in [
            "", "../x", "a/b", "a\\b", "a?x", "a%2fb", "http://x", "a\r\nb",
        ] {
            assert!(online_url(name).is_err());
        }
        assert_eq!(read_bounded(&b"{}"[..]).unwrap(), b"{}");
        assert!(read_bounded(&b""[..]).is_err());
        assert!(read_bounded(std::io::repeat(1).take(MAX_ONLINE_RESPONSE as u64 + 1)).is_err());
    }
}
