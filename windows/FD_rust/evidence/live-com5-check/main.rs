#![allow(dead_code)]
#[path = "../../src/catalog.rs"]
mod catalog;
#[path = "../../src/communication.rs"]
mod communication;
#[path = "../../src/device.rs"]
mod device;
#[path = "../../src/firmware.rs"]
mod firmware;
#[path = "../../src/formats.rs"]
mod formats;
#[path = "../../src/parameters.rs"]
mod parameters;
#[path = "../../src/protocol.rs"]
mod protocol;

use device::{Device, Feedback, Motion};
use protocol::{Bus, Protocol, WriteMode};
use serde::Serialize;
use serde_json::{json, Value};
use serialport::{ClearBuffer, DataBits, FlowControl, Parity, SerialPort, StopBits};
use std::{
    collections::BTreeMap,
    fs::OpenOptions,
    io::{self, Read, Write},
    path::PathBuf,
    sync::{Arc, Mutex},
    thread,
    time::{Duration, Instant, SystemTime, UNIX_EPOCH},
};

const ID: u8 = 9;
const IDENTITY: [u8; 5] = [0, 5, 1, 5, 35];
const TIMEOUT_MS: u64 = 25 + 0x157c00 / 1_000_000;

#[derive(Clone, Serialize)]
struct Trace {
    direction: &'static str,
    us: u128,
    duration_us: u128,
    hex: String,
    error: Option<String>,
}
type Events = Arc<Mutex<Vec<Trace>>>;
struct CapturedPort {
    inner: Box<dyn SerialPort>,
    origin: Instant,
    events: Events,
}
fn hex(bytes: &[u8]) -> String {
    bytes.iter().map(|b| format!("{b:02x}")).collect()
}
impl CapturedPort {
    fn record(&self, direction: &'static str, start: Instant, bytes: &[u8], error: Option<String>) {
        let event = Trace {
            direction,
            us: start.duration_since(self.origin).as_micros(),
            duration_us: start.elapsed().as_micros(),
            hex: hex(bytes),
            error,
        };
        self.events
            .lock()
            .expect("Serial trace mutex poisoned")
            .push(event);
    }
}
impl Read for CapturedPort {
    fn read(&mut self, bytes: &mut [u8]) -> io::Result<usize> {
        let start = Instant::now();
        let result = self.inner.read(bytes);
        match &result {
            Ok(size) => self.record("rx", start, &bytes[..*size], None),
            Err(error) => self.record("rx", start, &[], Some(error.to_string())),
        }
        result
    }
}
impl Write for CapturedPort {
    fn write(&mut self, bytes: &[u8]) -> io::Result<usize> {
        let start = Instant::now();
        let result = self.inner.write(bytes);
        match &result {
            Ok(size) => self.record("tx", start, &bytes[..*size], None),
            Err(error) => self.record("tx", start, &[], Some(error.to_string())),
        }
        result
    }
    fn flush(&mut self) -> io::Result<()> {
        self.inner.flush()
    }
}
impl SerialPort for CapturedPort {
    fn name(&self) -> Option<String> {
        self.inner.name()
    }
    fn baud_rate(&self) -> serialport::Result<u32> {
        self.inner.baud_rate()
    }
    fn data_bits(&self) -> serialport::Result<DataBits> {
        self.inner.data_bits()
    }
    fn flow_control(&self) -> serialport::Result<FlowControl> {
        self.inner.flow_control()
    }
    fn parity(&self) -> serialport::Result<Parity> {
        self.inner.parity()
    }
    fn stop_bits(&self) -> serialport::Result<StopBits> {
        self.inner.stop_bits()
    }
    fn timeout(&self) -> Duration {
        self.inner.timeout()
    }
    fn set_baud_rate(&mut self, v: u32) -> serialport::Result<()> {
        self.inner.set_baud_rate(v)
    }
    fn set_data_bits(&mut self, v: DataBits) -> serialport::Result<()> {
        self.inner.set_data_bits(v)
    }
    fn set_flow_control(&mut self, v: FlowControl) -> serialport::Result<()> {
        self.inner.set_flow_control(v)
    }
    fn set_parity(&mut self, v: Parity) -> serialport::Result<()> {
        self.inner.set_parity(v)
    }
    fn set_stop_bits(&mut self, v: StopBits) -> serialport::Result<()> {
        self.inner.set_stop_bits(v)
    }
    fn set_timeout(&mut self, v: Duration) -> serialport::Result<()> {
        self.inner.set_timeout(v)
    }
    fn write_request_to_send(&mut self, v: bool) -> serialport::Result<()> {
        self.inner.write_request_to_send(v)
    }
    fn write_data_terminal_ready(&mut self, v: bool) -> serialport::Result<()> {
        self.inner.write_data_terminal_ready(v)
    }
    fn read_clear_to_send(&mut self) -> serialport::Result<bool> {
        self.inner.read_clear_to_send()
    }
    fn read_data_set_ready(&mut self) -> serialport::Result<bool> {
        self.inner.read_data_set_ready()
    }
    fn read_ring_indicator(&mut self) -> serialport::Result<bool> {
        self.inner.read_ring_indicator()
    }
    fn read_carrier_detect(&mut self) -> serialport::Result<bool> {
        self.inner.read_carrier_detect()
    }
    fn bytes_to_read(&self) -> serialport::Result<u32> {
        self.inner.bytes_to_read()
    }
    fn bytes_to_write(&self) -> serialport::Result<u32> {
        self.inner.bytes_to_write()
    }
    fn clear(&self, v: ClearBuffer) -> serialport::Result<()> {
        self.inner.clear(v)
    }
    fn try_clone(&self) -> serialport::Result<Box<dyn SerialPort>> {
        Ok(Box::new(Self {
            inner: self.inner.try_clone()?,
            origin: self.origin,
            events: self.events.clone(),
        }))
    }
    fn set_break(&self) -> serialport::Result<()> {
        self.inner.set_break()
    }
    fn clear_break(&self) -> serialport::Result<()> {
        self.inner.clear_break()
    }
}
fn open(origin: Instant, events: Events) -> Result<Bus, String> {
    // Same settings and baud allowance as product Bus::open; wrapper captures every I/O chunk.
    let port = serialport::new("COM5", 1_000_000)
        .data_bits(DataBits::Eight)
        .stop_bits(StopBits::One)
        .flow_control(FlowControl::None)
        .parity(Parity::None)
        .timeout(Duration::from_millis(TIMEOUT_MS))
        .open()
        .map_err(|e| format!("Cannot open COM5: {e}"))?;
    let mut port = CapturedPort {
        inner: port,
        origin,
        events,
    };
    port.write_data_terminal_ready(true)
        .map_err(|e| e.to_string())?;
    port.write_request_to_send(false)
        .map_err(|e| e.to_string())?;
    port.clear(ClearBuffer::All).map_err(|e| e.to_string())?;
    Ok(Bus::from_port(Box::new(port), Protocol::ScServo))
}
fn device_json(d: &Device) -> Value {
    json!({"id":d.id,"identity":d.identity,"endian":d.endian,"name":d.name,
        "profile":{"major":d.profile.major,"minor_start":d.profile.minor_start,
            "minor_end":d.profile.minor_end,"endian":d.profile.endian,
            "registers":d.profile.registers.iter().map(|r|json!({"address":r.address,"name":r.name,
                "width":r.width,"default":r.default,"sign_bit":r.sign_bit,"region":r.region,
                "access":r.access,"min":r.min,"max":r.max})).collect::<Vec<_>>()},
        "debug":{"major":d.debug.major,"minor_start":d.debug.minor_start,"minor_end":d.debug.minor_end,
            "endian":d.debug.endian,"feedback_start":d.debug.feedback_start,"feedback_end":d.debug.feedback_end,
            "control_start":d.debug.control_start,"position_scale":d.debug.position_scale,
            "speed_scale":d.debug.speed_scale,"target_position":d.debug.target_position,
            "torque_switch":d.debug.torque_switch,"reserved":d.debug.reserved}})
}
fn feedback_json(f: &Feedback) -> Value {
    json!({"values":f.values,"status":f.status,"goal_speed":f.goal_speed,"raw_csv":f.raw_csv})
}
fn error(report: &mut Value, phase: &str, message: impl Into<String>) {
    report["success"] = json!(false);
    report["errors"]
        .as_array_mut()
        .unwrap()
        .push(json!({"phase":phase,"error":message.into()}));
}
fn snapshot(bus: &mut Bus, report: &mut Value, label: &str) {
    let mut result = json!({});
    for (key, address, count) in [("eprom", 0, 40), ("default", 78, 6)] {
        match bus.read(ID, address, count) {
            Ok(bytes) => result[key] = json!(hex(&bytes)),
            Err(message) => {
                error(report, &format!("{label}.{key}"), &message);
                result[format!("{key}_error")] = json!(message);
            }
        }
    }
    report[label] = result;
}
fn sample(
    bus: &mut Bus,
    d: &Device,
    origin: Instant,
    report: &mut Value,
    phase: &str,
) -> Result<Feedback, String> {
    let start = Instant::now();
    let result = device::feedback(bus, d);
    let mut record = json!({"phase":phase,"us":start.duration_since(origin).as_micros(),"duration_us":start.elapsed().as_micros()});
    match &result {
        Ok(f) => record
            .as_object_mut()
            .unwrap()
            .extend(feedback_json(f).as_object().unwrap().clone()),
        Err(message) => record["error"] = json!(message),
    }
    report["samples"].as_array_mut().unwrap().push(record);
    result
}
fn value(values: &BTreeMap<u16, i32>, address: u16) -> Result<i32, String> {
    values
        .get(&address)
        .copied()
        .ok_or_else(|| format!("Required register {address} was not read"))
}
fn targets(prior: i32, current: f64, limits: (i32, i32)) -> Result<([i32; 3], (f64, f64)), String> {
    if limits != (20, 1003) {
        return Err(format!(
            "Unexpected angle limits {limits:?}; expected 20..1003"
        ));
    }
    let low = limits.0 + 10;
    let high = limits.1 - 10;
    if !current.is_finite()
        || !(low as f64..=high as f64).contains(&current)
        || (current - prior as f64).abs() > 20.0
    {
        return Err("Initial position or prior target is outside the guarded baseline".into());
    }
    let goals = [
        prior.saturating_add(8).clamp(low, high),
        prior.saturating_sub(8).clamp(low, high),
        prior.clamp(low, high),
    ];
    if goals
        .iter()
        .any(|goal| (*goal as f64 - current).abs() > 20.0)
        || goals[2] != prior
    {
        return Err("A goal or restore target would exceed 20 counts from the baseline".into());
    }
    Ok((
        goals,
        (
            (low as f64).max(current - 20.0),
            (high as f64).min(current + 20.0),
        ),
    ))
}
fn safety(f: &Feedback, window: (f64, f64)) -> Result<(), String> {
    let [position, _, _, _, _, temperature, voltage, _] = f.values;
    if f.status != 0
        || !position.is_finite()
        || !temperature.is_finite()
        || !voltage.is_finite()
        || voltage < 4.5
        || temperature > 50.0
        || position < window.0
        || position > window.1
    {
        return Err(format!("Safety guard: status={}, position={position}, temperature={temperature}, voltage={voltage}, window={window:?}",f.status));
    }
    Ok(())
}
fn motion(goal: i32) -> Motion {
    Motion {
        position: goal,
        acceleration: 0,
        speed: 100,
        torque: 0,
    }
}
struct Movement {
    prior: i32,
    prior_motion_bytes: [u8; 7],
    attempted: bool,
    window: (f64, f64),
}
fn move_run(
    bus: &mut Bus,
    d: &Device,
    values: &BTreeMap<u16, i32>,
    origin: Instant,
    report: &mut Value,
    state: &mut Option<Movement>,
) -> Result<(), String> {
    if d.identity != IDENTITY
        || d.endian != 1
        || bus.protocol != Protocol::ScServo
        || d.debug.control_start != 41
        || d.debug.feedback_start != 56
        || d.debug.torque_switch != 40
    {
        return Err("Unexpected identity, protocol or control profile; movement refused".into());
    }
    let prior_motion_bytes: [u8; 7] = bus
        .read(ID, 41, 7)?
        .try_into()
        .map_err(|_| "Short motion-state read")?;
    let prior = i32::from(u16::from_be_bytes([
        prior_motion_bytes[1],
        prior_motion_bytes[2],
    ]));
    let position_bytes = bus.read(ID, 56, 2)?;
    let raw_position = i32::from(u16::from_be_bytes(
        position_bytes
            .try_into()
            .map_err(|_| "Short position read")?,
    ));
    let base = sample(bus, d, origin, report, "baseline")?;
    let current = base.values[0];
    if value(values, 40)? != 1
        || bus.read(ID, 40, 1)? != [1]
        || (current - raw_position as f64).abs() > 20.0
    {
        return Err(
            "Torque must already be enabled and baseline reads must agree within 20 counts".into(),
        );
    }
    let (goals, window) = targets(prior, current, (value(values, 9)?, value(values, 11)?))?;
    safety(&base, window)?;
    report["movement_plan"] = json!({"prior_target_42":prior,"prior_position_56":raw_position,
        "baseline_position":current,"targets":goals,"safety_window":window,"prior_motion_41_47":hex(&prior_motion_bytes),
        "acceleration":0,"speed":100,"torque_time":0,"write_mode":"Normal"});
    *state = Some(Movement {
        prior,
        prior_motion_bytes,
        attempted: false,
        window,
    });
    for goal in goals {
        let before = sample(bus, d, origin, report, "pre_motion")?;
        safety(&before, window)?;
        // A failed write can still have reached the device; cleanup must attempt restoration.
        state.as_mut().unwrap().attempted = true;
        let start = Instant::now();
        let result = device::motion(bus, d, &motion(goal), WriteMode::Normal, &[]);
        report["moves"].as_array_mut().unwrap().push(json!({"goal":goal,"us":start.duration_since(origin).as_micros(),
            "duration_us":start.elapsed().as_micros(),"error":result.as_ref().err(),"packet_status":bus.last_status}));
        result?;
        if bus.last_status != 0 {
            return Err(format!("Movement ACK reports status {}", bus.last_status));
        }
        let until = Instant::now() + Duration::from_secs(1);
        while Instant::now() < until {
            let f = sample(bus, d, origin, report, "motion")?;
            safety(&f, window)?;
            let remaining = until.saturating_duration_since(Instant::now());
            if remaining.is_zero() {
                break;
            }
            thread::sleep(Duration::from_millis(50).min(remaining));
        }
    }
    Ok(())
}
fn restore(bus: &mut Bus, d: &Device, state: &Movement, origin: Instant, report: &mut Value) {
    if !state.attempted {
        return;
    }
    let mut details = json!({"attempted":true,"target":state.prior,"expected_motion_41_47":hex(&state.prior_motion_bytes)});
    // Restore the exact original volatile motion block, including runtime and speed.
    match bus.write(d.id, 41, &state.prior_motion_bytes, WriteMode::Normal) {
        Ok(()) => {
            details["write_ok"] = json!(true);
            if bus.last_status != 0 {
                error(report, "restore_ack", format!("Status {}", bus.last_status));
            }
        }
        Err(message) => {
            details["write_error"] = json!(&message);
            error(report, "restore_write", message);
        }
    }
    thread::sleep(Duration::from_millis(300));
    match sample(bus, d, origin, report, "restored") {
        Ok(f) => {
            details["feedback"] = feedback_json(&f);
            if let Err(message) = safety(&f, state.window) {
                error(report, "restore_feedback_guard", message);
            }
        }
        Err(message) => error(report, "restore_feedback", message),
    }
    match bus.read(ID, 41, 7) {
        Ok(bytes) if bytes.len() == 7 => {
            let target = i32::from(u16::from_be_bytes([bytes[1], bytes[2]]));
            details["readback_target"] = json!(target);
            details["readback_motion_41_47"] = json!(hex(&bytes));
            details["target_matches"] = json!(target == state.prior);
            details["motion_bytes_match"] = json!(bytes.as_slice() == state.prior_motion_bytes);
            if bytes.as_slice() != state.prior_motion_bytes {
                error(
                    report,
                    "restore_readback",
                    format!(
                        "Expected motion {}, received {}",
                        hex(&state.prior_motion_bytes),
                        hex(&bytes)
                    ),
                );
            }
        }
        Ok(bytes) => error(
            report,
            "restore_readback",
            format!("Short motion read: {} bytes", bytes.len()),
        ),
        Err(message) => error(report, "restore_readback", message),
    }
    report["restoration"] = details;
}
fn run(mode: &str, origin: Instant, events: Events, report: &mut Value) -> Result<(), String> {
    let sc = catalog::Catalog::embedded(Protocol::ScServo, false)?;
    let pwm = catalog::Catalog::embedded(Protocol::Pwm, false)?;
    let modbus = catalog::Catalog::embedded(Protocol::Modbus, false)?;
    let mut bus = open(origin, events)?;
    report["actual_timeout_ms"] = json!(bus.timeout_ms());
    let (protocol, d) = device::identify_auto_with_catalogs(&mut bus, ID, &sc, &pwm, &modbus)?;
    report["protocol"] = json!(protocol);
    report["device"] = device_json(&d);
    if d.identity != IDENTITY || protocol != Protocol::ScServo {
        return Err("Unexpected physical device; required ID9 identity [0,5,1,5,35]".into());
    }
    snapshot(&mut bus, report, "before");
    let mut movement = None;
    let work = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| -> Result<(), String> {
        let values = parameters::read_all(&mut bus, &d)?;
        let map: BTreeMap<_, _> = values.iter().copied().collect();
        report["parameters"] = json!(map);
        let poll = parameters::read_poll(&mut bus, &d)?;
        report["poll"] =
            json!({"values":poll.values,"any_success":poll.any_success,"failures":poll.failures});
        if !poll.any_success || !poll.failures.is_empty() {
            error(
                report,
                "parameter_poll",
                format!("Incomplete poll: {:?}", poll.failures),
            );
        }
        if mode == "move" {
            if report["success"] != true {
                return Err("Pre-movement read checks failed".into());
            }
            move_run(&mut bus, &d, &map, origin, report, &mut movement)?;
        } else {
            for _ in 0..100 {
                if let Err(message) = sample(&mut bus, &d, origin, report, "read") {
                    error(report, "feedback", message);
                }
                thread::sleep(Duration::from_millis(10));
            }
            let mut stats = communication::Stats::default();
            for index in 0..20 {
                let start = Instant::now();
                let result = communication::probe(&mut bus, &d, &mut stats);
                report["communication_attempts"].as_array_mut().unwrap().push(json!({"index":index,"us":start.duration_since(origin).as_micros(),"duration_us":start.elapsed().as_micros(),"error":result.as_ref().err()}));
                if let Err(message) = result {
                    error(report, "communication", message);
                }
            }
            report["communication"] = json!({"id":stats.id,"successes":stats.successes,"failures":stats.failures,
                "last_us":stats.last_us,"average_us":stats.average_us,"kbps":stats.kbps});
        }
        Ok(())
    }));
    match work {
        Ok(Err(message)) => error(report, "run", message),
        Err(_) => error(report, "run", "Unexpected Rust panic; cleanup attempted"),
        Ok(Ok(())) => {}
    }
    if let Some(state) = &movement {
        restore(&mut bus, &d, state, origin, report);
    }
    snapshot(&mut bus, report, "after");
    if let (Some(before), Some(after)) = (report["before"].as_object(), report["after"].as_object())
    {
        let same = ["eprom", "default"].iter().all(|key| {
            before.get(*key).and_then(Value::as_str).is_some()
                && before.get(*key) == after.get(*key)
        });
        report["persistent_memory_unchanged"] = json!(same);
        if !same {
            error(
                report,
                "persistent_memory",
                "Before/after EPROM or DEFAULT differs or is unavailable",
            );
        }
    }
    report["tx_bytes"] = json!(bus.tx_bytes);
    report["rx_bytes"] = json!(bus.rx_bytes);
    Ok(())
}
fn main() {
    let args: Vec<_> = std::env::args_os().collect();
    if args.len() != 3 || !matches!(args[1].to_str(), Some("read" | "move")) {
        eprintln!("Usage: fd-live-com5-check.exe read|move NEW_REPORT.json. Opens COM5 only after valid arguments and output reservation.");
        std::process::exit(2);
    }
    let mode = args[1].to_str().unwrap();
    let output = PathBuf::from(&args[2]);
    let mut file = match OpenOptions::new()
        .write(true)
        .create_new(true)
        .open(&output)
    {
        Ok(file) => file,
        Err(error) => {
            eprintln!("Cannot reserve new report {}: {error}", output.display());
            std::process::exit(2);
        }
    };
    let origin = Instant::now();
    let events: Events = Arc::new(Mutex::new(vec![]));
    let mut report = json!({"implementation":"Rust product backend modules","mode":mode,"port":"COM5","baud":1000000,
        "parity":0,"timeout_ms":25,"effective_timeout_ms":TIMEOUT_MS,"id":ID,"dtr":true,"rts":false,
        "started_unix_ms":SystemTime::now().duration_since(UNIX_EPOCH).map(|v|v.as_millis()).unwrap_or(0),
        "success":true,"errors":[],"samples":[],"moves":[],"communication_attempts":[],
        "trace_kind":"successful Read/Write chunks and failed I/O attempts; chunks are not packet boundaries"});
    match std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        run(mode, origin, events.clone(), &mut report)
    })) {
        Ok(Err(message)) => error(&mut report, "setup", message),
        Err(_) => error(&mut report, "panic", "Unexpected panic"),
        Ok(Ok(())) => {}
    }
    match events.lock() {
        Ok(trace) => report["events"] = json!(*trace),
        Err(_) => error(&mut report, "trace", "Serial trace mutex poisoned"),
    };
    report["elapsed_us"] = json!(origin.elapsed().as_micros());
    let saved = serde_json::to_writer_pretty(&mut file, &report)
        .map_err(|e| e.to_string())
        .and_then(|_| file.flush().map_err(|e| e.to_string()))
        .and_then(|_| file.sync_all().map_err(|e| e.to_string()));
    if let Err(message) = saved {
        eprintln!("Report write failed: {message}");
        std::process::exit(2);
    }
    println!(
        "{}",
        json!({"success":report["success"],"errors":report["errors"],"report":output,"samples":report["samples"].as_array().unwrap().len(),"persistent_memory_unchanged":report["persistent_memory_unchanged"]})
    );
    std::process::exit(if report["success"] == true { 0 } else { 1 });
}

#[cfg(test)]
mod runner_tests {
    use super::*;
    #[test]
    fn goals_are_small_clamped_and_restore_prior() {
        assert_eq!(targets(630, 628.0, (20, 1003)).unwrap().0, [638, 622, 630]);
        assert_eq!(targets(30, 30.0, (20, 1003)).unwrap().0, [38, 30, 30]);
        assert!(targets(650, 628.0, (20, 1003)).is_err());
        assert!(targets(30, 0.0, (20, 1003)).is_err());
        assert!(targets(630, 628.0, (0, 1023)).is_err());
        assert!(targets(630, f64::NAN, (20, 1003)).is_err());
    }
    #[test]
    fn guard_rejects_fault_missing_fields_and_excursion() {
        let mut f = Feedback {
            values: [628.0, 630.0, 0.0, 0.0, 0.0, 23.0, 5.2, 0.0],
            status: 0,
            goal_speed: 100.0,
            raw_csv: None,
        };
        assert!(safety(&f, (608.0, 648.0)).is_ok());
        f.status = 1;
        assert!(safety(&f, (608.0, 648.0)).is_err());
        f.status = 0;
        for (index, value) in [(0, 649.0), (5, 51.0), (6, 4.4), (6, f64::NAN)] {
            let mut bad = f.clone();
            bad.values[index] = value;
            assert!(safety(&bad, (608.0, 648.0)).is_err());
        }
    }
    struct Peer {
        input: io::Cursor<Vec<u8>>,
        output: Arc<Mutex<Vec<u8>>>,
        timeout: Duration,
    }
    impl Read for Peer {
        fn read(&mut self, b: &mut [u8]) -> io::Result<usize> {
            if self.input.position() as usize == self.input.get_ref().len() {
                return Err(io::Error::new(
                    io::ErrorKind::NotConnected,
                    "scripted disconnect",
                ));
            }
            self.input.read(b)
        }
    }
    impl Write for Peer {
        fn write(&mut self, b: &[u8]) -> io::Result<usize> {
            self.output.lock().unwrap().extend_from_slice(b);
            Ok(b.len())
        }
        fn flush(&mut self) -> io::Result<()> {
            Ok(())
        }
    }
    impl SerialPort for Peer {
        fn name(&self) -> Option<String> {
            Some("no-hardware-script".into())
        }
        fn baud_rate(&self) -> serialport::Result<u32> {
            Ok(1_000_000)
        }
        fn data_bits(&self) -> serialport::Result<DataBits> {
            Ok(DataBits::Eight)
        }
        fn flow_control(&self) -> serialport::Result<FlowControl> {
            Ok(FlowControl::None)
        }
        fn parity(&self) -> serialport::Result<Parity> {
            Ok(Parity::None)
        }
        fn stop_bits(&self) -> serialport::Result<StopBits> {
            Ok(StopBits::One)
        }
        fn timeout(&self) -> Duration {
            self.timeout
        }
        fn set_baud_rate(&mut self, _: u32) -> serialport::Result<()> {
            Ok(())
        }
        fn set_data_bits(&mut self, _: DataBits) -> serialport::Result<()> {
            Ok(())
        }
        fn set_flow_control(&mut self, _: FlowControl) -> serialport::Result<()> {
            Ok(())
        }
        fn set_parity(&mut self, _: Parity) -> serialport::Result<()> {
            Ok(())
        }
        fn set_stop_bits(&mut self, _: StopBits) -> serialport::Result<()> {
            Ok(())
        }
        fn set_timeout(&mut self, v: Duration) -> serialport::Result<()> {
            self.timeout = v;
            Ok(())
        }
        fn write_request_to_send(&mut self, _: bool) -> serialport::Result<()> {
            Ok(())
        }
        fn write_data_terminal_ready(&mut self, _: bool) -> serialport::Result<()> {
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
            Ok(0)
        }
        fn bytes_to_write(&self) -> serialport::Result<u32> {
            Ok(0)
        }
        fn clear(&self, _: ClearBuffer) -> serialport::Result<()> {
            Ok(())
        }
        fn try_clone(&self) -> serialport::Result<Box<dyn SerialPort>> {
            Err(serialport::Error::new(
                serialport::ErrorKind::Unknown,
                "no clone in test",
            ))
        }
        fn set_break(&self) -> serialport::Result<()> {
            Ok(())
        }
        fn clear_break(&self) -> serialport::Result<()> {
            Ok(())
        }
    }
    fn selected() -> Device {
        let c = catalog::Catalog::embedded(Protocol::ScServo, false).unwrap();
        Device {
            id: ID,
            identity: IDENTITY,
            endian: 1,
            name: "SCS215".into(),
            profile: c.profile_for_endian(0, 5, 1).unwrap().clone(),
            debug: c.debug_profile_for_endian(0, 5, 1).unwrap().clone(),
        }
    }
    #[test]
    fn cleanup_restores_all_seven_bytes_and_captures_exact_transfers() {
        let origin = Instant::now();
        let events: Events = Arc::new(Mutex::new(vec![]));
        let prior = [7, 1, 22, 0, 5, 1, 44];
        let mut feedback = [0u8; 17];
        feedback[..2].copy_from_slice(&[1, 22]);
        feedback[6] = 52;
        feedback[7] = 23;
        let mut replies = protocol::sc_frame(ID, 0, &[]).unwrap();
        replies.extend(protocol::sc_frame(ID, 0, &feedback).unwrap());
        replies.extend(protocol::sc_frame(ID, 0, &prior).unwrap());
        let output = Arc::new(Mutex::new(vec![]));
        let peer = Peer {
            input: io::Cursor::new(replies),
            output: output.clone(),
            timeout: Duration::from_millis(26),
        };
        let port = CapturedPort {
            inner: Box::new(peer),
            origin,
            events: events.clone(),
        };
        let mut bus = Bus::from_port(Box::new(port), Protocol::ScServo);
        let mut report = json!({"success":true,"errors":[],"samples":[]});
        restore(
            &mut bus,
            &selected(),
            &Movement {
                prior: 278,
                prior_motion_bytes: prior,
                attempted: true,
                window: (258.0, 298.0),
            },
            origin,
            &mut report,
        );
        assert_eq!(report["success"], true);
        assert_eq!(report["restoration"]["motion_bytes_match"], true);
        let command = protocol::sc_write_frame(ID, 41, &prior, false).unwrap();
        assert!(output.lock().unwrap().starts_with(&command));
        let captured: Vec<u8> = events
            .lock()
            .unwrap()
            .iter()
            .filter(|e| e.direction == "tx")
            .flat_map(|e| {
                (0..e.hex.len())
                    .step_by(2)
                    .map(|i| u8::from_str_radix(&e.hex[i..i + 2], 16).unwrap())
            })
            .collect();
        assert_eq!(captured, *output.lock().unwrap());
    }
    #[test]
    fn cleanup_error_keeps_original_failure_and_attempts_readback() {
        let origin = Instant::now();
        let output = Arc::new(Mutex::new(vec![]));
        let peer = Peer {
            input: io::Cursor::new(vec![]),
            output: output.clone(),
            timeout: Duration::from_millis(26),
        };
        let mut bus = Bus::from_port(Box::new(peer), Protocol::ScServo);
        let mut report = json!({"success":false,"errors":[{"phase":"run","error":"initial fault"}],"samples":[]});
        restore(
            &mut bus,
            &selected(),
            &Movement {
                prior: 278,
                prior_motion_bytes: [7, 1, 22, 0, 5, 1, 44],
                attempted: true,
                window: (258.0, 298.0),
            },
            origin,
            &mut report,
        );
        let errors = report["errors"].as_array().unwrap();
        assert_eq!(errors[0]["error"], "initial fault");
        for phase in ["restore_write", "restore_feedback", "restore_readback"] {
            assert!(errors.iter().any(|error| error["phase"] == phase));
        }
        assert_eq!(report["success"], false);
        assert!(!output.lock().unwrap().is_empty());
    }
}
