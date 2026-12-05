use fd_ubuntu::protocol::*;
use std::io::BufRead;
fn main() {
    for line in std::io::stdin().lock().lines() {
        let line = line.unwrap();
        let a: Vec<&str> = line.split_whitespace().collect();
        let n = |i: usize| a[i].parse::<u16>().unwrap();
        let bytes = |i: usize| {
            if a[i] == "-" {
                vec![]
            } else {
                a[i].as_bytes()
                    .chunks_exact(2)
                    .map(|pair| u8::from_str_radix(std::str::from_utf8(pair).unwrap(), 16).unwrap())
                    .collect::<Vec<_>>()
            }
        };
        let frame = match a[0] {
            "sc" => sc_frame(n(1) as u8, n(2) as u8, &bytes(3)),
            "sync" => sc_sync_frame(&bytes(1), n(2), &bytes(3)),
            "read" => modbus_read_frame(n(1) as u8, n(2), n(3)),
            "single" => modbus_write_single_frame(n(1) as u8, n(2), n(3)),
            "multi" => modbus_write_frame(n(1) as u8, n(2), &bytes(3)),
            _ => panic!("Unknown operation"),
        }
        .unwrap();
        println!(
            "{}",
            frame.iter().map(|b| format!("{b:02x}")).collect::<String>()
        );
    }
}
