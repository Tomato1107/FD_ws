use std::io::{self, BufRead};
fn main() {
    for line in io::stdin().lock().lines() {
        let line = line.unwrap();
        let fields: Vec<_> = line.split_whitespace().collect();
        let payload: Vec<u8> = (0..fields[0].len())
            .step_by(2)
            .map(|i| u8::from_str_radix(&fields[0][i..i + 2], 16).unwrap())
            .collect();
        let frame = fd_ubuntu::firmware::make_frame(
            &payload,
            fields[1].parse().unwrap(),
            fields[2] == "1",
            fields[3] == "1",
            fields[4] == "1",
        )
        .unwrap();
        for byte in frame {
            print!("{byte:02x}");
        }
        println!();
    }
}
