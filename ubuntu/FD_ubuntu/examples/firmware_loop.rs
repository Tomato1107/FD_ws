use fd_ubuntu::firmware::*;
use std::{collections::VecDeque, sync::atomic::AtomicBool, time::Duration};
struct Peer {
    replies: VecDeque<u8>,
}
impl FirmwareTransport for Peer {
    fn settings(&self) -> Result<SerialSettings, String> {
        Ok(SerialSettings {
            baud: 115200,
            parity: 0,
            timeout_ms: 75,
        })
    }
    fn configure(&mut self, _: SerialSettings) -> Result<(), String> {
        Ok(())
    }
    fn boot_command(&mut self, _: FirmwareMode, _: u8) -> Result<(), String> {
        Ok(())
    }
    fn set_dtr(&mut self, _: bool) -> Result<(), String> {
        Ok(())
    }
    fn set_rts(&mut self, _: bool) -> Result<(), String> {
        Ok(())
    }
    fn clear_rx(&mut self) -> Result<(), String> {
        Ok(())
    }
    fn read_byte(&mut self) -> Result<Option<u8>, String> {
        Ok(Some(b'C'))
    }
    fn delay(&mut self, _: Duration) {}
    fn exchange(&mut self, data: &[u8], _: bool) -> Result<u8, String> {
        for byte in data {
            print!("{byte:02x}");
        }
        println!();
        self.replies.pop_front().ok_or("scripted timeout".into())
    }
}
fn main() {
    let a: Vec<String> = std::env::args().collect();
    let mode = match a[1].as_str() {
        "0" => FirmwareMode::Bus,
        "1" => FirmwareMode::Pwm,
        "2" => FirmwareMode::Modbus,
        _ => FirmwareMode::Open,
    };
    let length: usize = a[2].parse().unwrap();
    let binary = a[3] == "1";
    let replies = a[4]
        .split(',')
        .filter(|x| !x.is_empty())
        .map(|s| s.parse().unwrap())
        .collect();
    let data: Vec<u8> = (0..length).map(|n| n as u8).collect();
    let result = upload(
        &mut Peer { replies },
        &data,
        &UploadOptions {
            device_id: 1,
            mode,
            binary,
            max_retries: 10,
        },
        &AtomicBool::new(false),
        |_, _| {},
    );
    println!("RESULT {}", if result.is_ok() { "ok" } else { "error" });
}
