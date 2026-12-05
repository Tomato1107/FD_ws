use fd_ubuntu::{catalog, device, protocol};
use std::io::BufRead;
fn main() {
    let catalog = catalog::Catalog::embedded(protocol::Protocol::ScServo, false).unwrap();
    for line in std::io::stdin().lock().lines() {
        let line = line.unwrap();
        let args: Vec<&str> = line.split_whitespace().collect();
        let n = |i: usize| args[i].parse::<i32>().unwrap();
        let protocol = match n(1) {
            0 => protocol::Protocol::ScServo,
            1 => protocol::Protocol::Pwm,
            _ => protocol::Protocol::Modbus,
        };
        let endian = n(2) as u8;
        if args[0] == "motion" {
            let d = device::Device {
                id: 1,
                identity: [3, 20, endian, 9, 3],
                endian,
                name: "test".into(),
                profile: catalog.profile_for_endian(3, 20, endian).unwrap().clone(),
                debug: catalog
                    .debug_profile_for_endian(3, 20, endian)
                    .unwrap()
                    .clone(),
            };
            let m = device::Motion {
                position: n(3),
                acceleration: n(4),
                speed: n(5),
                torque: n(6),
            };
            let (address, data) = device::motion_payload(protocol, &d, &m).unwrap();
            println!(
                "{} {}",
                address,
                data.iter().map(|b| format!("{b:02x}")).collect::<String>()
            );
        } else {
            let bytes = args[3]
                .as_bytes()
                .chunks_exact(2)
                .map(|p| u8::from_str_radix(std::str::from_utf8(p).unwrap(), 16).unwrap())
                .collect::<Vec<_>>();
            let f = device::decode_feedback(protocol, endian, &bytes, n(4) as u8).unwrap();
            println!(
                "{} | {} | {} | {}",
                f.values
                    .iter()
                    .map(|v| v.to_string())
                    .collect::<Vec<_>>()
                    .join(","),
                f.status,
                f.goal_speed,
                f.raw_csv
                    .map(|a| a
                        .iter()
                        .map(ToString::to_string)
                        .collect::<Vec<_>>()
                        .join(","))
                    .unwrap_or("none".into())
            );
        }
    }
}
