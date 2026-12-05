//! Hardware-free comparison of the current write_raw with a one-site no-flush candidate.
use fd_parameters_check::{protocol,firmware};
#[allow(dead_code)]
#[path="../transport_candidate.rs"]
mod candidate;
use serialport::{SerialPort, DataBits, FlowControl, Parity, StopBits, ClearBuffer};
use std::{io::{self, Read, Write}, collections::VecDeque, sync::{Arc,Mutex}, time::{Duration,Instant}};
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
    flush_delay: Duration,
    flush_error: bool,
    expected_request_size: usize,
    interrupted: bool,
    write_zero: bool,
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
        let mut state = self.state.lock().unwrap();
        if state.interrupted {
            state.interrupted = false;
            return Err(io::Error::new(io::ErrorKind::Interrupted, "scripted interrupt"));
        }
        if state.write_zero { return Ok(0); }
        let count = data.len().min(3);
        state.sent.extend_from_slice(&data[..count]);
        if state.sent.len() == state.expected_request_size {
            if let Some(reply) = state.replies.pop_front() { state.received.extend(reply); }
        }
        Ok(count)
    }
    fn flush(&mut self) -> io::Result<()> {
        let mut state = self.state.lock().unwrap();
        state.flushes += 1;
        std::thread::sleep(state.flush_delay);
        if state.flush_error { Err(io::Error::new(io::ErrorKind::Other, "scripted drain failure")) }
        else { Ok(()) }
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

fn make_peer(delay_ms:u64, fail_flush:bool, zero:bool) -> (Peer,Arc<Mutex<State>>) {
    let response=protocol::sc_frame(9,0,&[0x12,0x34]).unwrap();
    let state=Arc::new(Mutex::new(State {
        replies:VecDeque::from([response]), flush_delay:Duration::from_millis(delay_ms),
        flush_error:fail_flush, expected_request_size:8, interrupted:true, write_zero:zero,
        ..State::default()
    }));
    (Peer{state:state.clone(),timeout:Duration::from_millis(10),baud:1_000_000,parity:Parity::None},state)
}
fn run(candidate_version:bool, delay_ms:u64, fail_flush:bool, zero:bool) -> serde_json::Value {
    let (peer,state)=make_peer(delay_ms,fail_flush,zero);
    let start=Instant::now();
    let (result,tx,rx)=if candidate_version {
        let mut bus=candidate::Bus::from_port(Box::new(peer),candidate::Protocol::ScServo);
        let result=bus.read(9,56,2);
        (result,bus.tx_bytes,bus.rx_bytes)
    } else {
        let mut bus=protocol::Bus::from_port(Box::new(peer),protocol::Protocol::ScServo);
        let result=bus.read(9,56,2);
        (result,bus.tx_bytes,bus.rx_bytes)
    };
    let elapsed=start.elapsed().as_micros();
    let state=state.lock().unwrap();
    serde_json::json!({"candidate":candidate_version,"port_timeout_ms":10,"injected_flush_delay_ms":delay_ms,
        "injected_flush_error":fail_flush,"injected_zero_write":zero,"elapsed_us":elapsed,
        "result":result,"tx_bytes":tx,"rx_bytes":rx,"flushes":state.flushes,"sent":state.sent})
}
fn main() {
    let mut results=vec![];
    for (delay,fail_flush,zero) in [(0,false,false),(40,false,false),(0,true,false),(0,false,true)] {
        let original=run(false,delay,fail_flush,zero);
        let candidate=run(true,delay,fail_flush,zero);
        assert_eq!(original["sent"],candidate["sent"]);
        assert_eq!(candidate["flushes"],0);
        if zero { assert!(original["result"].get("Err").is_some()); assert!(candidate["result"].get("Err").is_some()); }
        else {
            assert_eq!(candidate["result"]["Ok"],serde_json::json!([0x12,0x34]));
            assert_eq!(candidate["tx_bytes"],8);
            assert_eq!(candidate["rx_bytes"],8);
            if fail_flush { assert!(original["result"]["Err"].as_str().unwrap().contains("Serial flush failed")); }
            else { assert_eq!(original["result"],candidate["result"]); }
        }
        if delay>0 { assert!(original["elapsed_us"].as_u64().unwrap() >= 40_000); }
        results.push(original);results.push(candidate);
    }
    let json=serde_json::json!({"kind":"scripted serial peer; not a hardware measurement","cases":results,
        "checks":"same request bytes; partial writes and Interrupted retry; response available upon complete request; zero-write rejection; delayed/erroring flush; candidate never flushes"});
    let text=serde_json::to_string_pretty(&json).unwrap();
    if let Some(path)=std::env::args().nth(1) { std::fs::write(path,&text).unwrap(); }
    println!("{text}");
}
