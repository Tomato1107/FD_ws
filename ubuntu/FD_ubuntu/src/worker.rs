use crate::{
    catalog::Catalog,
    communication::{self, Stats},
    config_store::{self, Source},
    device::{self, Device, Feedback, Motion},
    firmware::{self, UploadOptions},
    formats::{self, FirmwareImage, ParameterFile},
    parameters,
    protocol::{Bus, Protocol, WriteMode},
};
use std::{
    collections::BTreeMap,
    path::PathBuf,
    sync::{
        atomic::{AtomicBool, Ordering},
        mpsc::{self, Receiver, Sender, SyncSender},
        Arc, Mutex,
    },
    thread,
    time::{Duration, Instant},
};

#[derive(Clone)]
pub struct Connection {
    pub port: String,
    pub baud: u32,
    pub parity: u8,
    pub timeout: u64,
    pub protocol: Protocol,
    pub english: bool,
}
#[derive(Clone)]
pub struct Sequence {
    pub motion: Motion,
    pub first: i32,
    pub last: i32,
    pub step: i32,
    pub delay_ms: u64,

    pub alternate: bool,
    pub mode: WriteMode,
    pub ids: Vec<u8>,
}
pub enum Command {
    Open(Connection),
    Close,
    Scan(u8, u8),
    Select(u8),
    Poll(bool, u64),
    Move(Motion, WriteMode, Vec<u8>),
    Torque(bool, WriteMode, Vec<u8>),
    Action,
    ReadParameters,
    Communication(bool),
    ClearStatistics,
    Write(u16, i32, bool),
    Backup,
    Page(usize),
    Export(PathBuf),
    Import(ParameterFile),
    Restore,
    Calibrate,
    Upload(FirmwareImage),
    OnlineFirmware(String),
    OnlineParameters,
    UpdateCatalog(bool),
    ConfigSource(Source),
    ImportCatalog(PathBuf),
    Sequence(Sequence),
    Stop,
    ResponseLevel(bool),
    SequenceUpdate(Motion, WriteMode, Vec<u8>),
    Language(bool),
    Shutdown,
}
pub enum Event {
    Opened,
    Notice(String),
    CommunicationStats(Vec<Stats>, u64, u64),
    Closed,
    Device(Protocol, Device),
    Found(Protocol, Device),
    DeviceCleared,
    IdChanged(u8, u8),
    ConnectionSettings(u32, u8),
    ScanProgress(u8),
    Feedback(Feedback, u128, u64, u64),
    TorqueState(Option<bool>),
    Parameters(Vec<(u16, i32)>),
    ParameterStatus(Option<u8>),
    Firmware(FirmwareImage, String, String),
    FirmwareMessage(String),
    ParameterFile(ParameterFile, String),
    Progress(usize, usize),
    Done(Result<String, String>),
    SequenceStopped,
    Error(String),
}
pub type Wakeup = Arc<Mutex<Option<Box<dyn Fn() + Send>>>>;

fn wake_ui(wakeup: &Wakeup) {
    if let Some(callback) = wakeup.lock().unwrap().as_ref() {
        callback();
    }
}

pub struct Worker {
    pub commands: SyncSender<Command>,
    pub events: Receiver<Event>,
    pub cancel: Arc<AtomicBool>,
    /// Persistent exit request, independent of per-operation cancellation.
    pub shutdown: Arc<AtomicBool>,
    /// Acquire-load before closing the UI: true only after Session and Bus are dropped.
    pub finished: Arc<AtomicBool>,
    pub wakeup: Wakeup,
    pub scan_selection: Arc<Mutex<Option<u8>>>,
}
impl Worker {
    pub fn request_scan_selection(&self, id: u8) {
        if !self.shutdown.load(Ordering::Acquire) && !self.cancel.load(Ordering::Relaxed) {
            *self.scan_selection.lock().unwrap() = Some(id);
        }
    }
    pub fn set_wakeup(&self, callback: Option<Box<dyn Fn() + Send>>) {
        *self.wakeup.lock().unwrap() = callback;
    }
}
struct Completion(Arc<AtomicBool>, Wakeup);
impl Drop for Completion {
    fn drop(&mut self) {
        self.0.store(true, Ordering::Release);
        wake_ui(&self.1);
    }
}
pub fn spawn() -> Worker {
    let (tx, rx) = mpsc::sync_channel(16);
    let (etx, erx) = mpsc::channel();
    let cancel = Arc::new(AtomicBool::new(false));
    let c = cancel.clone();
    let shutdown = Arc::new(AtomicBool::new(false));
    let shutdown_requested = shutdown.clone();
    let finished = Arc::new(AtomicBool::new(false));
    let wakeup: Wakeup = Arc::new(Mutex::new(None));
    let notify = wakeup.clone();
    let completion = Completion(finished.clone(), wakeup.clone());
    let scan_selection = Arc::new(Mutex::new(None));
    let pending_selection = scan_selection.clone();
    thread::spawn(move || {
        let _completion = completion;
        run(rx, etx, c, shutdown_requested, notify, pending_selection);
    });
    Worker {
        commands: tx,
        events: erx,
        cancel,
        shutdown,
        finished,
        wakeup,
        scan_selection,
    }
}
struct RunningSequence {
    config: Sequence,
    next: Instant,
    value: i32,

    toward_last: bool,
}
struct Session {
    scan_selection: Arc<Mutex<Option<u8>>>,
    shutdown: Arc<AtomicBool>,
    source: Source,
    found: BTreeMap<u8, Protocol>,
    known: BTreeMap<u8, Device>,
    page: usize,
    bus: Option<Bus>,
    catalog: Option<Catalog>,
    device: Option<Device>,
    english: bool,
    poll: bool,
    interval: Duration,
    last: Instant,
    sequence: Option<RunningSequence>,
    sweep_position: i32,
    communication: bool,
    stats: BTreeMap<u8, Stats>,
    comm_index: usize,
    parameter_poll: bool,
    parameter_failures: u8,
    parameter_cache: BTreeMap<u16, i32>,
}
impl Session {
    fn disconnect_if_lost(&mut self, events: &Sender<Event>, cancel: &AtomicBool) -> bool {
        let Some(error) = self
            .bus
            .as_ref()
            .and_then(|bus| bus.check_connected().err())
        else {
            return false;
        };
        cancel.store(true, Ordering::Relaxed);
        self.close(events);
        let _ = events.send(Event::Error(error));
        true
    }
    fn close(&mut self, events: &Sender<Event>) {
        *self.scan_selection.lock().unwrap() = None;
        self.stop_background(events);
        self.device = None;
        self.parameter_cache.clear();
        self.found.clear();
        self.known.clear();
        self.bus = None;
        let _ = events.send(Event::Closed);
    }
    fn apply_scan_selection(
        &mut self,
        catalogs: &config_store::Catalogs,
        events: &Sender<Event>,
        cancel: &AtomicBool,
    ) -> bool {
        let requested = self.scan_selection.lock().unwrap().take();
        if cancel.load(Ordering::Relaxed) || self.shutdown.load(Ordering::Acquire) {
            return false;
        }
        let Some(id) = requested else {
            return false;
        };
        if let (Some(&protocol), Some(device)) = (self.found.get(&id), self.known.get(&id)) {
            self.bus.as_mut().unwrap().protocol = protocol;
            self.catalog = Some(catalogs.get(protocol).clone());
            self.device = Some(device.clone());
            self.parameter_cache.clear();
            self.parameter_failures = 0;
            let _ = events.send(Event::Device(protocol, device.clone()));
            return true;
        }
        false
    }
    fn resume_scan_selection(&mut self, cancel: &AtomicBool) {
        if let Some(device) = &self.device {
            self.bus.as_mut().unwrap().protocol = self.found[&device.id];
            if !cancel.load(Ordering::Relaxed) && !self.shutdown.load(Ordering::Acquire) {
                self.poll = self.page == 0;
                self.parameter_poll = self.page == 1;
                self.last = Instant::now();
            }
        }
    }
    fn scan_with(
        &mut self,
        start: u8,
        end: u8,
        events: &Sender<Event>,
        cancel: &AtomicBool,
        catalogs: &config_store::Catalogs,
        mut identify: impl FnMut(
            &mut Bus,
            u8,
            &config_store::Catalogs,
        ) -> Result<(Protocol, Device), String>,
    ) -> Result<String, String> {
        *self.scan_selection.lock().unwrap() = None;
        if start > end || end > 253 {
            return Err("搜索起始 ID 大于结束 ID / Invalid ID range".into());
        }
        self.stop_background(events);
        self.device = None;
        self.parameter_cache.clear();
        self.found.clear();
        self.known.clear();
        let _ = events.send(Event::DeviceCleared);
        let _ = events.send(Event::SequenceStopped);
        if self.bus.is_none() {
            return Err("串口未打开".into());
        }
        let mut unknown = Vec::new();
        let mut order: Vec<u8> = (start..=end).collect();
        if end == 253 {
            order.pop();
            order.insert(0, 253);
        }
        for id in order {
            if self.disconnect_if_lost(events, cancel) {
                return Err(crate::serial_ports::DISCONNECTED.into());
            }
            self.apply_scan_selection(catalogs, events, cancel);
            if cancel.load(Ordering::Relaxed) || self.shutdown.load(Ordering::Acquire) {
                break;
            }
            let _ = events.send(Event::ScanProgress(id));
            match identify(self.bus.as_mut().unwrap(), id, catalogs) {
                Ok((protocol, device)) => {
                    self.found.insert(id, protocol);
                    self.known.insert(id, device.clone());
                    let _ = events.send(Event::Found(protocol, device));
                }
                Err(error) => {
                    if !error.to_lowercase().contains("timeout") && !error.contains("timed out") {
                        unknown.push(format!("ID {id}: {error}"));
                    }
                }
            }
        }
        // Consume a click made during the final probe, after its Found result is cached.
        if self.disconnect_if_lost(events, cancel) {
            return Err(crate::serial_ports::DISCONNECTED.into());
        }
        self.apply_scan_selection(catalogs, events, cancel);
        self.resume_scan_selection(cancel);
        if self.found.is_empty()
            && !unknown.is_empty()
            && !cancel.load(Ordering::Relaxed)
            && !self.shutdown.load(Ordering::Acquire)
        {
            let _ = events.send(Event::Error(
                unknown.into_iter().take(5).collect::<Vec<_>>().join("; "),
            ));
        }
        if self.found.is_empty()
            && !cancel.load(Ordering::Relaxed)
            && !self.shutdown.load(Ordering::Acquire)
        {
            return Err("串口已打开，但未收到有效舵机应答。检查舵机独立电源、总线转接板、接线、波特率和 ID 范围。 / Port opened, but no valid servo reply. Check servo power, bus adapter, wiring, baud rate and ID range.".into());
        }
        Ok(if self.english { "Stop" } else { "停止" }.into())
    }
    fn stop_background(&mut self, events: &Sender<Event>) {
        self.poll = false;
        self.parameter_poll = false;
        self.communication = false;
        if self.sequence.take().is_some() {
            let _ = events.send(Event::SequenceStopped);
        }
    }
    fn cancelled(&mut self, cancel: &AtomicBool, events: &Sender<Event>) -> bool {
        if !cancel.load(Ordering::Relaxed) && !self.shutdown.load(Ordering::Acquire) {
            return false;
        }
        self.stop_background(events);
        true
    }
    fn pwm_parameter_torque(&mut self, on: bool) -> Result<(), String> {
        if let (Some(bus), Some(device)) = (&mut self.bus, &self.device) {
            if bus.protocol == Protocol::Pwm && device.debug.torque_switch != 0 {
                // 0x40E8B0/0x408FC0 -> 0x408F60 writes 0 on entry, 1 on exit.
                device::torque(bus, device, on, WriteMode::Normal, &[])?;
            }
        }
        Ok(())
    }
    fn parameter_interval(&self) -> Duration {
        // 0x40E880 keeps the 100ms periodic timer running after timeouts.
        Duration::from_millis(100)
    }
    fn parameter_result(
        &mut self,
        result: Result<parameters::PollResult, String>,
        events: &Sender<Event>,
    ) {
        let success = match result {
            Ok(result) => {
                // Even DEFAULT-only success refreshes its retained buffer; the original
                // SC/PWM gate does not publish until another region also succeeds.
                self.parameter_cache.extend(result.values);
                result.any_success
            }
            Err(_) => false,
        };
        if !success {
            self.parameter_failures = self.parameter_failures.saturating_add(1);
            let _ = events.send(Event::ParameterStatus(None));
            return;
        }
        self.parameter_failures = 0;
        let data: Vec<_> = self.parameter_cache.iter().map(|(&a, &v)| (a, v)).collect();
        if let (Some(bus), Some(device)) = (&self.bus, &self.device) {
            if let Some(status) = parameter_status(bus.protocol, device, &data, bus.last_status) {
                let _ = events.send(Event::ParameterStatus(Some(status)));
            }
        }
        let _ = events.send(Event::Parameters(data));
    }
    fn check_sync(&self, mode: WriteMode, ids: &[u8]) -> Result<(), String> {
        if mode != WriteMode::Sync {
            return Ok(());
        }
        let selected = self.device.as_ref().ok_or("请选择设备")?;
        if ids.is_empty() {
            return Err("勾选同步写目标 / Check sync-write devices".into());
        }
        for id in ids {
            let d = self
                .known
                .get(id)
                .ok_or_else(|| format!("ID {id} 不在本次搜索结果中 / Not in the current search"))?;
            if self.found.get(id) != Some(&Protocol::ScServo)
                || d.endian != selected.endian
                || d.debug != selected.debug
            {
                return Err(format!(
                    "ID {id} 与所选设备协议或控制布局不同 / Incompatible sync-write target"
                ));
            }
        }
        Ok(())
    }
    fn selected(&mut self) -> Result<(&mut Bus, Device), String> {
        Ok((
            self.bus
                .as_mut()
                .ok_or("串口未打开 / Serial port is closed")?,
            self.device
                .clone()
                .ok_or("请选择已识别的设备 / Select an identified device")?,
        ))
    }
    fn execute(
        &mut self,
        command: Command,
        events: &Sender<Event>,
        cancel: &AtomicBool,
    ) -> Result<String, String> {
        // Track the visible page during cancellation without executing its hardware entry/exit actions.
        if cancel.load(Ordering::Relaxed) {
            if let Command::Page(page) = &command {
                self.stop_background(events);
                self.page = *page;
                return Ok(String::new());
            }
        }
        if self.cancelled(cancel, events)
            && !matches!(
                command,
                Command::Close
                    | Command::Stop
                    | Command::Communication(false)
                    | Command::ClearStatistics
                    | Command::Shutdown
            )
        {
            return Err("操作已取消 / Operation cancelled".into());
        }
        match command {
            Command::Open(c) => {
                *self.scan_selection.lock().unwrap() = None;
                let catalog = config_store::load(c.protocol, c.english, self.source)?;
                let bus = Bus::open(&c.port, c.baud, c.parity, c.timeout, c.protocol)?;
                self.bus = Some(bus);
                self.catalog = Some(catalog);
                self.device = None;
                self.parameter_cache.clear();
                self.english = c.english;
                let _ = events.send(Event::Opened);
                Ok(String::new())
            }
            Command::Close => {
                self.close(events);
                Ok(String::new())
            }
            Command::Scan(start, end) => {
                *self.scan_selection.lock().unwrap() = None;
                self.stop_background(events);
                let catalogs = config_store::all(self.english, self.source)?;
                self.scan_with(
                    start,
                    end,
                    events,
                    cancel,
                    &catalogs,
                    |bus, id, catalogs| {
                        device::identify_auto_with_catalogs(
                            bus,
                            id,
                            &catalogs.sc,
                            &catalogs.pwm,
                            &catalogs.modbus,
                        )
                    },
                )
            }
            Command::Select(id) => {
                *self.scan_selection.lock().unwrap() = None;
                self.stop_background(events);
                self.device = None;
                self.parameter_cache.clear();
                let _ = events.send(Event::SequenceStopped);
                let _ = events.send(Event::DeviceCleared);
                let bus = self.bus.as_mut().ok_or("串口未打开")?;
                let p = *self
                    .found
                    .get(&id)
                    .ok_or("设备不在搜索列表中 / Search for the device first")?;
                bus.protocol = p;
                self.catalog = Some(config_store::load(p, self.english, self.source)?);
                let d = device::identify(bus, id, self.catalog.as_ref().unwrap())?;
                self.sequence = None;
                let _ = events.send(Event::SequenceStopped);
                self.device = Some(d.clone());
                if self.page == 1 && !self.cancelled(cancel, events) {
                    self.pwm_parameter_torque(false)?;
                    self.parameter_poll = true;
                    self.parameter_failures = 0;
                }
                self.poll = self.page == 0;
                let _ = events.send(Event::Device(p, d));
                Ok(if self.english {
                    format!("Select ID:{id}")
                } else {
                    format!("选中ID:{id}")
                })
            }
            Command::Page(page) => {
                if page > 2 {
                    return Err("Invalid page".into());
                }
                let previous = self.page;
                self.stop_background(events);
                self.page = page;
                if previous == 1 && page != 1 {
                    self.pwm_parameter_torque(true)?;
                }
                if page == 1 && previous != 1 {
                    self.pwm_parameter_torque(false)?;
                }
                self.parameter_poll = page == 1 && self.device.is_some();
                self.parameter_failures = 0;
                self.poll = page == 0 && self.device.is_some();
                let _ = events.send(Event::SequenceStopped);
                Ok(String::new())
            }
            Command::Backup => {
                let (b, d) = self.selected()?;
                device::backup(b, &d)?;
                Ok("设备内部参数备份完成 / Parameters backed up inside the device".into())
            }
            Command::Poll(on, ms) => {
                self.poll = on;
                self.interval = Duration::from_millis(ms.clamp(5, 60000));
                Ok(String::new())
            }
            Command::Move(m, mode, ids) => {
                self.check_sync(mode, &ids)?;
                let (b, d) = self.selected()?;
                device::motion(b, &d, &m, mode, &ids)?;
                Ok("运动指令已发送 / Motion sent".into())
            }
            Command::Torque(on, mode, ids) => {
                self.check_sync(mode, &ids)?;
                let shutdown = self.shutdown.clone();
                let (b, d) = self.selected()?;
                let (state, result) = crate::torque::apply(b, &d, on, mode, &ids, || {
                    cancel.load(Ordering::Relaxed) || shutdown.load(Ordering::Acquire)
                });
                let _ = events.send(Event::TorqueState(state));
                result
            }
            Command::Action => {
                let (b, d) = self.selected()?;
                let result = b.action(d.id);
                let state = crate::torque::read(b, &d).ok();
                let _ = events.send(Event::TorqueState(state));
                result?;
                state.ok_or(
                    "异步指令已发送，但扭矩状态未确认 / Action sent; torque state unconfirmed",
                )?;
                Ok("异步指令已发送，扭矩状态已刷新 / Action sent; torque state refreshed".into())
            }
            Command::Communication(on) => {
                self.selected()?;
                self.poll = false;
                self.sequence = None;
                self.communication = on;
                Ok(if on {
                    "通信测试已开始 / Communication test started"
                } else {
                    "通信测试已停止 / Communication test stopped"
                }
                .into())
            }
            Command::ClearStatistics => {
                self.stats.clear();
                if let Some(bus) = &mut self.bus {
                    bus.tx_bytes = 0;
                    bus.rx_bytes = 0;
                }
                let _ = events.send(Event::CommunicationStats(vec![], 0, 0));
                Ok("通信统计已清除 / Communication statistics cleared".into())
            }
            Command::ReadParameters => {
                let (b, d) = self.selected()?;
                let data = parameters::read_all(b, &d)?;
                self.parameter_cache = data.iter().copied().collect();
                let _ = events.send(Event::Parameters(data));
                Ok("参数读取完成 / Parameters read".into())
            }
            Command::Write(a, v, allow_defaults) => {
                let english = self.english;
                let source = self.source;
                let old_id = self.device.as_ref().ok_or("请选择设备")?.id;
                let (b, mut d) = self.selected()?;
                parameters::write_value_with_defaults(b, &d, a, v, allow_defaults)?;
                if cancel.load(Ordering::Relaxed) {
                    return Err(
                        "操作已取消；参数可能已写入 / Cancelled; parameters may already be written"
                            .into(),
                    );
                }
                if let Some(id) = parameters::changed_id(&d, a, v) {
                    d.id = id;
                }
                let catalog = config_store::load(b.protocol, english, source)?;
                d = device::identify(b, d.id, &catalog)?;
                if cancel.load(Ordering::Relaxed) {
                    return Err("操作已取消 / Operation cancelled".into());
                }
                let data = parameters::read_all(b, &d)?;
                let p = b.protocol;
                let _ = events.send(Event::ConnectionSettings(b.baud()?, b.parity()?));
                if old_id != d.id {
                    let _ = events.send(Event::IdChanged(old_id, d.id));
                }
                self.parameter_cache = data.iter().copied().collect();
                let _ = events.send(Event::Device(p, d.clone()));
                let _ = events.send(Event::Parameters(data));
                self.found.remove(&old_id);
                self.known.remove(&old_id);
                self.found.insert(d.id, p);
                self.known.insert(d.id, d.clone());
                self.device = Some(d);
                Ok("参数已写入并重新读取 / Parameter written and read back".into())
            }
            Command::Export(path) => {
                let (b, d) = self.selected()?;
                let file = parameters::save(b, &d)?;
                let bytes = file.encode()?;
                formats::write_file(&path, &bytes)?;
                Ok(format!("已保存 / Saved: {}", path.display()))
            }
            Command::Import(file) => {
                let (b, d) = self.selected()?;
                parameters::apply(b, &d, &file)?;
                let _ = events.send(Event::ConnectionSettings(b.baud()?, b.parity()?));
                self.device = None;
                self.parameter_cache.clear();
                self.poll = false;
                let _ = events.send(Event::DeviceCleared);
                Ok("参数已载入；设备重启后重新搜索 / Parameters applied; search after device restart".into())
            }
            Command::Restore => {
                let (b, d) = self.selected()?;
                device::restore(b, &d)?;
                self.device = None;
                self.parameter_cache.clear();
                self.poll = false;
                let _ = events.send(Event::DeviceCleared);
                Ok("恢复指令已发送；请重新搜索 / Restore sent; search again".into())
            }
            Command::Calibrate => {
                let (b, d) = self.selected()?;
                device::calibrate(b, &d)?;
                Ok("中位校准指令已发送 / Calibration sent".into())
            }
            Command::Upload(image) => {
                self.sequence = None;
                self.poll = false;
                let bus = self.bus.as_mut().ok_or("串口未打开")?;
                let id = self.device.as_ref().map(|d| d.id).unwrap_or(1);
                if image.mode != firmware::FirmwareMode::Open && self.device.is_none() {
                    return Err("请选择与固件匹配的设备 / Select the matching device".into());
                }
                let expected = match bus.protocol {
                    Protocol::ScServo => firmware::FirmwareMode::Bus,
                    Protocol::Pwm => firmware::FirmwareMode::Pwm,
                    Protocol::Modbus => firmware::FirmwareMode::Modbus,
                };
                if image.mode != firmware::FirmwareMode::Open && image.mode != expected {
                    return Err(
                        "固件协议与所选设备不匹配 / Firmware protocol does not match the device"
                            .into(),
                    );
                }
                let options = UploadOptions {
                    device_id: id,
                    mode: image.mode,
                    binary: image.binary,
                    ..Default::default()
                };
                firmware::upload(bus, &image.data, &options, cancel, |a, t| {
                    let _ = events.send(Event::Progress(a, t));
                })?;
                self.device = None;
                self.parameter_cache.clear();
                let _ = events.send(Event::DeviceCleared);
                Ok("传输完成；重新搜索并核验设备版本 / Transfer complete; search and verify version".into())
            }
            Command::OnlineFirmware(prefix) => {
                let d = self.device.as_ref().ok_or("请选择设备")?;
                let protocol = self.bus.as_ref().ok_or("串口未打开")?.protocol;
                let prefix = if prefix == " " { "" } else { &prefix };
                let name = format!("{prefix}{}.{}", d.identity[3], d.identity[4]);
                online_firmware_result(
                    d,
                    protocol,
                    self.english,
                    !prefix.is_empty(),
                    firmware::fetch_online(&name),
                    events,
                )
            }
            Command::OnlineParameters => {
                let d = self.device.as_ref().ok_or("请选择设备")?;
                let name = format!("s{}.{}", d.identity[3], d.identity[4]);
                let json = firmware::fetch_online(&name)?;
                let file = formats::parse_online_response(
                    std::str::from_utf8(&json).map_err(|e| e.to_string())?,
                    512,
                )?
                .ok_or("没有在线参数 / No online parameters")?;
                let p = PathBuf::from(&file.filename);
                let ext = p
                    .extension()
                    .and_then(|s| s.to_str())
                    .ok_or("在线文件缺少扩展名")?;
                let start = d.profile.region_span("EPROM").map(|s| s.0).unwrap_or(0);
                let filedata = ParameterFile::decode(ext, &file.data, start)?;
                let _ = events.send(Event::ParameterFile(filedata, file.filename));
                Ok("在线参数已载入，等待写入 / Online parameters loaded for review".into())
            }
            Command::ConfigSource(source) => {
                config_store::all(self.english, source)?;
                self.source = source;
                self.device = None;
                self.parameter_cache.clear();
                self.poll = false;
                self.sequence = None;
                let _ = events.send(Event::DeviceCleared);
                Ok(if self.english {
                    format!("Catalog source: {source:?}; search again")
                } else {
                    format!(
                        "配置来源：{}；请重新搜索",
                        if source == Source::Local {
                            "当前目录"
                        } else {
                            "缓存"
                        }
                    )
                })
            }
            Command::ImportCatalog(folder) => {
                let result = config_store::import(&folder, self.english)?;
                self.source = Source::Cached;
                self.device = None;
                self.parameter_cache.clear();
                self.poll = false;
                self.sequence = None;
                let _ = events.send(Event::DeviceCleared);
                Ok(result)
            }
            Command::UpdateCatalog(english) => {
                self.english = english;
                self.sequence = None;
                self.device = None;
                self.parameter_cache.clear();
                self.poll = false;
                let _ = events.send(Event::DeviceCleared);
                config_store::update(self.english, |s| {
                    let _ = events.send(Event::Notice(s));
                })
            }
            Command::Sequence(c) => {
                self.check_sync(c.mode, &c.ids)?;
                self.selected()?;
                if c.delay_ms == 0 || c.first >= c.last || (!c.alternate && c.step <= 0) {
                    return Err("步长和延时必须有效 / Invalid step or delay".into());
                }
                let first_value = if c.alternate {
                    if self.sweep_position == c.first {
                        c.last
                    } else {
                        c.first
                    }
                } else {
                    c.first
                };
                self.sequence = Some(RunningSequence {
                    value: first_value,
                    next: Instant::now()
                        + if c.alternate {
                            Duration::ZERO
                        } else {
                            Duration::from_millis(c.delay_ms)
                        },

                    toward_last: !c.alternate || first_value == c.first,
                    config: c,
                });
                Ok("自动运动开始 / Sequence started".into())
            }
            Command::Stop => {
                self.sequence = None;
                let _ = events.send(Event::SequenceStopped);
                Ok("自动运动已停止 / Sequence stopped".into())
            }
            Command::SequenceUpdate(m, mode, ids) => {
                self.check_sync(mode, &ids)?;
                if let Some(r) = &mut self.sequence {
                    r.config.motion = m;
                    r.config.mode = mode;
                    r.config.ids = ids;
                }
                Ok(String::new())
            }
            Command::ResponseLevel(on) => {
                self.bus
                    .as_mut()
                    .ok_or("串口未打开")?
                    .set_response_level(on);
                Ok(String::new())
            }
            Command::Language(english) => {
                self.stop_background(events);
                self.device = None;
                self.parameter_cache.clear();
                let _ = events.send(Event::SequenceStopped);
                let _ = events.send(Event::DeviceCleared);
                self.english = english;
                if let Some(b) = &self.bus {
                    self.catalog = Some(config_store::load(b.protocol, english, self.source)?);
                }
                Ok("语言已切换，请重新选择设备 / Language changed; select the device again".into())
            }
            Command::Shutdown => Ok(String::new()),
        }
    }
}
fn parameter_status(
    protocol: Protocol,
    device: &Device,
    data: &[(u16, i32)],
    packet_status: u8,
) -> Option<u8> {
    if protocol != Protocol::Modbus {
        return Some(packet_status);
    }
    let register =
        device.profile.registers.iter().find(|r| {
            r.name.eq_ignore_ascii_case("Hardware Error Status") || r.name == "伺服状态"
        })?;
    data.iter()
        .find(|(address, _)| *address == register.address)
        .map(|(_, value)| *value as u8)
}

fn local_upload_time(milliseconds: i64) -> Option<String> {
    let seconds: libc::time_t = milliseconds / 1_000;
    let mut tm = std::mem::MaybeUninit::<libc::tm>::uninit();
    // SAFETY: both pointers refer to live correctly aligned storage; localtime_r initializes tm on success.
    let result = unsafe { libc::localtime_r(&seconds, tm.as_mut_ptr()) };
    if result.is_null() {
        return None;
    }
    // SAFETY: localtime_r returned a non-null pointer after initializing the output.
    let tm = unsafe { tm.assume_init() };
    if !(0..=8099).contains(&tm.tm_year) {
        return None;
    }
    Some(format!(
        "{}-{}-{} {}:{}:{}",
        tm.tm_year + 1900,
        tm.tm_mon + 1,
        tm.tm_mday,
        tm.tm_hour,
        tm.tm_min,
        tm.tm_sec
    ))
}

fn online_firmware_result(
    device: &Device,
    protocol: Protocol,
    english: bool,
    test_channel: bool,
    response: Result<Vec<u8>, String>,
    events: &Sender<Event>,
) -> Result<String, String> {
    let json = match response {
        Ok(bytes) if !bytes.is_empty() => bytes,
        result => {
            if let Err(error) = result {
                eprintln!("Online firmware request failed: {error}");
            }
            let message = if english {
                "Server no returned!"
            } else {
                "服务器无返回!"
            }
            .to_string();
            let _ = events.send(Event::FirmwareMessage(message.clone()));
            return Err(message);
        }
    };
    let parsed = (|| {
        formats::parse_online_response(
            std::str::from_utf8(&json).map_err(|e| e.to_string())?,
            firmware::MAX_FIRMWARE_SIZE,
        )
    })();
    let file = match parsed {
        Ok(Some(file)) => file,
        Ok(None) => {
            let message = match (english, test_channel) {
                (true, false) => "No firmware detected!",
                (true, true) => "No test firmware detected!",
                (false, false) => "没有检测到升级固件!",
                (false, true) => "没有检测到测试固件!",
            }
            .to_string();
            let (model, version) = if english {
                ("Model", "Version")
            } else {
                ("舵机型号", "固件版本")
            };
            let display = format!(
                "{model}:{}.{} [{}]\r\n{version}:{message}\r\n",
                device.identity[3], device.identity[4], device.name
            );
            let _ = events.send(Event::FirmwareMessage(display));
            return Err(message);
        }
        Err(error) => {
            let _ = events.send(Event::FirmwareMessage(error.clone()));
            return Err(error);
        }
    };
    let mode = match protocol {
        Protocol::ScServo => firmware::FirmwareMode::Bus,
        Protocol::Pwm => firmware::FirmwareMode::Pwm,
        Protocol::Modbus => firmware::FirmwareMode::Modbus,
    };
    let image = (|| {
        let path = PathBuf::from(&file.filename);
        let extension = path
            .extension()
            .and_then(|s| s.to_str())
            .ok_or("在线文件缺少扩展名")?;
        FirmwareImage::decode(extension, &file.data, mode)
    })();
    let image = match image {
        Ok(image) => image,
        Err(error) => {
            let _ = events.send(Event::FirmwareMessage(error.clone()));
            return Err(error);
        }
    };
    let display = online_firmware_text(device, &file, english, test_channel);
    let _ = events.send(Event::Firmware(image, file.filename, display));
    Ok(if english {
        "Online detection successful!"
    } else {
        "在线检测成功!"
    }
    .into())
}

fn online_firmware_text(
    device: &Device,
    file: &formats::OnlineFile,
    english: bool,
    test_channel: bool,
) -> String {
    let unknown = if english { "Unknown" } else { "未知" };
    let version = file.version.as_deref().unwrap_or(unknown);
    let date = file
        .created_date_ms
        .and_then(local_upload_time)
        .unwrap_or_else(|| unknown.into());
    let labels = if english {
        [
            "Model",
            if test_channel { "Test" } else { "Version" },
            "File",
            "Upload",
        ]
    } else {
        [
            "舵机型号",
            if test_channel {
                "测试固件"
            } else {
                "固件版本"
            },
            "固件文件",
            "上传时间",
        ]
    };
    format!(
        "{}:{}.{} [{}]\r\n{}:{}.{}-->{}\r\n{}:{}\r\n{}:{}\r\n",
        labels[0],
        device.identity[3],
        device.identity[4],
        device.name,
        labels[1],
        device.identity[0],
        device.identity[1],
        version,
        labels[2],
        file.filename,
        labels[3],
        date
    )
}

fn run(
    commands: Receiver<Command>,
    events: Sender<Event>,
    cancel: Arc<AtomicBool>,
    shutdown: Arc<AtomicBool>,
    wakeup: Wakeup,
    scan_selection: Arc<Mutex<Option<u8>>>,
) {
    let mut s = Session {
        scan_selection,
        shutdown: shutdown.clone(),
        source: Source::Cached,
        found: BTreeMap::new(),
        known: BTreeMap::new(),
        page: 0,
        bus: None,
        catalog: None,
        device: None,
        english: false,
        poll: false,
        interval: Duration::from_millis(50),
        last: Instant::now(),
        sequence: None,
        sweep_position: 0,
        communication: false,
        stats: BTreeMap::new(),
        comm_index: 0,
        parameter_poll: false,
        parameter_failures: 0,
        parameter_cache: BTreeMap::new(),
    };
    let mut last_torque_check = Instant::now();
    loop {
        if shutdown.load(Ordering::Acquire) {
            break;
        }
        s.disconnect_if_lost(&events, &cancel);
        match commands.recv_timeout(Duration::from_millis(5)) {
            Ok(Command::Shutdown) | Err(mpsc::RecvTimeoutError::Disconnected) => break,
            Ok(command) => {
                if shutdown.load(Ordering::Acquire) {
                    break;
                }
                let quiet = matches!(
                    command,
                    Command::Poll(..)
                        | Command::ResponseLevel(..)
                        | Command::Page(..)
                        | Command::SequenceUpdate(..)
                );
                let mutation = matches!(
                    command,
                    Command::Write(..)
                        | Command::Import(..)
                        | Command::Restore
                        | Command::Calibrate
                        | Command::Backup
                        | Command::Upload(..)
                );
                if mutation {
                    s.stop_background(&events);
                    let _ = events.send(Event::SequenceStopped);
                }
                if shutdown.load(Ordering::Acquire) {
                    break;
                }
                let result = s.execute(command, &events, &cancel);
                if shutdown.load(Ordering::Acquire) {
                    break;
                }
                if mutation && result.is_err() {
                    s.device = None;
                    s.parameter_cache.clear();
                    let _ = events.send(Event::DeviceCleared);
                    if let Some(bus) = &s.bus {
                        if let (Ok(baud), Ok(parity)) = (bus.baud(), bus.parity()) {
                            let _ = events.send(Event::ConnectionSettings(baud, parity));
                        }
                    }
                }
                if mutation && result.is_ok() && !s.cancelled(&cancel, &events) {
                    s.parameter_poll = s.page == 1 && s.device.is_some();
                }
                if quiet {
                    if let Err(e) = result {
                        let _ = events.send(Event::Error(e));
                    }
                } else {
                    let _ = events.send(Event::Done(result));
                    wake_ui(&wakeup);
                }
                s.disconnect_if_lost(&events, &cancel);
            }
            Err(mpsc::RecvTimeoutError::Timeout) => {}
        }
        // Never schedule another exchange after cancellation or before queued Shutdown.
        if shutdown.load(Ordering::Acquire) {
            break;
        }
        if s.cancelled(&cancel, &events) {
            continue;
        }
        let now = Instant::now();
        if s.sequence.as_ref().is_some_and(|r| now >= r.next) {
            let mut r = s.sequence.take().unwrap();
            if !r.config.alternate {
                r.value = if r.toward_last {
                    r.value.saturating_add(r.config.step)
                } else {
                    r.value.saturating_sub(r.config.step)
                };
                if r.value >= r.config.last {
                    r.toward_last = false;
                }
                if r.value <= r.config.first {
                    r.toward_last = true;
                }
            }
            let mut m = r.config.motion.clone();
            m.position = r.value;
            let result = s
                .selected()
                .and_then(|(b, d)| device::motion(b, &d, &m, r.config.mode, &r.config.ids));
            if let Err(e) = result {
                let _ = events.send(Event::Error(e));
                let _ = events.send(Event::SequenceStopped);
            } else {
                s.sweep_position = r.value;
                r.next = now + Duration::from_millis(r.config.delay_ms);
                if r.config.alternate {
                    r.value = if r.toward_last {
                        r.config.last
                    } else {
                        r.config.first
                    };
                    r.toward_last = !r.toward_last;
                }
                s.sequence = Some(r);
            }
        }
        if shutdown.load(Ordering::Acquire) {
            break;
        }
        if s.cancelled(&cancel, &events) {
            continue;
        }
        if s.communication && s.page == 2 && s.device.is_some() {
            let selected = s.device.clone().unwrap();
            let protocol = s.bus.as_ref().map(|b| b.protocol);
            let group: Vec<Device> = s
                .known
                .values()
                .filter(|d| {
                    communication::compatible(&selected, d)
                        && s.found.get(&d.id).copied() == protocol
                })
                .cloned()
                .collect();
            if !group.is_empty() {
                let d = &group[s.comm_index % group.len()];
                s.comm_index = s.comm_index.wrapping_add(1);
                if let Some(bus) = &mut s.bus {
                    let stats = s.stats.entry(d.id).or_default();
                    let _ = communication::test_step(bus, &selected, d, stats);
                    let _ = events.send(Event::CommunicationStats(
                        s.stats.values().cloned().collect(),
                        bus.tx_bytes,
                        bus.rx_bytes,
                    ));
                }
            }
        }
        if shutdown.load(Ordering::Acquire) {
            break;
        }
        if s.cancelled(&cancel, &events) {
            continue;
        }
        if s.parameter_poll
            && s.page == 1
            && s.device.is_some()
            && now.duration_since(s.last) >= s.parameter_interval()
        {
            s.last = now;
            let result = s.selected().and_then(|(b, d)| parameters::read_poll(b, &d));
            s.parameter_result(result, &events);
        }
        if shutdown.load(Ordering::Acquire) {
            break;
        }
        if s.cancelled(&cancel, &events) {
            continue;
        }
        if (s.poll || s.parameter_poll)
            && s.device.is_some()
            && now.duration_since(last_torque_check) >= Duration::from_millis(500)
        {
            last_torque_check = now;
            let state = s
                .selected()
                .and_then(|(b, d)| crate::torque::read(b, &d))
                .ok();
            let _ = events.send(Event::TorqueState(state));
        }
        if s.poll && s.device.is_some() && now.duration_since(s.last) >= s.interval {
            s.last = now;
            let start = Instant::now();
            match s
                .selected()
                .and_then(|(b, d)| device::feedback(b, &d).map(|f| (f, b.tx_bytes, b.rx_bytes)))
            {
                Ok((f, tx, rx)) => {
                    let _ = events.send(Event::Feedback(f, start.elapsed().as_micros(), tx, rx));
                }
                Err(e) => {
                    s.poll = false;
                    let _ = events.send(Event::TorqueState(None));
                    let _ =
                        events.send(Event::Error(format!("反馈已停止 / Feedback stopped: {e}")));
                }
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    fn session() -> Session {
        Session {
            scan_selection: Arc::new(Mutex::new(None)),
            shutdown: Arc::new(AtomicBool::new(false)),
            source: Source::Cached,
            found: BTreeMap::new(),
            known: BTreeMap::new(),
            page: 0,
            bus: None,
            catalog: None,
            device: None,
            english: false,
            poll: false,
            interval: Duration::from_millis(50),
            last: Instant::now(),
            sequence: None,
            sweep_position: 0,
            communication: false,
            stats: BTreeMap::new(),
            comm_index: 0,
            parameter_poll: false,
            parameter_failures: 0,
            parameter_cache: BTreeMap::new(),
        }
    }
    fn device(id: u8) -> Device {
        let c = Catalog::embedded(Protocol::ScServo, false).unwrap();
        Device {
            id,
            identity: [3, 0, 0, 9, 3],
            endian: 0,
            name: "STS3215".into(),
            profile: c.profile_for_endian(3, 0, 0).unwrap().clone(),
            debug: c.debug_profile_for_endian(3, 0, 0).unwrap().clone(),
        }
    }
    fn scan_catalogs() -> config_store::Catalogs {
        config_store::Catalogs {
            sc: Catalog::embedded(Protocol::ScServo, false).unwrap(),
            pwm: Catalog::embedded(Protocol::Pwm, false).unwrap(),
            modbus: Catalog::embedded(Protocol::Modbus, false).unwrap(),
        }
    }
    #[test]
    fn empty_scan_distinguishes_open_port_from_servo_detection() {
        let mut s = session();
        let (bus, sent) = wire::scripted(Protocol::ScServo, vec![]);
        s.bus = Some(bus);
        let (tx, _) = mpsc::channel();
        let error = s
            .scan_with(
                13,
                13,
                &tx,
                &AtomicBool::new(false),
                &scan_catalogs(),
                |_, _, _| Err("Serial response timed out".into()),
            )
            .unwrap_err();
        assert!(error.contains("no valid servo reply"));
        assert!(s.bus.is_some());
        assert!(sent().is_empty());
    }
    #[test]
    fn close_clears_search_cache_and_blocks_queued_motion_after_disconnect() {
        let mut s = session();
        let (bus, sent) = wire::scripted(Protocol::ScServo, vec![]);
        s.bus = Some(bus);
        s.device = Some(device(13));
        s.known.insert(13, device(13));
        s.found.insert(13, Protocol::ScServo);
        s.poll = true;
        s.parameter_poll = true;
        s.communication = true;
        *s.scan_selection.lock().unwrap() = Some(13);
        let (tx, rx) = mpsc::channel();
        s.close(&tx);
        assert!(s.bus.is_none() && s.device.is_none());
        assert!(s.known.is_empty() && s.found.is_empty());
        assert!(!s.poll && !s.parameter_poll && !s.communication);
        assert!(s.scan_selection.lock().unwrap().is_none());
        assert!(rx.try_iter().any(|e| matches!(e, Event::Closed)));
        assert!(s
            .execute(
                Command::Torque(true, WriteMode::Normal, vec![]),
                &tx,
                &AtomicBool::new(true)
            )
            .is_err());
        assert!(sent().is_empty());
    }
    #[test]
    fn scan_cached_latest_selection_continues_and_consumes_final_boundary() {
        for page in 0..3 {
            for english in [false, true] {
                let mut s = session();
                let (bus, sent) = wire::scripted(Protocol::ScServo, vec![]);
                s.bus = Some(bus);
                s.page = page;
                s.english = english;
                s.poll = true;
                s.parameter_poll = true;
                s.communication = true;
                let pending = s.scan_selection.clone();
                let (tx, rx) = mpsc::channel();
                let mut probes = Vec::new();
                let result = s
                    .scan_with(
                        1,
                        3,
                        &tx,
                        &AtomicBool::new(false),
                        &scan_catalogs(),
                        |bus, id, _| {
                            probes.push(id);
                            if id == 2 {
                                *pending.lock().unwrap() = Some(1);
                            }
                            if id == 3 {
                                assert_eq!(bus.protocol, Protocol::ScServo);
                                *pending.lock().unwrap() = Some(1);
                                *pending.lock().unwrap() = Some(2);
                            }
                            bus.protocol = Protocol::Modbus;
                            Ok((Protocol::ScServo, device(id)))
                        },
                    )
                    .unwrap();
                assert_eq!(result, if english { "Stop" } else { "停止" });
                assert_eq!(probes, [1, 2, 3]);
                assert_eq!(s.known.len(), 3);
                assert_eq!(s.device.as_ref().unwrap().id, 2);
                assert_eq!(s.bus.as_ref().unwrap().protocol, Protocol::ScServo);
                assert_eq!(
                    s.catalog.as_ref().unwrap().models,
                    scan_catalogs().sc.models
                );
                assert_eq!((s.poll, s.parameter_poll), (page == 0, page == 1));
                assert!(!s.communication && s.sequence.is_none());
                assert!(
                    sent().is_empty(),
                    "selection must not identify, read, poll or move"
                );
                let selected: Vec<_> = rx
                    .try_iter()
                    .filter_map(|event| match event {
                        Event::Device(_, d) => Some(d.id),
                        Event::Done(_) | Event::Feedback(..) | Event::Parameters(_) => {
                            panic!("scan selection performed extra work")
                        }
                        _ => None,
                    })
                    .collect();
                assert_eq!(selected, [1, 2]);
                assert!(pending.lock().unwrap().is_none());
            }
        }
    }
    #[test]
    fn scan_has_no_implicit_selection_and_clears_stale_mailbox() {
        let mut s = session();
        let (bus, sent) = wire::scripted(Protocol::ScServo, vec![]);
        s.bus = Some(bus);
        *s.scan_selection.lock().unwrap() = Some(1);
        let (tx, rx) = mpsc::channel();
        s.scan_with(
            1,
            2,
            &tx,
            &AtomicBool::new(false),
            &scan_catalogs(),
            |_, id, _| Ok((Protocol::ScServo, device(id))),
        )
        .unwrap();
        assert!(s.device.is_none() && !s.poll && !s.parameter_poll);
        assert!(!rx.try_iter().any(|e| matches!(e, Event::Device(..))));
        *s.scan_selection.lock().unwrap() = Some(2);
        s.execute(Command::Close, &tx, &AtomicBool::new(false))
            .unwrap();
        assert!(s.scan_selection.lock().unwrap().is_none());
        assert!(sent().is_empty());
    }
    #[test]
    fn scan_cancel_shutdown_restore_selection_without_poll_or_more_probes() {
        for shutdown in [false, true] {
            for english in [false, true] {
                let mut s = session();
                let (bus, sent) = wire::scripted(Protocol::ScServo, vec![]);
                s.bus = Some(bus);
                s.english = english;
                let pending = s.scan_selection.clone();
                let shutdown_flag = s.shutdown.clone();
                let cancel = AtomicBool::new(false);
                let mut probes = Vec::new();
                let (tx, _) = mpsc::channel();
                let result = s
                    .scan_with(1, 5, &tx, &cancel, &scan_catalogs(), |bus, id, _| {
                        probes.push(id);
                        if id == 2 {
                            *pending.lock().unwrap() = Some(1);
                        }
                        if id == 3 {
                            assert_eq!(bus.protocol, Protocol::ScServo);
                            *pending.lock().unwrap() = Some(2);
                            if shutdown {
                                shutdown_flag.store(true, Ordering::Release);
                            } else {
                                cancel.store(true, Ordering::Relaxed);
                            }
                        }
                        bus.protocol = Protocol::Modbus;
                        Ok((Protocol::ScServo, device(id)))
                    })
                    .unwrap();
                assert_eq!(result, if english { "Stop" } else { "停止" });
                assert_eq!(probes, [1, 2, 3]);
                assert_eq!(s.device.as_ref().unwrap().id, 1);
                assert_eq!(s.bus.as_ref().unwrap().protocol, Protocol::ScServo);
                assert!(!s.poll && !s.parameter_poll);
                assert!(pending.lock().unwrap().is_none());
                assert!(sent().is_empty());
            }
        }
    }
    #[test]
    fn normal_select_retains_original_bilingual_status() {
        for english in [false, true] {
            let mut s = session();
            s.english = english;
            let response = crate::protocol::sc_frame(1, 0, &[3, 0, 0, 9, 3]).unwrap();
            let (bus, _) = wire::scripted(Protocol::ScServo, vec![response]);
            s.bus = Some(bus);
            s.found.insert(1, Protocol::ScServo);
            let (tx, _) = mpsc::channel();
            assert_eq!(
                s.execute(Command::Select(1), &tx, &AtomicBool::new(false))
                    .unwrap(),
                if english { "Select ID:1" } else { "选中ID:1" }
            );
        }
    }
    #[test]
    fn scan_mailbox_api_keeps_latest_and_ignores_shutdown_requests() {
        let (commands, _) = mpsc::sync_channel(1);
        let (_, events) = mpsc::channel();
        let worker = Worker {
            commands,
            events,
            cancel: Arc::new(AtomicBool::new(false)),
            shutdown: Arc::new(AtomicBool::new(false)),
            finished: Arc::new(AtomicBool::new(false)),
            wakeup: Arc::new(Mutex::new(None)),
            scan_selection: Arc::new(Mutex::new(None)),
        };
        worker.request_scan_selection(1);
        worker.request_scan_selection(2);
        assert_eq!(*worker.scan_selection.lock().unwrap(), Some(2));
        worker.shutdown.store(true, Ordering::Release);
        worker.request_scan_selection(3);
        assert_eq!(*worker.scan_selection.lock().unwrap(), Some(2));
    }
    #[test]
    fn sync_targets_must_be_present_and_compatible() {
        let mut s = session();
        s.device = Some(device(1));
        s.found.insert(1, Protocol::ScServo);
        s.known.insert(1, device(1));
        assert!(s.check_sync(WriteMode::Sync, &[1]).is_ok());
        assert!(s.check_sync(WriteMode::Sync, &[]).is_err());
        assert!(s.check_sync(WriteMode::Sync, &[2]).is_err());
        let mut d = device(2);
        d.endian = 1;
        s.found.insert(2, Protocol::ScServo);
        s.known.insert(2, d);
        assert!(s.check_sync(WriteMode::Sync, &[1, 2]).is_err());
    }
    #[test]
    fn failed_selection_clears_previous_device_before_protocol_change() {
        let mut s = session();
        s.device = Some(device(1));
        s.poll = true;
        let (tx, rx) = mpsc::channel();
        assert!(s
            .execute(Command::Select(2), &tx, &AtomicBool::new(false))
            .is_err());
        assert!(s.device.is_none());
        assert!(!s.poll);
        assert!(rx.try_iter().any(|e| matches!(e, Event::DeviceCleared)));
    }
    #[test]
    fn cancellation_disables_every_background_source_and_rejects_pending_write() {
        let mut s = session();
        s.device = Some(device(1));
        s.page = 1;
        s.poll = true;
        s.parameter_poll = true;
        s.communication = true;
        let (tx, rx) = mpsc::channel();
        let error = s
            .execute(Command::Write(5, 2, false), &tx, &AtomicBool::new(true))
            .unwrap_err();
        assert!(error.contains("cancelled"));
        assert!(!s.poll && !s.parameter_poll && !s.communication && s.sequence.is_none());
        assert!(s.device.is_some());
        assert!(rx
            .try_iter()
            .all(|event| !matches!(event, Event::Parameters(_) | Event::Feedback(..))));
    }
    #[test]
    fn parameter_timeout_retains_device_and100ms_timer_and_recovers_status() {
        let mut s = session();
        let (bus, _) = wire::scripted(Protocol::ScServo, vec![]);
        s.bus = Some(bus);
        s.device = Some(device(1));
        s.parameter_poll = true;
        let (tx, rx) = mpsc::channel();
        for _ in 0..10 {
            s.parameter_result(Err("scripted timeout".into()), &tx);
            assert_eq!(s.parameter_interval(), Duration::from_millis(100));
        }
        assert!(s.device.is_some() && s.parameter_poll);
        let failed: Vec<_> = rx.try_iter().collect();
        assert_eq!(failed.len(), 10);
        assert!(failed
            .iter()
            .all(|e| matches!(e, Event::ParameterStatus(None))));
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(5, 1)],
                any_success: true,
                failures: vec![],
            }),
            &tx,
        );
        assert_eq!(s.parameter_interval(), Duration::from_millis(100));
        assert_eq!(s.parameter_failures, 0);
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::ParameterStatus(Some(0))
        ));
        assert!(matches!(rx.try_recv().unwrap(), Event::Parameters(values) if values == [(5, 1)]));
        s.parameter_result(Err("new timeout".into()), &tx);
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::ParameterStatus(None)
        ));
    }
    #[test]
    fn partial_parameter_poll_keeps_old_values_and_sc_default_only_waits() {
        let mut s = session();
        let (bus, _) = wire::scripted(Protocol::ScServo, vec![]);
        s.bus = Some(bus);
        s.device = Some(device(1));
        s.parameter_poll = true;
        let (tx, rx) = mpsc::channel();
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(5, 1), (56, 10)],
                any_success: true,
                failures: vec![],
            }),
            &tx,
        );
        rx.try_iter().for_each(drop);
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(56, 20)],
                any_success: true,
                failures: vec![],
            }),
            &tx,
        );
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::ParameterStatus(Some(0))
        ));
        assert!(matches!(rx.try_recv().unwrap(), Event::Parameters(v) if v == [(5, 1), (56, 20)]));
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(100, 30)],
                any_success: false,
                failures: vec![],
            }),
            &tx,
        );
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::ParameterStatus(None)
        ));
        assert!(rx.try_recv().is_err());
        assert_eq!(s.parameter_cache.get(&100), Some(&30));
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(5, 2)],
                any_success: true,
                failures: vec![],
            }),
            &tx,
        );
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::ParameterStatus(Some(0))
        ));
        assert!(
            matches!(rx.try_recv().unwrap(), Event::Parameters(v) if v == [(5, 2), (56, 20), (100, 30)])
        );
        s.parameter_result(Err("Invalid configuration".into()), &tx);
        assert_eq!(s.parameter_cache.get(&56), Some(&20));
        assert!(s.device.is_some() && s.parameter_poll);
    }
    #[test]
    fn partial_modbus_status_uses_cached_register_and_context_reset_discards_values() {
        let mut s = session();
        let (bus, _) = wire::scripted(Protocol::Modbus, vec![]);
        s.bus = Some(bus);
        let mut d = device(1);
        d.profile = Catalog::embedded(Protocol::Modbus, false)
            .unwrap()
            .profile_for_endian(20, 0, 1)
            .unwrap()
            .clone();
        s.device = Some(d);
        let (tx, rx) = mpsc::channel();
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(256, 8), (1, 7)],
                any_success: true,
                failures: vec![],
            }),
            &tx,
        );
        rx.try_iter().for_each(drop);
        s.parameter_result(
            Ok(parameters::PollResult {
                values: vec![(1, 9)],
                any_success: true,
                failures: vec![],
            }),
            &tx,
        );
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::ParameterStatus(Some(8))
        ));
        assert!(matches!(rx.try_recv().unwrap(), Event::Parameters(v) if v == [(1, 9), (256, 8)]));
        s.execute(Command::Page(2), &tx, &AtomicBool::new(true))
            .unwrap();
        assert_eq!(s.parameter_cache.get(&256), Some(&8));
        assert!(s
            .execute(Command::Select(2), &tx, &AtomicBool::new(false))
            .is_err());
        assert!(s.parameter_cache.is_empty());
    }
    #[test]
    fn cancelled_page_change_cannot_restore_pwm_torque_or_restart_polling() {
        let mut s = session();
        s.device = Some(device(1));
        s.page = 1;
        s.parameter_poll = true;
        let (tx, _) = mpsc::channel();
        assert!(s
            .execute(Command::Page(0), &tx, &AtomicBool::new(true))
            .is_ok());
        assert_eq!(s.page, 0);
        assert!(!s.parameter_poll && !s.poll);
    }
    #[test]
    fn cancelled_page_updates_destination_without_hardware_then_resumes_correct_page() {
        let mut s = session();
        let (tx, _) = mpsc::channel();
        let cancel = AtomicBool::new(true);
        s.execute(Command::Page(1), &tx, &cancel).unwrap();
        assert_eq!(s.page, 1);
        assert!(!s.poll && !s.parameter_poll);
        s.device = Some(device(1));
        cancel.store(false, Ordering::Relaxed);
        s.execute(Command::Page(1), &tx, &cancel).unwrap();
        assert!(s.parameter_poll && !s.poll);
    }
    #[test]
    fn shutdown_signals_completion_and_disconnected_sender_also_finishes() {
        let worker = spawn();
        assert!(!worker.finished.load(Ordering::Acquire));
        worker.cancel.store(true, Ordering::Relaxed);
        worker.commands.send(Command::Shutdown).unwrap();
        let deadline = Instant::now() + Duration::from_secs(2);
        while !worker.finished.load(Ordering::Acquire) {
            assert!(Instant::now() < deadline, "worker did not finish");
            thread::sleep(Duration::from_millis(1));
        }
        assert!(worker.commands.send(Command::ReadParameters).is_err());
        let worker = spawn();
        let finished = worker.finished.clone();
        drop(worker);
        let deadline = Instant::now() + Duration::from_secs(2);
        while !finished.load(Ordering::Acquire) {
            assert!(
                Instant::now() < deadline,
                "disconnected worker did not finish"
            );
            thread::sleep(Duration::from_millis(1));
        }
    }

    #[test]
    fn torque_reports_readback_even_when_ack_is_lost_or_value_disagrees() {
        for (ack, value, expected_ok, expected_state) in [
            (true, Some(1), true, Some(true)),
            (true, Some(0), false, Some(false)),
            (false, Some(1), false, Some(true)),
            (true, None, false, None),
            (true, Some(2), false, None),
        ] {
            let replies = vec![
                if ack {
                    crate::protocol::sc_frame(1, 0, &[]).unwrap()
                } else {
                    vec![]
                },
                value
                    .map(|v| crate::protocol::sc_frame(1, 0, &[v]).unwrap())
                    .unwrap_or_default(),
            ];
            let (bus, sent) = wire::scripted(Protocol::ScServo, replies);
            let mut s = session();
            s.bus = Some(bus);
            s.device = Some(device(1));
            let (tx, rx) = mpsc::channel();
            let result = s.execute(
                Command::Torque(true, WriteMode::Normal, vec![]),
                &tx,
                &AtomicBool::new(false),
            );
            assert_eq!(result.is_ok(), expected_ok, "{result:?}");
            assert!(
                matches!(rx.try_recv().unwrap(),Event::TorqueState(state) if state==expected_state)
            );
            let mut expected = crate::protocol::sc_write_frame(1, 40, &[1], false).unwrap();
            expected.extend(crate::protocol::sc_read_frame(1, 40, 1).unwrap());
            assert_eq!(sent(), expected);
        }
    }
    #[test]
    fn deferred_torque_is_observed_only_after_action() {
        let replies = vec![
            crate::protocol::sc_frame(1, 0, &[]).unwrap(),
            crate::protocol::sc_frame(1, 0, &[0]).unwrap(),
            crate::protocol::sc_frame(1, 0, &[]).unwrap(),
            crate::protocol::sc_frame(1, 0, &[1]).unwrap(),
        ];
        let (bus, _) = wire::scripted(Protocol::ScServo, replies);
        let mut s = session();
        s.bus = Some(bus);
        s.device = Some(device(1));
        let (tx, rx) = mpsc::channel();
        let result = s
            .execute(
                Command::Torque(true, WriteMode::Deferred, vec![]),
                &tx,
                &AtomicBool::new(false),
            )
            .unwrap();
        assert!(result.contains("queued"));
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::TorqueState(Some(false))
        ));
        s.execute(Command::Action, &tx, &AtomicBool::new(false))
            .unwrap();
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::TorqueState(Some(true))
        ));
    }
    #[test]
    fn action_readback_handles_optional_late_ack_and_rejects_corruption() {
        for late_ack in [false, true] {
            let mut response = if late_ack {
                crate::protocol::sc_frame(1, 0, &[]).unwrap()
            } else {
                vec![]
            };
            response.extend(crate::protocol::sc_frame(1, 0, &[1]).unwrap());
            let (bus, _) = wire::scripted(Protocol::ScServo, vec![vec![], response]);
            let mut s = session();
            s.bus = Some(bus);
            s.device = Some(device(1));
            let (tx, rx) = mpsc::channel();
            s.execute(Command::Action, &tx, &AtomicBool::new(false))
                .unwrap();
            assert!(matches!(
                rx.try_recv().unwrap(),
                Event::TorqueState(Some(true))
            ));
        }
        let mut bad = crate::protocol::sc_frame(1, 0, &[]).unwrap();
        *bad.last_mut().unwrap() ^= 1;
        bad.extend(crate::protocol::sc_frame(1, 0, &[1]).unwrap());
        let (mut bus, _) = wire::scripted(Protocol::ScServo, vec![bad]);
        assert!(crate::torque::read(&mut bus, &device(1)).is_err());
    }
    #[test]
    fn sync_torque_requires_all_targets_and_reports_selected_device() {
        let replies = vec![
            vec![],
            crate::protocol::sc_frame(1, 0, &[1]).unwrap(),
            crate::protocol::sc_frame(2, 0, &[0]).unwrap(),
        ];
        let (bus, sent) = wire::scripted(Protocol::ScServo, replies);
        let mut s = session();
        s.bus = Some(bus);
        s.device = Some(device(1));
        for id in [1, 2] {
            s.found.insert(id, Protocol::ScServo);
            s.known.insert(id, device(id));
        }
        let (tx, rx) = mpsc::channel();
        let error = s
            .execute(
                Command::Torque(true, WriteMode::Sync, vec![1, 2]),
                &tx,
                &AtomicBool::new(false),
            )
            .unwrap_err();
        assert!(error.contains("ID 2"));
        assert!(matches!(
            rx.try_recv().unwrap(),
            Event::TorqueState(Some(true))
        ));
        let mut expected = crate::protocol::sc_sync_frame(&[1, 2], 40, &[1]).unwrap();
        expected.extend(crate::protocol::sc_read_frame(1, 40, 1).unwrap());
        expected.extend(crate::protocol::sc_read_frame(2, 40, 1).unwrap());
        assert_eq!(sent(), expected);
    }
    #[test]
    fn torque_unknown_register_and_cancellation_do_not_write() {
        let (mut bus, sent) = wire::scripted(Protocol::ScServo, vec![]);
        let mut d = device(1);
        d.debug.torque_switch = 0;
        assert!(
            crate::torque::apply(&mut bus, &d, true, WriteMode::Normal, &[], || false)
                .1
                .is_err()
        );
        d.debug.torque_switch = 40;
        assert!(
            crate::torque::apply(&mut bus, &d, true, WriteMode::Normal, &[], || true)
                .1
                .is_err()
        );
        assert!(sent().is_empty());
    }
    #[test]
    fn torque_reads_pwm_bytes_and_modbus_words() {
        let mut d = device(1);
        d.debug.torque_switch = 160;
        let (mut bus, sent) = wire::scripted(
            Protocol::Pwm,
            vec![crate::protocol::sc_frame(1, 0, &[1]).unwrap()],
        );
        assert!(crate::torque::read(&mut bus, &d).unwrap());
        assert_eq!(sent(), crate::protocol::sc_read_frame(1, 160, 1).unwrap());
        let mut response = vec![1, 3, 2, 0, 1];
        response.extend(crate::protocol::crc16_modbus(&response).to_le_bytes());
        let (mut bus, sent) = wire::scripted(Protocol::Modbus, vec![response]);
        assert!(crate::torque::read(&mut bus, &d).unwrap());
        assert_eq!(
            sent(),
            crate::protocol::modbus_read_frame(1, 129, 1).unwrap()
        );
    }
    mod wire {
        use crate::protocol::{Bus, Protocol};
        use serialport::{ClearBuffer, DataBits, FlowControl, Parity, SerialPort, StopBits};
        use std::{
            collections::VecDeque,
            sync::{Arc, Mutex},
        };
        use std::{
            io::{self, Read, Write},
            time::Duration,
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

        pub fn scripted(protocol: Protocol, replies: Vec<Vec<u8>>) -> (Bus, impl Fn() -> Vec<u8>) {
            let (bus, state) = bus(protocol, replies);
            (bus, move || state.lock().unwrap().sent.clone())
        }
    }
    #[test]
    fn pwm_page_entry_and_exit_write_configured_torque_address_once() {
        let replies = vec![crate::protocol::sc_frame(1, 0, &[]).unwrap(); 2];
        let (bus, sent) = wire::scripted(Protocol::Pwm, replies);
        let mut s = session();
        let mut d = device(1);
        d.debug.torque_switch = 160;
        s.bus = Some(bus);
        s.device = Some(d);
        let (tx, _) = mpsc::channel();
        let cancel = AtomicBool::new(false);
        s.execute(Command::Page(1), &tx, &cancel).unwrap();
        assert!(s.parameter_poll && !s.poll);
        s.execute(Command::Page(1), &tx, &cancel).unwrap();
        s.execute(Command::Page(0), &tx, &cancel).unwrap();
        assert!(!s.parameter_poll && s.poll);
        let mut expected = crate::protocol::sc_write_frame(1, 160, &[0], false).unwrap();
        expected.extend(crate::protocol::sc_write_frame(1, 160, &[1], false).unwrap());
        assert_eq!(sent(), expected);
    }
    #[test]
    fn pwm_toggle_failure_does_not_start_parameter_polling() {
        let (bus, sent) = wire::scripted(Protocol::Pwm, vec![]);
        let mut s = session();
        let mut d = device(1);
        d.debug.torque_switch = 160;
        s.bus = Some(bus);
        s.device = Some(d);
        let (tx, _) = mpsc::channel();
        assert!(s
            .execute(Command::Page(1), &tx, &AtomicBool::new(false))
            .is_err());
        assert!(!s.parameter_poll && !s.poll);
        assert_eq!(
            sent(),
            crate::protocol::sc_write_frame(1, 160, &[0], false).unwrap()
        );
    }
    #[test]
    fn non_pwm_and_absent_torque_register_do_not_write_on_page_changes() {
        for protocol in [Protocol::ScServo, Protocol::Modbus, Protocol::Pwm] {
            let (bus, sent) = wire::scripted(protocol, vec![]);
            let mut s = session();
            let mut d = device(1);
            if protocol == Protocol::Pwm {
                d.debug.torque_switch = 0;
            }
            s.bus = Some(bus);
            s.device = Some(d);
            let (tx, _) = mpsc::channel();
            let cancel = AtomicBool::new(false);
            s.execute(Command::Page(1), &tx, &cancel).unwrap();
            s.execute(Command::Page(2), &tx, &cancel).unwrap();
            assert!(sent().is_empty());
        }
    }
    #[test]
    fn parameter_status_uses_packet_flags_except_modbus_named_register() {
        let mut d = device(1);
        assert_eq!(
            parameter_status(Protocol::ScServo, &d, &[(65, 0x20)], 0x04),
            Some(0x04)
        );
        assert_eq!(parameter_status(Protocol::Pwm, &d, &[], 0x08), Some(0x08));
        let c = Catalog::embedded(Protocol::Modbus, false).unwrap();
        d.profile = c.profile_for_endian(20, 0, 1).unwrap().clone();
        assert_eq!(
            parameter_status(Protocol::Modbus, &d, &[(256, 0x120), (262, 1)], 0x04),
            Some(0x20)
        );
        assert_eq!(
            parameter_status(Protocol::Modbus, &d, &[(262, 1)], 0x04),
            None
        );
    }
    #[test]
    fn online_firmware_text_preserves_version_identity_and_metadata() {
        let d = device(1);
        let file = formats::OnlineFile {
            filename: "test.bin".into(),
            data: vec![1],
            version: Some("3.21".into()),
            model: Some("manufacturer-model".into()),
            created_date_ms: None,
        };
        let text = online_firmware_text(&d, &file, true, false);
        assert_eq!(
            text,
            "Model:9.3 [STS3215]\r\nVersion:3.0-->3.21\r\nFile:test.bin\r\nUpload:Unknown\r\n"
        );
        let zh = online_firmware_text(&d, &file, false, true);
        assert_eq!(zh, "舵机型号:9.3 [STS3215]\r\n测试固件:3.0-->3.21\r\n固件文件:test.bin\r\n上传时间:未知\r\n");
        {
            assert!(local_upload_time(1_700_000_000_000)
                .unwrap()
                .starts_with("2023-"));
            assert!(local_upload_time(i64::MAX).is_none());
        }
    }
    #[test]
    fn online_firmware_failure_messages_match_original_and_never_emit_image() {
        let d = device(1);
        for (english, test, message, display) in [
            (
                true,
                false,
                "No firmware detected!",
                "Model:9.3 [STS3215]\r\nVersion:No firmware detected!\r\n",
            ),
            (
                true,
                true,
                "No test firmware detected!",
                "Model:9.3 [STS3215]\r\nVersion:No test firmware detected!\r\n",
            ),
            (
                false,
                false,
                "没有检测到升级固件!",
                "舵机型号:9.3 [STS3215]\r\n固件版本:没有检测到升级固件!\r\n",
            ),
            (
                false,
                true,
                "没有检测到测试固件!",
                "舵机型号:9.3 [STS3215]\r\n固件版本:没有检测到测试固件!\r\n",
            ),
        ] {
            let (tx, rx) = mpsc::channel();
            assert_eq!(
                online_firmware_result(
                    &d,
                    Protocol::ScServo,
                    english,
                    test,
                    Ok(br#"{"data":null}"#.to_vec()),
                    &tx
                ),
                Err(message.into())
            );
            assert!(
                matches!(rx.try_recv().unwrap(), Event::FirmwareMessage(text) if text == display)
            );
            assert!(rx.try_recv().is_err());
        }
        for english in [false, true] {
            let expected = if english {
                "Server no returned!"
            } else {
                "服务器无返回!"
            };
            for response in [Ok(vec![]), Err("scripted connection timeout".into())] {
                let (tx, rx) = mpsc::channel();
                assert_eq!(
                    online_firmware_result(&d, Protocol::ScServo, english, false, response, &tx),
                    Err(expected.into())
                );
                assert!(
                    matches!(rx.try_recv().unwrap(), Event::FirmwareMessage(text) if text == expected)
                );
                assert!(rx.try_recv().is_err());
            }
        }
    }
    #[test]
    fn online_firmware_success_has_original_message_and_four_line_image_description() {
        let d = device(1);
        for english in [false, true] {
            let (tx, rx) = mpsc::channel();
            let response =
                br#"{"data":{"filename":"test.bin","wenjian":"AQ==","banben":"3.21"}}"#.to_vec();
            assert_eq!(
                online_firmware_result(&d, Protocol::ScServo, english, false, Ok(response), &tx)
                    .unwrap(),
                if english {
                    "Online detection successful!"
                } else {
                    "在线检测成功!"
                }
            );
            assert!(
                matches!(rx.try_recv().unwrap(), Event::Firmware(image, name, text) if image.data == [1] && name == "test.bin" && text.matches("\r\n").count() == 4)
            );
        }
        let (tx, rx) = mpsc::channel();
        assert!(online_firmware_result(
            &d,
            Protocol::ScServo,
            true,
            false,
            Ok(b"broken JSON".to_vec()),
            &tx
        )
        .is_err());
        assert!(matches!(rx.try_recv().unwrap(), Event::FirmwareMessage(_)));
        assert!(rx.try_recv().is_err());
    }
    #[test]
    fn persistent_shutdown_discards_queued_move_and_page_without_cancel() {
        let (commands, incoming) = mpsc::sync_channel(4);
        let (events, received) = mpsc::channel();
        commands
            .send(Command::Move(
                Motion {
                    position: 1,
                    acceleration: 0,
                    speed: 0,
                    torque: 0,
                },
                WriteMode::Normal,
                vec![],
            ))
            .unwrap();
        commands.send(Command::Page(1)).unwrap();
        let shutdown = Arc::new(AtomicBool::new(true));
        run(
            incoming,
            events,
            Arc::new(AtomicBool::new(false)),
            shutdown,
            Arc::new(Mutex::new(None)),
            Arc::new(Mutex::new(None)),
        );
        // A dispatched Move would emit Done(Err), Page would emit SequenceStopped.
        assert!(received.try_iter().next().is_none());
        assert!(commands.send(Command::ReadParameters).is_err());
    }
    #[test]
    fn completion_wakeup_follows_done_and_shutdown_and_can_detach() {
        let worker = spawn();
        let (notify, notifications) = mpsc::channel();
        worker.set_wakeup(Some(Box::new(move || {
            let _ = notify.send(());
        })));
        worker.commands.send(Command::ReadParameters).unwrap();
        notifications.recv_timeout(Duration::from_secs(1)).unwrap();
        assert!(matches!(
            worker.events.try_recv().unwrap(),
            Event::Done(Err(_))
        ));
        worker.shutdown.store(true, Ordering::Release);
        notifications.recv_timeout(Duration::from_secs(1)).unwrap();
        assert!(worker.finished.load(Ordering::Acquire));
        worker.set_wakeup(None);
        wake_ui(&worker.wakeup);
        assert!(notifications.try_recv().is_err());
    }
    #[test]
    fn shutdown_flag_finishes_without_queue_space_or_shutdown_command() {
        let worker = spawn();
        worker.shutdown.store(true, Ordering::Release);
        worker.cancel.store(false, Ordering::Relaxed);
        let deadline = Instant::now() + Duration::from_secs(2);
        while !worker.finished.load(Ordering::Acquire) {
            assert!(
                Instant::now() < deadline,
                "worker ignored persistent shutdown"
            );
            thread::sleep(Duration::from_millis(1));
        }
        assert!(worker.commands.send(Command::Page(1)).is_err());
    }
}
