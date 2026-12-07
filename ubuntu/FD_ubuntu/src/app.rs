use crate::{
    config_store::Source,
    device::{Device, Feedback, Motion},
    firmware::FirmwareMode,
    formats::{FirmwareImage, ParameterFile},
    protocol::{Protocol, WriteMode},
    worker::{self, Command, Event, Sequence},
};
use eframe::egui::{self, Color32};
mod file_ui;
mod native_ui;
use image::ImageEncoder;
use serde::{Deserialize, Serialize};
use std::{
    collections::BTreeMap,
    path::PathBuf,
    sync::atomic::Ordering,
    time::{Duration, Instant},
};

#[derive(Serialize, Deserialize)]
#[serde(default)]
struct Settings {
    port: String,
    baud: u32,
    parity: u8,
    timeout: u64,
    protocol: Protocol,
    english: bool,
    first: u8,
    last: u8,
    poll_ms: u64,
}
impl Default for Settings {
    fn default() -> Self {
        Self {
            port: String::new(),
            baud: 115200,
            parity: 0,
            timeout: 25,
            protocol: Protocol::ScServo,
            english: false,
            first: 0,
            last: 253,
            poll_ms: 50,
        }
    }
}
impl Settings {
    fn decode(bytes: &[u8]) -> Result<Self, String> {
        if bytes.len() > 65_536 {
            return Err("Settings file exceeds 64 KiB".into());
        }
        let mut settings: Self = serde_json::from_slice(bytes).map_err(|e| e.to_string())?;
        settings.baud = settings.baud.clamp(1200, 4_000_000);
        settings.parity = settings.parity.min(2);
        settings.timeout = settings.timeout.clamp(1, 10_000);
        settings.poll_ms = settings.poll_ms.clamp(5, 60_000);
        let maximum = if settings.protocol == Protocol::Modbus {
            247
        } else {
            253
        };
        let minimum = u8::from(settings.protocol == Protocol::Modbus);
        settings.first = settings.first.clamp(minimum, maximum);
        settings.last = settings.last.clamp(settings.first, maximum);
        Ok(settings)
    }
}
fn settings_path() -> Result<PathBuf, String> {
    Ok(crate::platform::config_directory()?.join("settings.json"))
}
fn clear_recording(path: &std::path::Path) -> Result<(), String> {
    use std::os::unix::fs::OpenOptionsExt;
    let file = std::fs::OpenOptions::new()
        .write(true)
        .create(true)
        .truncate(false)
        .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK)
        .open(path)
        .map_err(|e| e.to_string())?;
    if !file.metadata().map_err(|e| e.to_string())?.is_file() {
        return Err("The recording path must be a regular file".into());
    }
    file.set_len(0)
        .and_then(|()| file.sync_all())
        .map_err(|e| e.to_string())
}
fn online_command(command: &Command) -> bool {
    matches!(
        command,
        Command::UpdateCatalog(_) | Command::OnlineFirmware(_) | Command::OnlineParameters
    )
}
struct Smoke {
    directory: PathBuf,
    next_capture: Instant,
    pending: Option<usize>,
    files: Vec<String>,
    failure: Option<String>,
}
fn t(english: bool, zh: &str, en: &str) -> String {
    if english {
        en.into()
    } else {
        zh.into()
    }
}
fn entered(ui: &egui::Ui, response: &egui::Response) -> bool {
    response.lost_focus() && ui.input(|i| i.key_pressed(egui::Key::Enter) && !i.modifiers.shift)
}
fn firmware_mode(p: Protocol) -> FirmwareMode {
    match p {
        Protocol::ScServo => FirmwareMode::Bus,
        Protocol::Pwm => FirmwareMode::Pwm,
        Protocol::Modbus => FirmwareMode::Modbus,
    }
}
fn status_text(status: u8, english: bool) -> String {
    let mut labels = Vec::new();
    for (bit, zh, en) in [
        (1, "过压/欠压", "Over/undervoltage"),
        (2, "传感器出错", "Sensor error"),
        (4, "过热", "Overheating"),
        (8, "过流", "Overcurrent"),
        (32, "过载", "Overload"),
    ] {
        if status & bit != 0 {
            labels.push(t(english, zh, en));
        }
    }
    if status & !47 != 0 {
        labels.push(t(english, "其他故障", "Other fault"));
    }
    if labels.is_empty() {
        labels.push(t(english, "通信正常", "Normal"));
    }
    format!("{} (0x{status:02X})", labels.join(" · "))
}
#[derive(Clone)]
struct Sample {
    values: [f64; 8],
    goal_speed: f64,
}
enum Confirmation {
    Import(ParameterFile, String),
    Restore,
    Calibrate,
    Upload,
    ClearRecording,
    OverwriteExport(PathBuf),
}
pub struct App {
    settings: Settings,
    worker: worker::Worker,
    ports: Vec<String>,
    port_inventory: crate::serial_ports::Inventory,
    ports_checked: Instant,
    connected: bool,
    initializing: bool,
    busy: bool,
    status: String,
    error: Option<String>,
    devices: Vec<Device>,
    device_protocols: BTreeMap<u8, Protocol>,
    selected: Option<Device>,
    ids: Vec<u8>,
    tab: usize,
    mode: WriteMode,
    motion: Motion,
    torque_state: Option<bool>,
    polling: bool,
    feedback: Option<Feedback>,
    feedback_failed: bool,
    samples: Vec<Sample>,
    record: bool,
    record_seconds: u64,
    record_started: Instant,
    recorder: Option<crate::recording::Recording>,
    record_path: String,
    record_count: u64,
    allow_defaults: bool,
    curves: [bool; 8],
    x_window: f64,
    x_offset: f64,
    reference_min: f64,
    reference_max: f64,
    slider_max: i32,
    scan_first: i32,
    scan_last: i32,
    scan_delay: u64,
    step: i32,

    step_delay: u64,
    sequence: bool,
    values: BTreeMap<u16, i32>,
    register: Option<u16>,
    edit_value: i32,
    filter: String,
    firmware: Option<FirmwareImage>,
    firmware_name: String,
    hex_mode: FirmwareMode,
    progress: (usize, usize),
    confirm: Option<Confirmation>,
    pending_file: Option<file_ui::PendingFile>,
    response_level: bool,
    latency: u128,
    tx: u64,
    rx: u64,
    timeouts: u64,
    testing: bool,
    comm_stats: Vec<crate::communication::Stats>,
    parameter_status: Option<u8>,
    status_details: Option<String>,
    parameter_feedback_failed: bool,
    firmware_description: String,
    offline: bool,
    searching: bool,
    uploading: bool,
    closing: bool,
    pending_scan_selection: Option<u8>,
    pending_motion: Option<Motion>,
    sequence_update: Option<(i32, i32, i32, i32, WriteMode, Vec<u8>)>,
    smoke: Option<Smoke>,
}
impl App {
    pub fn new(cc: &eframe::CreationContext<'_>, options: crate::LaunchOptions) -> Self {
        let mut settings_error = None;
        let mut settings = if options.smoke_dir.is_some() {
            Settings::default()
        } else {
            match settings_path().and_then(|path| {
                crate::platform::read_private(&path, 65_536)?
                    .map(|bytes| Settings::decode(&bytes))
                    .unwrap_or_else(|| Ok(Settings::default()))
            }) {
                Ok(settings) => settings,
                Err(error) => {
                    settings_error = Some(error);
                    Settings::default()
                }
            }
        };
        if let Some(english) = options.english {
            settings.english = english;
        }
        let port_inventory = crate::serial_ports::available().unwrap_or_default();
        settings.port = port_inventory.selection(
            &settings.port,
            crate::serial_ports::is_device(&settings.port),
        );
        let ports = port_inventory.names.clone();
        let worker = worker::spawn();
        let initializing = options.smoke_dir.is_none()
            && worker
                .commands
                .try_send(Command::Language(settings.english))
                .is_ok();
        let context = cc.egui_ctx.clone();
        worker.set_wakeup(Some(Box::new(move || context.request_repaint())));
        cc.egui_ctx.set_visuals(egui::Visuals::light());
        let mut fonts = egui::FontDefinitions::default();
        for p in [
            "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
            "/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc",
            "/usr/share/fonts/truetype/arphic/uming.ttc",
        ] {
            if let Ok(bytes) = std::fs::read(p) {
                fonts
                    .font_data
                    .insert("Chinese".into(), egui::FontData::from_owned(bytes).into());
                fonts
                    .families
                    .get_mut(&egui::FontFamily::Proportional)
                    .unwrap()
                    .push("Chinese".into());
                fonts
                    .families
                    .get_mut(&egui::FontFamily::Monospace)
                    .unwrap()
                    .push("Chinese".into());
                break;
            }
        }
        cc.egui_ctx.set_fonts(fonts);
        let mut style = (*cc.egui_ctx.style()).clone();
        style.spacing.item_spacing = egui::vec2(7., 7.);
        style.spacing.button_padding = egui::vec2(10., 4.);
        cc.egui_ctx.set_style(style);
        Self {
            hex_mode: firmware_mode(settings.protocol),
            settings,
            worker,
            ports,
            port_inventory,
            ports_checked: Instant::now(),
            connected: false,
            initializing,
            busy: initializing,
            status: "未连接 / Disconnected".into(),
            error: settings_error,
            devices: vec![],
            device_protocols: BTreeMap::new(),
            selected: None,
            ids: vec![],
            tab: 0,
            mode: WriteMode::Normal,
            motion: Motion {
                position: 2047,
                acceleration: 0,
                speed: 0,
                torque: 0,
            },
            torque_state: None,
            polling: false,
            feedback: None,
            feedback_failed: false,
            samples: vec![],
            record: false,
            record_seconds: 0,
            record_started: Instant::now(),
            recorder: None,
            record_path: std::env::var_os("HOME")
                .map(PathBuf::from)
                .map(|path| path.join("FD_data.csv").display().to_string())
                .unwrap_or_else(|| "FD_data.csv".into()),
            record_count: 0,
            allow_defaults: false,
            curves: [true, false, true, true, false, false, false, false],
            x_window: 8.,
            x_offset: 0.,
            reference_min: 0.,
            reference_max: 0.,
            slider_max: 4095,
            scan_first: 0,
            scan_last: 1023,
            scan_delay: 2500,
            step: 4,

            step_delay: 20,
            sequence: false,
            values: BTreeMap::new(),
            register: None,
            edit_value: 0,
            filter: String::new(),
            firmware: None,
            firmware_name: String::new(),
            progress: (0, 0),
            confirm: None,
            pending_file: None,
            response_level: true,
            latency: 0,
            tx: 0,
            rx: 0,
            timeouts: 0,
            testing: false,
            comm_stats: vec![],
            parameter_status: None,
            status_details: None,
            parameter_feedback_failed: false,
            firmware_description: String::new(),
            offline: options.offline || options.smoke_dir.is_some(),
            searching: false,
            uploading: false,
            closing: false,
            pending_scan_selection: None,
            pending_motion: None,
            sequence_update: None,
            smoke: options.smoke_dir.map(|directory| Smoke {
                directory,
                next_capture: Instant::now() + Duration::from_millis(700),
                pending: None,
                files: vec![],
                failure: None,
            }),
        }
    }
    fn refresh_ports(&mut self, force: bool, editing: bool) {
        if !force && self.ports_checked.elapsed() < Duration::from_secs(1) {
            return;
        }
        self.ports_checked = Instant::now();
        if let Ok(inventory) = crate::serial_ports::available() {
            if !self.connected
                && !self.busy
                && !editing
                && (force || inventory != self.port_inventory)
            {
                self.settings.port = inventory.selection(
                    &self.settings.port,
                    crate::serial_ports::is_device(&self.settings.port),
                );
            }
            // Defer selection while a path is being typed; retry after focus leaves.
            if !editing && !self.busy && !self.connected {
                self.port_inventory = inventory;
                self.ports.clone_from(&self.port_inventory.names);
            } else {
                self.ports = inventory.names;
            }
        }
    }
    fn send(&mut self, command: Command) -> bool {
        if self.closing || self.smoke.is_some() {
            return false;
        }
        if self.offline && online_command(&command) {
            self.error = Some(t(
                self.settings.english,
                "当前为离线模式。重新启动并移除 --offline 后可使用在线功能。",
                "Offline mode is active. Restart without --offline to use online features.",
            ));
            return false;
        }
        if self.busy {
            self.error = Some(t(
                self.settings.english,
                "当前操作尚未完成",
                "Wait for the current operation",
            ));
            return false;
        }
        if let Command::Write(address, value, allow_defaults) = &command {
            if let Some(device) = &self.selected {
                if let Err(error) = crate::parameters::validate_write(
                    self.settings.protocol,
                    device,
                    *address,
                    *value,
                    *allow_defaults,
                ) {
                    self.error = Some(error);
                    return false;
                }
                let index = self.devices.iter().position(|d| d.id == device.id);
                if let Err(error) = crate::parameters::check_id_collision(
                    self.settings.protocol,
                    device,
                    *address,
                    *value,
                    &self.devices,
                    index,
                ) {
                    self.error = Some(error);
                    return false;
                }
            }
        }
        let searching = matches!(&command, Command::Scan(..));
        let uploading = matches!(&command, Command::Upload(_));
        let stopping = matches!(&command, Command::Stop | Command::Communication(false));
        if !stopping {
            self.worker.cancel.store(false, Ordering::Relaxed);
        }
        match self.worker.commands.try_send(command) {
            Ok(()) => {
                self.busy = true;
                self.searching = searching;
                self.uploading = uploading;
                self.error = None;
                true
            }
            Err(error) => {
                self.error = Some(error.to_string());
                false
            }
        }
    }
    fn quiet(&mut self, command: Command) -> bool {
        if self.closing {
            return false;
        }
        // Only an explicit idle feedback restart may release a previous Stop.
        if !self.busy && matches!(command, Command::Poll(true, _)) {
            self.worker.cancel.store(false, Ordering::Relaxed);
            self.error = None;
        }
        match self.worker.commands.try_send(command) {
            Ok(()) => true,
            Err(error) => {
                self.error = Some(error.to_string());
                false
            }
        }
    }
    fn stop(&mut self) {
        self.pending_motion = None;
        self.pending_scan_selection = None;
        self.worker.cancel.store(true, Ordering::Relaxed);
        self.sequence = false;
        self.testing = false;
        self.polling = false;
        self.record = false;
        self.recorder = None;
        if !self.busy {
            self.send(Command::Stop);
        }
    }
    fn request_close(&mut self) {
        self.closing = true;
        self.worker.shutdown.store(true, Ordering::Release);
        self.worker.cancel.store(true, Ordering::Relaxed);
        let _ = self.worker.commands.try_send(Command::Shutdown);
        self.record = false;
        self.recorder = None;
        self.pending_motion = None;
    }
    fn drain(&mut self) {
        while let Ok(event) = self.worker.events.try_recv() {
            match event {
                Event::Notice(s) => self.status = s,
                Event::CommunicationStats(stats, tx, rx) => {
                    self.timeouts = stats.iter().map(|s| s.failures).sum();
                    self.latency = stats.iter().map(|s| s.last_us).max().unwrap_or(0);
                    self.comm_stats = stats;
                    self.tx = tx;
                    self.rx = rx;
                }
                Event::Opened => {
                    self.connected = true;
                    self.status = "串口已打开 / Serial port open".into();
                }
                Event::Closed => {
                    self.testing = false;
                    self.sequence_update = None;
                    self.samples.clear();
                    self.torque_state = None;
                    self.feedback_failed = false;
                    self.parameter_status = None;
                    self.parameter_feedback_failed = false;
                    self.status = "未连接 / Disconnected".into();
                    self.clear_firmware();
                    self.record = false;
                    self.recorder = None;
                    self.register = None;
                    self.edit_value = 0;
                    self.pending_motion = None;
                    self.pending_scan_selection = None;
                    self.connected = false;
                    self.selected = None;
                    self.devices.clear();
                    self.device_protocols.clear();
                    self.ids.clear();
                    self.polling = false;
                    self.sequence = false;
                    self.values.clear();
                    self.feedback = None;
                }
                Event::Found(p, d) => {
                    self.device_protocols.insert(d.id, p);
                    if let Some(old) = self.devices.iter_mut().find(|x| x.id == d.id) {
                        *old = d;
                    } else {
                        self.devices.push(d);
                    }
                }
                Event::IdChanged(old, new) => {
                    self.devices.retain(|d| d.id != old);
                    self.device_protocols.remove(&old);
                    self.ids.retain(|id| *id != old);
                    self.status = format!("ID {old} → {new}");
                }
                Event::Device(p, d) => {
                    self.torque_state = None;
                    self.samples.clear();
                    self.feedback_failed = false;
                    self.clear_firmware();
                    self.hex_mode = firmware_mode(p);
                    self.parameter_status = None;
                    self.parameter_feedback_failed = false;
                    self.pending_motion = None;
                    self.record = false;
                    self.recorder = None;
                    self.register = None;
                    self.edit_value = 0;
                    self.device_protocols.insert(d.id, p);
                    self.settings.protocol = p;
                    self.polling = self.tab == 0;
                    let max = 4095 / i32::from(d.debug.position_scale.max(1));
                    self.slider_max = max;
                    self.motion.position = max / 2;
                    if let Some(old) = self.devices.iter_mut().find(|old| old.id == d.id) {
                        *old = d.clone();
                    } else {
                        self.devices.push(d.clone());
                    }
                    self.selected = Some(d);
                    self.values.clear();
                    self.feedback = None;
                }
                Event::DeviceCleared => {
                    self.torque_state = None;
                    self.samples.clear();
                    self.feedback_failed = false;
                    let progress = self.progress;
                    self.clear_firmware();
                    if self.uploading {
                        self.progress = progress;
                    }
                    self.testing = false;
                    self.pending_motion = None;
                    self.parameter_status = None;
                    self.parameter_feedback_failed = false;
                    self.register = None;
                    self.edit_value = 0;
                    self.record = false;
                    self.recorder = None;
                    self.sequence = false;
                    self.selected = None;
                    self.polling = false;
                    self.values.clear();
                    self.feedback = None;
                }
                Event::ConnectionSettings(baud, parity) => {
                    self.settings.baud = baud;
                    self.settings.parity = parity;
                }
                Event::ScanProgress(id) => {
                    self.status = format!(
                        "{} ID {id}",
                        t(self.settings.english, "正在搜索", "Searching")
                    )
                }
                Event::Feedback(f, us, tx, rx) => {
                    self.feedback_failed = false;
                    self.latency = us;
                    self.tx = tx;
                    self.rx = rx;
                    if self.record || self.tab == 0 {
                        self.samples.push(Sample {
                            values: f.values,
                            goal_speed: f.goal_speed,
                        });
                        if self.samples.len() > 10000 {
                            self.samples.drain(..self.samples.len() - 10000);
                        }
                    }
                    if let Some(recorder) = &mut self.recorder {
                        if let Some(raw) = f.raw_csv {
                            if let Err(error) = recorder.append(raw) {
                                self.error = Some(error);
                                self.record = false;
                            } else {
                                self.record_count += 1;
                            }
                        } else {
                            self.error=Some("设备反馈不含完整 CSV 字段，采集已停止 / CSV fields are incomplete; recording stopped".into());
                            self.record = false;
                        }
                    }
                    self.feedback = Some(f);
                }
                // Polling updates the measured values, never the user's edit draft.
                Event::TorqueState(state) => self.torque_state = state,
                Event::Parameters(data) => self.values.extend(data),
                Event::ParameterStatus(status) => {
                    self.parameter_status = status;
                    self.parameter_feedback_failed = status.is_none();
                }
                Event::FirmwareMessage(message) => self.firmware_description = message,
                Event::Firmware(image, name, description) => {
                    self.firmware_description = description;
                    self.firmware = Some(image);
                    self.firmware_name = name;
                    self.progress = (0, 0);
                }
                Event::ParameterFile(file, name) => {
                    self.confirm = Some(Confirmation::Import(file, name))
                }
                Event::Progress(a, b) => {
                    self.progress = (a, b);
                    self.status =
                        format!("{} {a}/{b}", t(self.settings.english, "升级", "Uploading"));
                }
                Event::Done(result) => {
                    let initializing = std::mem::take(&mut self.initializing);
                    self.busy = false;
                    self.searching = false;
                    self.uploading = false;
                    match result {
                        Ok(s) => {
                            if !initializing && !s.is_empty() {
                                self.status = s;
                            }
                        }
                        Err(e) => {
                            self.status = t(self.settings.english, "操作失败", "Operation failed");
                            self.error = Some(e);
                            self.sequence = false;
                        }
                    }
                }
                Event::SequenceStopped => self.sequence = false,
                Event::Error(e) => {
                    if e.contains("Feedback stopped") {
                        self.feedback_failed = true;
                        self.feedback = None;
                        self.polling = false;
                        self.record = false;
                        self.recorder = None;
                        self.timeouts += 1;
                    }
                    self.error = Some(e);
                }
            }
        }
        if !self.busy {
            if let Some(id) = self.pending_scan_selection.take() {
                if self.connected
                    && !self.worker.cancel.load(Ordering::Relaxed)
                    && self.selected.as_ref().map(|d| d.id) != Some(id)
                {
                    self.send(Command::Select(id));
                }
            }
        }
        if self.record
            && self.record_seconds != 0
            && self.record_started.elapsed().as_secs() >= self.record_seconds
        {
            self.record = false;
            self.status = t(
                self.settings.english,
                "记录已停止，可导出 CSV",
                "Recording stopped; export CSV",
            );
        }
        if !self.record {
            self.recorder = None;
        }
    }
    fn clear_firmware(&mut self) {
        self.firmware = None;
        self.firmware_name.clear();
        self.firmware_description.clear();
        self.progress = (0, 0);
        self.confirm = None;
    }
    fn confirmation(&mut self, ctx: &egui::Context) {
        let Some(c) = &self.confirm else { return };
        let e = self.settings.english;
        let detail=match c{
            Confirmation::Import(f,name)=>format!("{}\n{} · {} {}",name,t(e,"将写入设备参数","Apply parameters to device"),f.segments.len(),t(e,"段","segments")),
            Confirmation::OverwriteExport(path)=>format!("{}\n{}",path.display(),t(e,"替换已有参数文件？旧内容将被覆盖。","Replace the existing parameter file? Its contents will be overwritten.")),
            Confirmation::ClearRecording=>format!("{}\n{}",self.record_path,t(e,"这会清空文件，无法撤销。","This empties the file and cannot be undone.")),
            Confirmation::Restore=>t(e,"恢复设备参数可能改变 ID 和波特率。完成后需重新搜索。","Restoring parameters can change the ID and baud rate. Search again afterward."),
            Confirmation::Calibrate=>t(e,"将当前位置设为中位。请确认机械位置正确。","Set the current position as center. Check the mechanical position."),
            Confirmation::Upload=>format!("{}\n{}",self.firmware_name,t(e,"确认固件适用于当前设备。取消不能回滚已写入的数据。","Verify this firmware matches the device. Cancelling cannot undo data already written.")),
        };
        let mut apply = false;
        let mut close = ctx.input(|i| i.key_pressed(egui::Key::Escape));
        egui::Window::new(t(e, "确认设备操作", "Confirm device operation"))
            .collapsible(false)
            .resizable(false)
            .anchor(egui::Align2::CENTER_CENTER, [0., 0.])
            .show(ctx, |ui| {
                ui.label(detail);
                ui.horizontal(|ui| {
                    if ui.button(t(e, "取消", "Cancel")).clicked() {
                        close = true;
                    }
                    if ui.button(t(e, "确认执行", "Apply")).clicked() {
                        apply = true;
                    }
                });
            });
        if apply {
            if let Some(c) = self.confirm.take() {
                match c {
                    Confirmation::ClearRecording => {
                        match clear_recording(std::path::Path::new(&self.record_path)) {
                            Ok(()) => {
                                self.record_count = 0;
                                self.status = t(e, "采集文件已清空", "Data file emptied");
                            }
                            Err(error) => self.error = Some(error.to_string()),
                        }
                    }
                    Confirmation::OverwriteExport(path) => {
                        self.send(Command::Export(path));
                    }
                    Confirmation::Import(f, _) => {
                        self.send(Command::Import(f));
                    }
                    Confirmation::Restore => {
                        self.send(Command::Restore);
                    }
                    Confirmation::Calibrate => {
                        self.send(Command::Calibrate);
                    }
                    Confirmation::Upload => {
                        if let Some(f) = self.firmware.clone() {
                            self.polling = false;
                            self.send(Command::Upload(f));
                        }
                    }
                }
            }
        } else if close {
            self.confirm = None;
        }
    }
    fn smoke_frame(&mut self, ctx: &egui::Context) {
        if self.closing {
            return;
        }
        let Some(smoke) = self.smoke.as_mut() else {
            return;
        };
        let screenshots: Vec<_> = ctx.input(|input| {
            input
                .events
                .iter()
                .filter_map(|event| {
                    if let egui::Event::Screenshot { image, .. } = event {
                        Some(image.clone())
                    } else {
                        None
                    }
                })
                .collect()
        });
        for image in screenshots {
            let Some(index) = smoke.pending.take() else {
                continue;
            };
            let filename = format!(
                "{}-{}.png",
                if self.settings.english { "en" } else { "zh" },
                ["debug", "parameters", "firmware"][index]
            );
            let result = (|| -> Result<(), String> {
                let file = std::fs::OpenOptions::new()
                    .write(true)
                    .create_new(true)
                    .open(smoke.directory.join(&filename))
                    .map_err(|e| e.to_string())?;
                let bytes: Vec<u8> = image
                    .pixels
                    .iter()
                    .flat_map(|pixel| pixel.to_array())
                    .collect();
                image::codecs::png::PngEncoder::new(file)
                    .write_image(
                        &bytes,
                        image.size[0] as u32,
                        image.size[1] as u32,
                        image::ExtendedColorType::Rgba8,
                    )
                    .map_err(|e| e.to_string())
            })();
            match result {
                Ok(()) => {
                    smoke.files.push(filename);
                    self.tab = (index + 1).min(2);
                    smoke.next_capture = Instant::now() + Duration::from_millis(450);
                }
                Err(error) => smoke.failure = Some(error),
            }
        }
        if smoke.pending.is_some() && smoke.next_capture.elapsed() >= Duration::from_secs(15) {
            smoke.failure =
                Some("The desktop renderer did not return a screenshot within 15 seconds".into());
        }
        if smoke.failure.is_some() || smoke.files.len() == 3 {
            let report = serde_json::json!({
                "language": if self.settings.english { "en" } else { "zh" },
                "screenshots": smoke.files, "error": smoke.failure,
                "serial_opened": self.connected, "serial_not_requested": true, "network_disabled": true,
                "passed": smoke.failure.is_none() && smoke.files.len() == 3 && !self.connected,
            });
            let result = (|| -> Result<(), String> {
                use std::io::Write;
                let mut file = std::fs::OpenOptions::new()
                    .write(true)
                    .create_new(true)
                    .open(smoke.directory.join("smoke.json"))
                    .map_err(|e| e.to_string())?;
                let bytes = serde_json::to_vec_pretty(&report).map_err(|e| e.to_string())?;
                file.write_all(&bytes).map_err(|e| e.to_string())
            })();
            if let Err(error) = result {
                eprintln!("Cannot save GUI smoke report: {error}");
            }
            self.request_close();
        } else if smoke.pending.is_none() && Instant::now() >= smoke.next_capture {
            smoke.pending = Some(self.tab);
            ctx.send_viewport_cmd(egui::ViewportCommand::Screenshot(egui::UserData::default()));
        }
    }
}
impl eframe::App for App {
    fn update(&mut self, ctx: &egui::Context, frame: &mut eframe::Frame) {
        self.finish_file_dialog();
        if ctx.input(|i| i.viewport().close_requested()) && self.pending_file.is_some() {
            ctx.send_viewport_cmd(egui::ViewportCommand::CancelClose);
            return;
        }
        if ctx.input(|i| i.viewport().close_requested())
            && !self.worker.finished.load(Ordering::Acquire)
        {
            ctx.send_viewport_cmd(egui::ViewportCommand::CancelClose);
            self.request_close();
        }
        if self.closing && self.worker.finished.load(Ordering::Acquire) {
            ctx.send_viewport_cmd(egui::ViewportCommand::Close);
            return;
        }
        let previous_tab = self.tab;
        let editing_at_frame_start = ctx.wants_keyboard_input();
        self.drain();
        self.refresh_ports(false, editing_at_frame_start);
        let e = self.settings.english;
        if self.tab == 2
            && !ctx.wants_keyboard_input()
            && !self.busy
            && self.confirm.is_none()
            && self.pending_file.is_none()
            && !self.closing
            && self.smoke.is_none()
        {
            ctx.input(|i| {
                for (k, m) in [
                    (egui::Key::B, FirmwareMode::Bus),
                    (egui::Key::R, FirmwareMode::Pwm),
                    (egui::Key::M, FirmwareMode::Modbus),
                ] {
                    if i.key_pressed(k) {
                        self.hex_mode = m;
                    }
                }
            });
            let prefix = ctx.input(|i| {
                if i.key_pressed(egui::Key::T) {
                    Some("t")
                } else if i.key_pressed(egui::Key::U) {
                    Some("u")
                } else if i.key_pressed(egui::Key::Y) {
                    Some("y")
                } else {
                    None
                }
            });
            if let Some(p) = prefix.filter(|_| !self.offline) {
                self.send(Command::OnlineFirmware(p.into()));
            }
        }
        egui::TopBottomPanel::bottom("status").show(ctx, |ui| {
            if !self.connected {
                ui.horizontal_wrapped(|ui| {
                    if ui.add_enabled(!self.busy, egui::Button::new(t(e, "刷新串口", "Refresh ports"))).clicked() {
                        self.refresh_ports(true, false);
                    }
                    let valid = crate::serial_ports::is_device(&self.settings.port);
                    ui.label(if valid {
                        t(e, "串口已就绪，点击打开后搜索舵机。", "Port ready. Click Open, then Search for servos.")
                    } else if self.port_inventory.usb.is_empty() {
                        t(e, "未检测到 USB 串口：请接好数据线；列表每秒自动刷新。", "No USB serial adapter detected. Connect the data cable; the list refreshes every second.")
                    } else {
                        t(e, "请选择当前存在的串口；USB 转接板重插后编号可能改变。", "Select an available port; its number may change after reconnecting USB.")
                    });
                });
            }
            ui.horizontal_wrapped(|ui| {
                ui.add_enabled_ui(self.pending_file.is_none(), |ui| {
                    ui.menu_button(t(e, "设置", "Settings"), |ui| {
                        self.extra_settings(ui, frame)
                    });
                });
                if self.busy {
                    ui.spinner();
                }
                if self.closing {
                    ui.label(t(
                        e,
                        "正在关闭串口并等待任务退出…",
                        "Closing serial port and waiting for the worker…",
                    ));
                } else {
                    ui.label(crate::ui_text::message(&self.status, e));
                }
                if self.offline {
                    ui.label(t(e, "离线", "Offline"));
                }
                ui.separator();
                ui.label(format!(
                    "TX {} B / RX {} B · {} μs",
                    self.tx, self.rx, self.latency
                ));
            });
            if let Some(error) = &self.error {
                let summary = crate::ui_text::error(error, e);
                ui.colored_label(Color32::from_rgb(160, 25, 25), &summary);
                if summary != *error {
                    ui.collapsing(t(e, "错误详情", "Error details"), |ui| {
                        ui.label(error);
                    });
                }
            }
        });
        egui::CentralPanel::default().show(ctx, |ui| {
            ui.add_enabled_ui(
                self.confirm.is_none() && self.pending_file.is_none() && !self.closing,
                |ui| {
                    self.native_ui(ui, frame);
                },
            );
        });
        if previous_tab != self.tab {
            if self.quiet(Command::Page(self.tab)) {
                self.testing = false;
                self.sequence = false;
                self.pending_motion = None;
                if previous_tab == 0 {
                    self.record = false;
                    self.recorder = None;
                }
                self.polling = self.tab == 0 && self.selected.is_some();
            } else {
                self.tab = previous_tab;
            }
        }
        if !self.busy
            && self.confirm.is_none()
            && self.pending_file.is_none()
            && !self.closing
            && self.smoke.is_none()
            && !ctx.wants_keyboard_input()
            && !editing_at_frame_start
        {
            if ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::N)) {
                self.send(Command::ConfigSource(Source::Local));
            }
            if ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::M)) {
                match std::env::current_dir() {
                    Ok(p) => {
                        self.send(Command::ImportCatalog(p));
                    }
                    Err(error) => self.error = Some(error.to_string()),
                }
            }
            if self.tab == 0 && ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::S)) {
                self.curves[1] = true;
                self.curves[7] = true;
            }
            if self.tab == 1 && !ctx.wants_keyboard_input() {
                let direction = ctx.input(|i| {
                    if i.key_released(egui::Key::ArrowDown) {
                        1
                    } else if i.key_released(egui::Key::ArrowUp) {
                        -1
                    } else {
                        0
                    }
                });
                if direction != 0 {
                    if let Some(d) = &self.selected {
                        let visible: Vec<_> = d
                            .profile
                            .registers
                            .iter()
                            .filter(|r| {
                                self.filter.is_empty()
                                    || r.name.to_lowercase().contains(&self.filter.to_lowercase())
                                    || r.address.to_string().contains(&self.filter)
                            })
                            .collect();
                        let len = visible.len();
                        if len > 0 {
                            let old = self
                                .register
                                .and_then(|address| {
                                    visible.iter().position(|r| r.address == address)
                                })
                                .unwrap_or(0);
                            let index = (old as i32 + direction).clamp(0, len as i32 - 1) as usize;
                            let r = visible[index];
                            self.register = Some(r.address);
                            self.edit_value = self.values.get(&r.address).copied().unwrap_or(0);
                        }
                    }
                }
            }
            let enter = ctx.input(|i| i.key_pressed(egui::Key::Enter) && !i.modifiers.shift);
            if self.tab == 0 && enter && !ctx.wants_keyboard_input() && self.selected.is_some() {
                self.send(Command::Move(
                    self.motion.clone(),
                    self.mode,
                    self.ids.clone(),
                ));
            }
            if self.tab == 1 {
                let backup = ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::B));
                let defaults = ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::D));
                if defaults {
                    self.allow_defaults = !self.allow_defaults;
                }
                if backup {
                    self.send(Command::Backup);
                } else if enter {
                    if let Some(address) = self.register.filter(|address| {
                        self.selected
                            .as_ref()
                            .and_then(|device| device.profile.register(*address))
                            .is_some_and(|register| {
                                register.writable()
                                    || (self.allow_defaults && register.default_only())
                            })
                    }) {
                        self.send(Command::Write(
                            address,
                            self.edit_value,
                            self.allow_defaults,
                        ));
                    }
                }
            }
        }
        if self.sequence
            && !self.busy
            && self.confirm.is_none()
            && self.pending_file.is_none()
            && !self.closing
        {
            let current = (
                self.motion.position,
                self.motion.acceleration,
                self.motion.speed,
                self.motion.torque,
                self.mode,
                self.ids.clone(),
            );
            if self.sequence_update.as_ref() != Some(&current)
                && self.quiet(Command::SequenceUpdate(
                    self.motion.clone(),
                    self.mode,
                    self.ids.clone(),
                ))
            {
                self.sequence_update = Some(current);
            }
        } else if !self.sequence {
            self.sequence_update = None;
        }
        if !self.busy && self.confirm.is_none() && self.pending_file.is_none() && !self.closing {
            if let Some(motion) = self.pending_motion.clone() {
                if self.send(Command::Move(motion, self.mode, self.ids.clone())) {
                    self.pending_motion = None;
                }
            }
        }
        self.confirmation(ctx);
        if let Some(detail) = &self.status_details {
            let mut open = true;
            egui::Window::new(t(e, "设备状态详情", "Device status details"))
                .open(&mut open)
                .collapsible(false)
                .default_width(360.)
                .show(ctx, |ui| {
                    ui.label(detail);
                });
            if !open || ctx.input(|i| i.key_pressed(egui::Key::Escape)) {
                self.status_details = None;
            }
        }
        self.smoke_frame(ctx);
        ctx.request_repaint_after(Duration::from_millis(33));
    }
}
impl Drop for App {
    fn drop(&mut self) {
        self.request_close();
        self.worker.set_wakeup(None);
        if self.smoke.is_none() {
            let saved = settings_path().and_then(|path| {
                let bytes = serde_json::to_vec_pretty(&self.settings).map_err(|e| e.to_string())?;
                crate::platform::atomic_write(&path, &bytes)
            });
            if let Err(error) = saved {
                eprintln!("Cannot save FD Ubuntu settings: {error}");
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn persisted_settings_cannot_escape_supported_serial_limits() {
        let settings = Settings::decode(br#"{"baud":0,"parity":255,"timeout":0,"poll_ms":999999,"first":255,"last":0,"protocol":"Modbus"}"#).unwrap();
        assert_eq!(
            (
                settings.baud,
                settings.parity,
                settings.timeout,
                settings.poll_ms
            ),
            (1200, 2, 1, 60000)
        );
        assert_eq!((settings.first, settings.last), (247, 247));
        assert!(Settings::decode(b"not json").is_err());
        assert!(Settings::decode(&vec![b' '; 65537]).is_err());
    }
    #[test]
    fn confirmed_csv_clear_rejects_symlinks_without_changing_the_target() {
        let unique = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .unwrap()
            .as_nanos();
        let folder =
            std::env::temp_dir().join(format!("fd-ui-clear-{}-{unique}", std::process::id()));
        std::fs::create_dir(&folder).unwrap();
        let file = folder.join("data.csv");
        std::fs::write(&file, b"retained").unwrap();
        let link = folder.join("link.csv");
        std::os::unix::fs::symlink(&file, &link).unwrap();
        assert!(clear_recording(&link).is_err());
        assert_eq!(std::fs::read(&file).unwrap(), b"retained");
        clear_recording(&file).unwrap();
        assert!(std::fs::read(&file).unwrap().is_empty());
        std::fs::remove_file(link).unwrap();
        std::fs::remove_file(file).unwrap();
        std::fs::remove_dir(folder).unwrap();
    }
    #[test]
    fn offline_guard_covers_every_vendor_request_command() {
        assert!(online_command(&Command::UpdateCatalog(false)));
        assert!(online_command(&Command::OnlineFirmware("t".into())));
        assert!(online_command(&Command::OnlineParameters));
        assert!(!online_command(&Command::ReadParameters));
        assert!(!online_command(&Command::Page(1)));
    }
}
