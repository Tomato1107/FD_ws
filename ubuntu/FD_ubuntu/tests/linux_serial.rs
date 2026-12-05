//! Real Linux pseudo-terminals exercise the production UART reader without hardware.
use fd_ubuntu::protocol::{self, Bus, Protocol};
use serialport::SerialPort;
use std::{
    io::{Read, Write},
    thread,
    time::{Duration, Instant},
};

#[test]
fn scservo_real_pty_preserves_status_and_handles_fragmented_noisy_response() {
    let (mut peer, mut client) = serialport::TTYPort::pair().unwrap();
    peer.set_timeout(Duration::from_millis(500)).unwrap();
    client.set_timeout(Duration::from_millis(150)).unwrap();
    let worker = thread::spawn(move || {
        let mut request = [0; 8];
        peer.read_exact(&mut request).unwrap();
        assert_eq!(request.to_vec(), protocol::sc_read_frame(9, 56, 2).unwrap());
        peer.write_all(&[0x34, 0x12]).unwrap();
        let reply = protocol::sc_frame(9, 4, &[0x34, 0x12]).unwrap();
        peer.write_all(&reply[..3]).unwrap();
        thread::sleep(Duration::from_millis(5));
        peer.write_all(&reply[3..]).unwrap();
        thread::sleep(Duration::from_millis(20));
    });
    let mut bus = Bus::from_port(Box::new(client), Protocol::ScServo);
    assert_eq!(bus.read(9, 56, 2).unwrap(), [0x34, 0x12]);
    assert_eq!(bus.last_status, 4);
    assert_eq!(bus.tx_bytes, 8);
    assert_eq!(bus.rx_bytes, 10);
    worker.join().unwrap();
}

#[test]
fn modbus_real_pty_checks_crc_and_converts_wire_words() {
    let (mut peer, mut client) = serialport::TTYPort::pair().unwrap();
    peer.set_timeout(Duration::from_millis(500)).unwrap();
    client.set_timeout(Duration::from_millis(150)).unwrap();
    let worker = thread::spawn(move || {
        let mut request = [0; 8];
        peer.read_exact(&mut request).unwrap();
        assert_eq!(
            request.to_vec(),
            protocol::modbus_read_frame(1, 128, 2).unwrap()
        );
        let mut reply = vec![1, 3, 4, 0x12, 0x34, 0xab, 0xcd];
        reply.extend(protocol::crc16_modbus(&reply).to_le_bytes());
        peer.write_all(&reply).unwrap();
        thread::sleep(Duration::from_millis(20));
    });
    let mut bus = Bus::from_port(Box::new(client), Protocol::Modbus);
    assert_eq!(bus.read(1, 128, 2).unwrap(), [0x34, 0x12, 0xcd, 0xab]);
    assert_eq!(bus.tx_bytes, 8);
    assert_eq!(bus.rx_bytes, 9);
    worker.join().unwrap();
}

#[test]
fn silent_real_pty_returns_within_the_configured_timeout() {
    let (_peer, mut client) = serialport::TTYPort::pair().unwrap();
    client.set_timeout(Duration::from_millis(30)).unwrap();
    let mut bus = Bus::from_port(Box::new(client), Protocol::ScServo);
    let started = Instant::now();
    let error = bus.read(1, 0, 1).unwrap_err();
    assert!(error.contains("timed out"), "{error}");
    assert!(started.elapsed() < Duration::from_millis(500));
}
