use crate::{
    config_store::Source,
    device::{Device, Feedback, Motion},
    firmware::FirmwareMode,
    formats::{FirmwareImage, ParameterFile},
    protocol::{self, Protocol, WriteMode},
    worker::{self, Command, Event, Sequence},
};
use eframe::egui::{self, Color32};
use egui_plot::{Line, Plot, PlotPoints};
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
fn settings_path() -> PathBuf {
    std::env::var_os("LOCALAPPDATA")
        .map(PathBuf::from)
        .unwrap_or_else(std::env::temp_dir)
        .join("FD_rust")
        .join("settings.json")
}
fn t(english: bool, zh: &str, en: &str) -> String {
    if english {
        en.into()
    } else {
        zh.into()
    }
}
fn firmware_mode(p: Protocol) -> FirmwareMode {
    match p {
        Protocol::ScServo => FirmwareMode::Bus,
        Protocol::Pwm => FirmwareMode::Pwm,
        Protocol::Modbus => FirmwareMode::Modbus,
    }
}
#[derive(Clone)]
struct Sample {
    time: f64,
    values: [f64; 8],
    goal_speed: f64,
}
enum Confirmation {
    Import(ParameterFile, String),
    Restore,
    Calibrate,
    Upload,
    ClearRecording,
}
pub struct App {
    settings: Settings,
    worker: worker::Worker,
    ports: Vec<String>,
    connected: bool,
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
    torque_on: bool,
    polling: bool,
    feedback: Option<Feedback>,
    samples: Vec<Sample>,
    record: bool,
    record_seconds: u64,
    started: Instant,
    record_started: Instant,
    recorder: Option<crate::recording::Recording>,
    record_path: String,
    record_count: u64,
    allow_defaults: bool,
    curves: [bool; 8],
    x_window: f64,
    x_offset: f64,
    y_min: f64,
    y_max: f64,
    auto_y: bool,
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
    response_level: bool,
    latency: u128,
    tx: u64,
    rx: u64,
    timeouts: u64,
    testing:bool,comm_stats:Vec<crate::communication::Stats>,
}
impl App {
    pub fn new(cc: &eframe::CreationContext<'_>) -> Self {
        let settings: Settings = std::fs::read(settings_path())
            .ok()
            .and_then(|b| serde_json::from_slice(&b).ok())
            .unwrap_or_default();
        cc.egui_ctx.set_visuals(egui::Visuals::light());
        let mut fonts = egui::FontDefinitions::default();
        for p in ["C:/Windows/Fonts/msyh.ttc", "C:/Windows/Fonts/simhei.ttf"] {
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
            worker: worker::spawn(),
            ports: protocol::ports(),
            connected: false,
            busy: false,
            status: "未连接 / Disconnected".into(),
            error: None,
            devices: vec![],
            device_protocols: BTreeMap::new(),
            selected: None,
            ids: vec![],
            tab: 0,
            mode: WriteMode::Normal,
            motion: Motion {
                position: 0,
                acceleration: 0,
                speed: 0,
                torque: 1000,
            },
            torque_on: false,
            polling: false,
            feedback: None,
            samples: vec![],
            record: false,
            record_seconds: 60,
            started: Instant::now(),
            record_started: Instant::now(),
            recorder: None,
            record_path: "FD_data.csv".into(),
            record_count: 0,
            allow_defaults: false,
            curves: [true, true, false, false, false, false, false, false],
            x_window: 10.,
            x_offset: 0.,
            y_min: 0.,
            y_max: 4095.,
            auto_y: true,
            scan_first: 0,
            scan_last: 4095,
            scan_delay: 1000,
            step: 100,

            step_delay: 500,
            sequence: false,
            values: BTreeMap::new(),
            register: None,
            edit_value: 0,
            filter: String::new(),
            firmware: None,
            firmware_name: String::new(),
            progress: (0, 0),
            confirm: None,
            response_level: true,
            latency: 0,
            tx: 0,
            rx: 0,
            timeouts: 0,
            testing:false,comm_stats:vec![],
        }
    }
    fn send(&mut self, command: Command) {
        if self.busy {
            self.error = Some(t(
                self.settings.english,
                "当前操作尚未完成",
                "Wait for the current operation",
            ));
            return;
        }
        self.worker.cancel.store(false, Ordering::Relaxed);
        match self.worker.commands.try_send(command) {
            Ok(()) => {
                self.busy = true;
                self.error = None;
            }
            Err(e) => self.error = Some(e.to_string()),
        }
    }
    fn quiet(&mut self, command: Command) {
        if let Err(e) = self.worker.commands.try_send(command) {
            self.error = Some(e.to_string());
        }
    }
    fn drain(&mut self) {
        while let Ok(event) = self.worker.events.try_recv() {
            match event {
                Event::Notice(s) => self.status = s,
                Event::CommunicationStats(stats,tx,rx)=>{self.comm_stats=stats;self.tx=tx;self.rx=rx;},
                Event::Opened => self.connected = true,
                Event::Closed => {
                    self.record=false;self.recorder=None;self.register=None;self.edit_value=0;
                    self.connected = false;
                    self.selected = None;
                    self.devices.clear();
                    self.device_protocols.clear();
                    self.ids.clear();
                    self.device_protocols.clear();
                    self.ids.clear();
                    self.polling = false;
                    self.sequence = false;
                }
                Event::Found(p, d) => {
                    self.device_protocols.insert(d.id, p);
                    if let Some(old) = self.devices.iter_mut().find(|x| x.id == d.id) {
                        *old = d;
                    } else {
                        self.devices.push(d);
                    }
                }
                Event::IdChanged(old,new)=>{self.devices.retain(|d|d.id!=old);self.device_protocols.remove(&old);self.ids.retain(|id|*id!=old);self.status=format!("ID {old} → {new}");},
                Event::Device(p, d) => {
                    self.record=false;self.recorder=None;self.register=None;self.edit_value=0;
                    self.device_protocols.insert(d.id, p);
                    self.settings.protocol = p;
                    self.polling = self.tab == 0;
                    let max = 4095 / i32::from(d.debug.position_scale.max(1));
                    self.scan_first = 0;
                    self.scan_last = max;
                    self.motion.position = max / 2;
                    if let Some(old) = self.devices.iter_mut().find(|old| old.id == d.id) {
                        *old = d.clone();
                    }else{self.devices.push(d.clone());}
                    self.selected = Some(d);
                    self.values.clear();
                    self.feedback = None;
                }
                Event::DeviceCleared => {
                    self.testing=false;
                    self.register=None;self.edit_value=0;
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
                    self.latency = us;
                    self.tx = tx;
                    self.rx = rx;
                    if self.record || self.tab == 0 {
                        self.samples.push(Sample {
                            time: self.started.elapsed().as_secs_f64(),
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
                Event::Parameters(data) => self.values = data.into_iter().collect(),
                Event::Firmware(image, name) => {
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
                    self.busy = false;
                    match result {
                        Ok(s) => {
                            if !s.is_empty() {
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
                        self.polling = false;
                        self.record = false;
                        self.recorder = None;
                        self.timeouts += 1;
                    }
                    self.error = Some(e);
                }
            }
        }
        if self.record && self.record_seconds != 0 && self.record_count >= 20 * self.record_seconds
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
    fn connection(&mut self, ui: &mut egui::Ui) {
        let e = self.settings.english;
        ui.horizontal_wrapped(|ui| {
            ui.add_enabled_ui(!self.connected && !self.busy, |ui| {
                ui.label(t(e, "串口", "Port"));
                egui::ComboBox::from_id_salt("ports")
                    .selected_text(&self.settings.port)
                    .width(95.)
                    .show_ui(ui, |ui| {
                        for port in &self.ports {
                            ui.selectable_value(&mut self.settings.port, port.clone(), port);
                        }
                    });
                ui.add(egui::TextEdit::singleline(&mut self.settings.port).desired_width(85.));
                if ui.button(t(e, "刷新", "Refresh")).clicked() {
                    self.ports = protocol::ports();
                }
                ui.label(t(e, "波特率", "Baud"));
                egui::ComboBox::from_id_salt("baud")
                    .selected_text(self.settings.baud.to_string())
                    .width(90.)
                    .show_ui(ui, |ui| {
                        for baud in [
                            4800, 9600, 14400, 19200, 38400, 56000, 57600, 76800, 115200, 128000,
                            250000, 256000, 500000, 1000000,
                        ] {
                            ui.selectable_value(&mut self.settings.baud, baud, baud.to_string());
                        }
                    });
                ui.add(egui::DragValue::new(&mut self.settings.baud).range(1200..=4_000_000));
                egui::ComboBox::from_id_salt("parity")
                    .selected_text(["None", "Odd", "Even"][self.settings.parity.min(2) as usize])
                    .show_ui(ui, |ui| {
                        for (i, n) in [
                            t(e, "无校验", "None"),
                            t(e, "奇校验", "Odd"),
                            t(e, "偶校验", "Even"),
                        ]
                        .iter()
                        .enumerate()
                        {
                            ui.selectable_value(&mut self.settings.parity, i as u8, n);
                        }
                    });
                ui.label(t(e, "超时 ms", "Timeout ms"));
                ui.add(egui::DragValue::new(&mut self.settings.timeout).range(1..=10000));
                egui::ComboBox::from_id_salt("protocol")
                    .selected_text(format!("{:?}", self.settings.protocol))
                    .show_ui(ui, |ui| {
                        for p in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
                            if ui
                                .selectable_value(&mut self.settings.protocol, p, format!("{p:?}"))
                                .changed()
                            {
                                self.hex_mode = firmware_mode(p);
                                self.settings.last = if p == Protocol::Modbus { 247 } else { 253 };
                            }
                        }
                    });
            });
            if ui
                .add_enabled(
                    !self.busy,
                    egui::Button::new(t(
                        e,
                        if self.connected { "关闭" } else { "打开" },
                        if self.connected { "Close" } else { "Open" },
                    )),
                )
                .clicked()
            {
                if self.connected {
                    self.send(Command::Close);
                } else {
                    self.send(Command::Open(worker::Connection {
                        port: self.settings.port.clone(),
                        baud: self.settings.baud,
                        parity: self.settings.parity,
                        timeout: self.settings.timeout,
                        protocol: self.settings.protocol,
                        english: e,
                    }));
                }
            }
            let old = e;
            ui.add_enabled_ui(!self.busy, |ui| {
                egui::ComboBox::from_id_salt("language")
                    .selected_text(if e { "English" } else { "简体中文" })
                    .show_ui(ui, |ui| {
                        ui.selectable_value(&mut self.settings.english, false, "简体中文");
                        ui.selectable_value(&mut self.settings.english, true, "English");
                    });
            });
            if old != self.settings.english {
                self.selected = None;
                self.send(Command::Language(self.settings.english));
            }
        });
    }
    fn devices_panel(&mut self, ui: &mut egui::Ui) {
        let e = self.settings.english;
        ui.heading(t(e, "舵机列表", "Devices"));
        ui.horizontal(|ui| {
            ui.label("ID");
            ui.add(egui::DragValue::new(&mut self.settings.first).range(0..=253));
            ui.label("–");
            ui.add(egui::DragValue::new(&mut self.settings.last).range(0..=253));
        });
        if ui
            .add_enabled(
                self.connected && !self.busy,
                egui::Button::new(t(e, "舵机搜索", "Search devices")),
            )
            .clicked()
        {
            self.devices.clear();
            self.selected = None;
            self.polling = false;
            self.quiet(Command::Poll(false, self.settings.poll_ms));
            self.send(Command::Scan(self.settings.first, self.settings.last));
        }
        if ui
            .add_enabled(
                self.busy || self.sequence,
                egui::Button::new(t(e, "停止", "Stop")),
            )
            .clicked()
        {
            self.worker.cancel.store(true, Ordering::Relaxed);
            if self.sequence && !self.busy {
                self.send(Command::Stop);
            }
        }
        ui.separator();
        let devices = self.devices.clone();
        for d in devices {
            ui.horizontal(|ui| {
                let mut checked = self.ids.contains(&d.id);
                if ui.checkbox(&mut checked, "").changed() {
                    if checked {
                        self.ids.push(d.id);
                    } else {
                        self.ids.retain(|id| *id != d.id);
                    }
                }
                let selected = self.selected.as_ref().is_some_and(|s| s.id == d.id);
                if ui
                    .add_enabled(
                        !self.busy,
                        egui::Button::new(format!("{}  {}", d.id, d.name)).selected(selected),
                    )
                    .clicked()
                {
                    self.send(Command::Select(d.id));
                }
            });
        }
        if self.devices.is_empty() {
            ui.label(t(
                e,
                "打开串口后搜索设备。",
                "Open a serial port and search.",
            ));
        }
        ui.separator();
        if let Some(d) = &self.selected {
            ui.label(format!("ID {} · {}", d.id, d.name));
            ui.label(format!(
                "{} {}.{}",
                t(e, "固件", "Firmware"),
                d.identity[0],
                d.identity[1]
            ));
            ui.label(format!(
                "{} {}.{}",
                t(e, "型号", "Model"),
                d.identity[3],
                d.identity[4]
            ));
            ui.label(format!("{} {}", t(e, "字节序", "Byte order"), d.endian));
        }
        ui.add_space(10.);
        ui.label(t(
            e,
            "勾选设备用于同步写。",
            "Checked devices receive sync writes.",
        ));
        if ui
            .add_enabled(
                !self.busy,
                egui::Button::new(t(e, "更新型号配置", "Update catalog")),
            )
            .clicked()
        {
            self.send(Command::UpdateCatalog);
        }
        if ui
            .add_enabled(
                !self.busy,
                egui::Button::new(t(e, "导入离线配置", "Import offline catalogs")),
            )
            .clicked()
        {
            if let Some(folder) = rfd::FileDialog::new().pick_folder() {
                self.send(Command::ImportCatalog(folder));
            }
        }
        ui.horizontal_wrapped(|ui| {
            if ui
                .add_enabled(
                    !self.busy,
                    egui::Button::new(t(e, "使用当前目录配置", "Local catalogs")),
                )
                .clicked()
            {
                self.send(Command::ConfigSource(Source::Local));
            }
            if ui
                .add_enabled(
                    !self.busy,
                    egui::Button::new(t(e, "使用缓存配置", "Cached catalogs")),
                )
                .clicked()
            {
                self.send(Command::ConfigSource(Source::Cached));
            }
        });
    }
    fn debug(&mut self, ui: &mut egui::Ui) {
        let e = self.settings.english;
        let ready = self.connected && self.selected.is_some() && !self.busy;
        ui.horizontal_wrapped(|ui| {
            ui.add_enabled_ui(self.settings.protocol == Protocol::ScServo, |ui| {
                ui.radio_value(
                    &mut self.mode,
                    WriteMode::Normal,
                    t(e, "普通写", "Normal write"),
                );
                ui.radio_value(
                    &mut self.mode,
                    WriteMode::Sync,
                    t(e, "同步写", "Sync write"),
                );
                ui.radio_value(
                    &mut self.mode,
                    WriteMode::Deferred,
                    t(e, "异步写", "Deferred write"),
                );
            });
            if self.settings.protocol != Protocol::ScServo {
                self.mode = WriteMode::Normal;
            }
            if ui
                .add_enabled(
                    ready && self.mode == WriteMode::Deferred,
                    egui::Button::new(t(e, "异步执行", "Execute deferred")),
                )
                .clicked()
            {
                self.send(Command::Action);
            }
            if ui
                .add_enabled(
                    ready,
                    egui::Checkbox::new(&mut self.torque_on, t(e, "扭矩输出", "Torque enable")),
                )
                .changed()
            {
                self.send(Command::Torque(self.torque_on, self.mode, self.ids.clone()));
            }
        });
        ui.horizontal_wrapped(|ui| {
            ui.label(t(e, "目标位置", "Target position"));
            ui.add(egui::DragValue::new(&mut self.motion.position).range(-30719..=30719));
            ui.label(t(e, "加速度", "Acceleration"));
            ui.add(egui::DragValue::new(&mut self.motion.acceleration).range(0..=if self.settings.protocol==Protocol::Modbus{65535}else{255}));
            ui.label(t(e, "速度", "Speed"));
            ui.add(egui::DragValue::new(&mut self.motion.speed).range(-32767..=32767));
            ui.label(t(e, "扭矩", "Torque"));
            ui.add(egui::DragValue::new(&mut self.motion.torque).range(-1023..=1023));
            if ui
                .add_enabled(ready, egui::Button::new(t(e, "写入目标", "Write target")))
                .clicked()
            {
                self.send(Command::Move(
                    self.motion.clone(),
                    self.mode,
                    self.ids.clone(),
                ));
            }
        });
        if ui
            .add_enabled(
                ready,
                egui::Slider::new(
                    &mut self.motion.position,
                    self.scan_first.min(self.scan_last)..=self.scan_first.max(self.scan_last),
                )
                .text(t(e, "目标", "Target")),
            )
            .drag_stopped()
        {
            self.send(Command::Move(
                self.motion.clone(),
                self.mode,
                self.ids.clone(),
            ));
        }
        ui.horizontal_wrapped(|ui| {
            if ui
                .add_enabled(
                    ready,
                    egui::Checkbox::new(&mut self.polling, t(e, "实时反馈", "Live feedback")),
                )
                .changed()
            {
                self.quiet(Command::Poll(self.polling, self.settings.poll_ms));
            }
            ui.label(t(e, "采样间隔 ms", "Sample interval ms"));
            if ui
                .add(egui::DragValue::new(&mut self.settings.poll_ms).range(5..=60000))
                .changed()
                && self.polling
            {
                self.quiet(Command::Poll(true, self.settings.poll_ms));
            }
            if ui
                .add_enabled(
                    self.connected && !self.busy,
                    egui::Checkbox::new(
                        &mut self.response_level,
                        t(e, "写入应答", "Write acknowledgement"),
                    ),
                )
                .changed()
            {
                self.quiet(Command::ResponseLevel(self.response_level));
            }
        });
        ui.separator();
        let labels = if e {
            [
                "Position",
                "Target",
                "Torque",
                "Speed",
                "Current",
                "Temperature",
                "Voltage",
                "Goal speed",
            ]
        } else {
            [
                "位置",
                "目标",
                "扭矩",
                "速度",
                "电流",
                "温度",
                "电压",
                "目标速度",
            ]
        };
        ui.horizontal_wrapped(|ui| {
            for (i, label) in labels.iter().enumerate() {
                ui.checkbox(&mut self.curves[i], *label);
                ui.label(
                    self.feedback
                        .as_ref()
                        .map(|f| {
                            let value = if i == 7 { f.goal_speed } else { f.values[i] };
                            if value.is_finite() {
                                format!("{value:.2}")
                            } else {
                                "—".into()
                            }
                        })
                        .unwrap_or_else(|| "—".into()),
                );
            }
            ui.label(format!(
                "{} {}",
                t(e, "状态", "Status"),
                self.feedback
                    .as_ref()
                    .map(|f| format!("0x{:02X}", f.status))
                    .unwrap_or_else(|| "—".into())
            ));
        });
        let colors = [
            Color32::from_rgb(20, 90, 180),
            Color32::from_rgb(190, 45, 45),
            Color32::from_rgb(0, 130, 80),
            Color32::from_rgb(130, 60, 170),
            Color32::from_rgb(180, 110, 0),
            Color32::from_rgb(0, 130, 150),
            Color32::from_rgb(160, 70, 100),
            Color32::from_rgb(50, 60, 65),
        ];
        let right =
            (self.samples.last().map(|s| s.time).unwrap_or(0.) - self.x_offset).max(self.x_window);
        let left = right - self.x_window;
        let mut plot = Plot::new("feedback_plot")
            .height((ui.available_height() - 245.).max(180.))
            .allow_drag(true)
            .allow_zoom(true)
            .legend(egui_plot::Legend::default())
            .include_x(left)
            .include_x(right);
        if !self.auto_y {
            plot = plot.include_y(self.y_min).include_y(self.y_max);
        }
        plot.show(ui, |plot_ui| {
            if !self.auto_y&&self.y_min<self.y_max{plot_ui.set_plot_bounds(egui_plot::PlotBounds::from_min_max([left,self.y_min],[right,self.y_max]));}
            for i in 0..8 {
                if self.curves[i] {
                    let points: PlotPoints = self
                        .samples
                        .iter()
                        .filter(|s| s.time >= left && s.time <= right)
                        .filter_map(|s| {
                            let raw = if i == 7 { s.goal_speed } else { s.values[i] };
                            if !raw.is_finite() {
                                return None;
                            }
                            let value = if let Some(d) = &self.selected {
                                match i {
                                    0 | 1 => raw * f64::from(d.debug.position_scale),
                                    3 | 7 => (raw * f64::from(d.debug.speed_scale) / 10.).trunc(),
                                    5 => raw * 10.,
                                    6 => raw * 10.,
                                    _ => raw,
                                }
                            } else {
                                raw
                            };
                            Some([s.time, value])
                        })
                        .collect();
                    plot_ui.line(Line::new(points).name(labels[i]).color(colors[i]));
                }
            }
        });
        ui.horizontal_wrapped(|ui| {
            ui.label(t(e, "横轴秒", "Time span s"));
            ui.add(egui::DragValue::new(&mut self.x_window).range(0.1..=86400.));
            ui.label(t(e, "偏移秒", "Offset s"));
            ui.add(egui::DragValue::new(&mut self.x_offset).range(0.0..=86400.));
            ui.checkbox(&mut self.auto_y, t(e, "自动纵轴", "Auto Y"));
            ui.add_enabled_ui(!self.auto_y, |ui| {
                ui.add(egui::DragValue::new(&mut self.y_min));
                ui.add(egui::DragValue::new(&mut self.y_max));
            });
        });
        ui.separator();
        ui.horizontal_wrapped(|ui| {
            ui.label(t(e, "自动扫描", "Sweep"));
            ui.label(t(e, "起点", "Start"));
            ui.add(egui::DragValue::new(&mut self.scan_first));
            ui.label(t(e, "终点", "End"));
            ui.add(egui::DragValue::new(&mut self.scan_last));
            ui.label("ms");
            ui.add(egui::DragValue::new(&mut self.scan_delay).range(1..=60000));
            if ui
                .add_enabled(
                    ready && !self.sequence,
                    egui::Button::new(t(e, "扫描", "Sweep")),
                )
                .clicked()
            {
                self.sequence = true;
                self.send(Command::Sequence(Sequence {
                    motion: self.motion.clone(),
                    first: self.scan_first,
                    last: self.scan_last,
                    step: 0,
                    delay_ms: self.scan_delay,

                    alternate: true,
                    mode: self.mode,
                    ids: self.ids.clone(),
                }));
            }
            if ui
                .add_enabled(
                    self.sequence && !self.busy,
                    egui::Button::new(t(e, "停止运动序列", "Stop sequence")),
                )
                .clicked()
            {
                self.send(Command::Stop);
            }
        });
        ui.horizontal_wrapped(|ui| {
            ui.label(t(e, "步长", "Step"));
            ui.add(egui::DragValue::new(&mut self.step));

            ui.label("ms");
            ui.add(egui::DragValue::new(&mut self.step_delay).range(1..=60000));
            if ui
                .add_enabled(
                    ready && !self.sequence,
                    egui::Button::new(t(e, "步进", "Step")),
                )
                .clicked()
            {
                self.sequence = true;
                self.send(Command::Sequence(Sequence {
                    motion: self.motion.clone(),
                    first: self.scan_first,
                    last: self.scan_last,
                    step: self.step,
                    delay_ms: self.step_delay,

                    alternate: false,
                    mode: self.mode,
                    ids: self.ids.clone(),
                }));
            }
        });
        ui.horizontal_wrapped(|ui| {
            ui.label(t(e, "数据文件", "Data file"));
            ui.add_enabled(
                !self.record,
                egui::TextEdit::singleline(&mut self.record_path).desired_width(180.),
            );
            if ui
                .add_enabled(!self.record, egui::Button::new(t(e, "选择文件", "Browse")))
                .clicked()
            {
                if let Some(p) = rfd::FileDialog::new()
                    .add_filter("CSV", &["csv"])
                    .set_file_name("FD_data.csv")
                    .save_file()
                {
                    self.record_path = p.display().to_string();
                }
            }
            ui.label(t(e, "时长秒（0 不限）", "Duration s (0 unlimited)"));
            ui.add_enabled(
                !self.record,
                egui::DragValue::new(&mut self.record_seconds).range(0..=86400),
            );
            if ui
                .add_enabled(
                    ready || self.record,
                    egui::Button::new(t(
                        e,
                        if self.record {
                            "停止采集"
                        } else {
                            "导出／开始采集"
                        },
                        if self.record {
                            "Stop recording"
                        } else {
                            "Export / record"
                        },
                    )),
                )
                .clicked()
            {
                if self.record {
                    self.record = false;
                    self.recorder = None;
                } else {
                    match crate::recording::Recording::open(
                        std::path::Path::new(&self.record_path),
                        e,
                    ) {
                        Ok(r) => {
                            self.recorder = Some(r);
                            self.record = true;
                            self.record_count = 0;
                            self.record_started = Instant::now();
                            self.polling = true;
                            self.quiet(Command::Poll(true, self.settings.poll_ms));
                        }
                        Err(error) => self.error = Some(error),
                    }
                }
            }
            ui.label(format!(
                "{} {}",
                self.recorder
                    .as_ref()
                    .map(|r| r.rows)
                    .unwrap_or(self.record_count),
                t(e, "行", "rows")
            ));
            if ui
                .add_enabled(
                    !self.record,
                    egui::Button::new(t(e, "清空采集文件", "Empty data file")),
                )
                .clicked()
            {
                self.confirm = Some(Confirmation::ClearRecording);
            }
            if ui.button(t(e, "清除曲线", "Clear plot")).clicked() {
                self.samples.clear();
            }
        });
    }
    fn parameters(&mut self, ui: &mut egui::Ui) {
        let e = self.settings.english;
        let ready = self.selected.is_some() && self.connected && !self.busy;
        ui.horizontal_wrapped(|ui| {
            if ui
                .add_enabled(
                    ready,
                    egui::Button::new(t(e, "读取参数", "Read parameters")),
                )
                .clicked()
            {
                self.send(Command::ReadParameters);
            }
            if ui
                .add_enabled(
                    ready,
                    egui::Button::new(t(e, "保存参数", "Save parameters")),
                )
                .clicked()
            {
                let ext = if self.settings.protocol == Protocol::Modbus {
                    "mdat"
                } else if self.settings.protocol == Protocol::Pwm {
                    "dat"
                } else {
                    "xdat"
                };
                if let Some(p) = rfd::FileDialog::new()
                    .add_filter("Parameters", &[ext])
                    .set_file_name(format!("parameters.{ext}"))
                    .save_file()
                {
                    self.send(Command::Export(p));
                }
            }
            if ui
                .add_enabled(
                    ready,
                    egui::Button::new(t(e, "载入参数", "Load parameters")),
                )
                .clicked()
            {
                if let Some(p) = rfd::FileDialog::new()
                    .add_filter("Parameters", &["dat", "mdat", "xdat"])
                    .pick_file()
                {
                    let start = self
                        .selected
                        .as_ref()
                        .and_then(|d| d.profile.region_span("EPROM"))
                        .map(|v| v.0)
                        .unwrap_or(0);
                    let result = std::fs::read(&p).map_err(|e| e.to_string()).and_then(|b| {
                        ParameterFile::decode(
                            p.extension().and_then(|s| s.to_str()).unwrap_or(""),
                            &b,
                            start,
                        )
                    });
                    match result {
                        Ok(file) => {
                            self.confirm = Some(Confirmation::Import(file, p.display().to_string()))
                        }
                        Err(e) => self.error = Some(e),
                    }
                }
            }
            if ui
                .add_enabled(ready, egui::Button::new(t(e, "在线载入", "Load online")))
                .clicked()
            {
                self.send(Command::OnlineParameters);
            }
            if ui
                .add_enabled(ready, egui::Button::new(t(e, "恢复参数", "Restore")))
                .clicked()
            {
                self.confirm = Some(Confirmation::Restore);
            }
            if ui
                .add_enabled(
                    ready,
                    egui::Button::new(t(e, "中位校准", "Calibrate center")),
                )
                .clicked()
            {
                self.confirm = Some(Confirmation::Calibrate);
            }
        });
        ui.horizontal(|ui| {
            if ui
                .add_enabled(
                    ready,
                    egui::Button::new(t(e, "设备内备份", "Back up in device")),
                )
                .clicked()
            {
                self.send(Command::Backup);
            }
            ui.checkbox(
                &mut self.allow_defaults,
                t(e, "编辑默认参数", "Edit default parameters"),
            );
            ui.label(t(e, "筛选", "Filter"));
            ui.text_edit_singleline(&mut self.filter);
        });
        let registers = self
            .selected
            .as_ref()
            .map(|d| d.profile.registers.clone())
            .unwrap_or_default();
        egui::ScrollArea::vertical()
            .max_height((ui.available_height() - 90.).max(100.))
            .show(ui, |ui| {
                egui::Grid::new("register_table")
                    .num_columns(8)
                    .striped(true)
                    .min_col_width(55.)
                    .show(ui, |ui| {
                        for l in [
                            t(e, "地址", "Address"),
                            t(e, "名称", "Name"),
                            t(e, "值", "Value"),
                            t(e, "默认", "Default"),
                            t(e, "大小", "Width"),
                            t(e, "区域", "Region"),
                            t(e, "权限", "Access"),
                            t(e, "范围", "Range"),
                        ] {
                            ui.strong(l);
                        }
                        ui.end_row();
                        for r in registers.iter().filter(|r| {
                            self.filter.is_empty()
                                || r.name.to_lowercase().contains(&self.filter.to_lowercase())
                                || r.address.to_string().contains(&self.filter)
                        }) {
                            if ui
                                .selectable_label(
                                    self.register == Some(r.address),
                                    r.address.to_string(),
                                )
                                .clicked()
                            {
                                self.register = Some(r.address);
                                self.edit_value = self.values.get(&r.address).copied().unwrap_or(0);
                            }
                            ui.label(&r.name);
                            ui.label(
                                self.values
                                    .get(&r.address)
                                    .map(ToString::to_string)
                                    .unwrap_or_else(|| "—".into()),
                            );
                            ui.label(
                                r.default
                                    .map(|v| v.to_string())
                                    .unwrap_or_else(|| "—".into()),
                            );
                            ui.label(r.width.to_string());
                            ui.label(&r.region);
                            ui.label(&r.access);
                            ui.label(format!(
                                "{} … {}",
                                r.min.map(|v| v.to_string()).unwrap_or_else(|| "—".into()),
                                r.max.map(|v| v.to_string()).unwrap_or_else(|| "—".into())
                            ));
                            ui.end_row();
                        }
                    });
            });
        if registers.is_empty() {
            ui.label(t(
                e,
                "搜索并选择设备后显示寄存器表。",
                "Search and select a device to show its registers.",
            ));
        }
        if let Some(r) = self
            .register
            .and_then(|a| registers.iter().find(|r| r.address == a))
        {
            ui.separator();
            ui.horizontal(|ui| {
                ui.label(format!("{}: {}", r.address, r.name));
                ui.add(egui::DragValue::new(&mut self.edit_value));
                if ui
                    .add_enabled(
                        ready && (r.writable() || (self.allow_defaults && r.default_only())),
                        egui::Button::new(t(e, "写入并回读", "Write and read back")),
                    )
                    .clicked()
                {
                    self.send(Command::Write(
                        r.address,
                        self.edit_value,
                        self.allow_defaults,
                    ));
                }
            });
            if !(r.writable() || (self.allow_defaults && r.default_only())) {
                ui.label(t(
                    e,
                    "此项不允许普通写入。",
                    "This register does not allow normal writes.",
                ));
            }
        }
    }
    fn firmware(&mut self, ui: &mut egui::Ui) {
        let e = self.settings.english;
        ui.horizontal_wrapped(|ui| {
            ui.label(t(e, "HEX 模式", "HEX mode"));
            egui::ComboBox::from_id_salt("hex_mode")
                .selected_text(format!("{:?}", self.hex_mode))
                .show_ui(ui, |ui| {
                    for mode in [FirmwareMode::Bus, FirmwareMode::Pwm, FirmwareMode::Modbus] {
                        ui.selectable_value(&mut self.hex_mode, mode, format!("{mode:?}"));
                    }
                });
            if ui
                .add_enabled(
                    !self.busy,
                    egui::Button::new(t(e, "打开固件", "Open firmware")),
                )
                .clicked()
            {
                if let Some(p) = rfd::FileDialog::new()
                    .add_filter("Firmware", &["hex", "bin", "fbin", "mbin", "xbin"])
                    .pick_file()
                {
                    match std::fs::read(&p).map_err(|e| e.to_string()).and_then(|b| {
                        FirmwareImage::decode(
                            p.extension().and_then(|s| s.to_str()).unwrap_or(""),
                            &b,
                            self.hex_mode,
                        )
                    }) {
                        Ok(image) => {
                            self.firmware = Some(image);
                            self.firmware_name = p.display().to_string();
                            self.progress = (0, 0);
                        }
                        Err(e) => self.error = Some(e),
                    }
                }
            }
            if ui
                .add_enabled(
                    self.selected.is_some() && !self.busy,
                    egui::Button::new(t(e, "在线检测", "Check online")),
                )
                .clicked()
            {
                self.send(Command::OnlineFirmware(String::new()));
            }
            if ui
                .add_enabled(
                    self.connected && self.firmware.is_some() && !self.busy,
                    egui::Button::new(t(e, "升级固件", "Upgrade firmware")),
                )
                .clicked()
            {
                self.confirm = Some(Confirmation::Upload);
            }
            if ui
                .add_enabled(
                    self.busy,
                    egui::Button::new(t(e, "取消传输", "Cancel transfer")),
                )
                .clicked()
            {
                self.worker.cancel.store(true, Ordering::Relaxed);
            }
        });
        ui.separator();
        ui.label(&self.firmware_name);
        if let Some(f) = &self.firmware {
            ui.label(format!(
                "{:?} · {} bytes · base 0x{:04X}",
                f.mode,
                f.data.len(),
                f.base_address
            ));
        }
        let (a, b) = self.progress;
        ui.add(
            egui::ProgressBar::new(if b == 0 { 0. } else { a as f32 / b as f32 })
                .show_percentage()
                .text(format!("{a} / {b}")),
        );
        ui.add_space(16.);
        ui.horizontal_wrapped(|ui| {
            if ui
                .add_enabled(
                    self.selected.is_some() && !self.busy,
                    egui::Button::new(t(e, "通信测试", "Communication test")),
                )
                .clicked()
            {
                self.testing=!self.testing;self.send(Command::Communication(self.testing));
            }
            if ui.button(t(e, "清除统计", "Clear statistics")).clicked() {
                self.timeouts = 0;
                self.latency = 0;self.send(Command::ClearStatistics);
            }
            ui.label(format!(
                "{} {} μs · TX {} B · RX {} B · {} {}",
                t(e, "响应", "Response"),
                self.latency,
                self.tx,
                self.rx,
                t(e, "失败", "Failures"),
                self.timeouts
            ));
        });
        ui.label(t(e,if self.testing{"通信测试运行中"}else{"通信测试已停止"},if self.testing{"Communication test running"}else{"Communication test stopped"}));
        egui::Grid::new("comm_stats").striped(true).show(ui,|ui|{for label in ["ID", "OK", "Fail", "μs", "Mean μs", "kbit/s"]{ui.strong(label);}ui.end_row();for s in &self.comm_stats{ui.label(s.id.to_string());ui.label(s.successes.to_string());ui.label(s.failures.to_string());ui.label(s.last_us.to_string());ui.label(format!("{:.1}",s.average_us));ui.label(format!("{:.2}",s.kbps));ui.end_row();}});
        ui.add_space(12.);
        ui.label(t(e,"升级前核对设备型号和固件。传输成功后需要重新搜索设备，并核验版本和运动功能。","Verify the device model and firmware before upgrading. After transfer, search again and verify the version and motion."));
    }
    fn confirmation(&mut self, ctx: &egui::Context) {
        let Some(c) = &self.confirm else { return };
        let e = self.settings.english;
        let detail=match c{
            Confirmation::Import(f,name)=>format!("{}\n{} · {} {}",name,t(e,"将写入设备参数","Apply parameters to device"),f.segments.len(),t(e,"段","segments")),
            Confirmation::ClearRecording=>format!("{}\n{}",self.record_path,t(e,"这会清空文件，无法撤销。","This empties the file and cannot be undone.")),
            Confirmation::Restore=>t(e,"恢复设备参数可能改变 ID 和波特率。完成后需重新搜索。","Restoring parameters can change the ID and baud rate. Search again afterward."),
            Confirmation::Calibrate=>t(e,"将当前位置设为中位。请确认机械位置正确。","Set the current position as center. Check the mechanical position."),
            Confirmation::Upload=>format!("{}\n{}",self.firmware_name,t(e,"确认固件适用于当前设备。取消不能回滚已写入的数据。","Verify this firmware matches the device. Cancelling cannot undo data already written.")),
        };
        let mut apply = false;
        let mut close = false;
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
                    Confirmation::ClearRecording => match std::fs::write(&self.record_path, []) {
                        Ok(()) => {
                            self.record_count = 0;
                            self.status = t(e, "采集文件已清空", "Data file emptied");
                        }
                        Err(error) => self.error = Some(error.to_string()),
                    },
                    Confirmation::Import(f, _) => self.send(Command::Import(f)),
                    Confirmation::Restore => self.send(Command::Restore),
                    Confirmation::Calibrate => self.send(Command::Calibrate),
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
}
impl eframe::App for App {
    fn update(&mut self, ctx: &egui::Context, _frame: &mut eframe::Frame) {
        let previous_tab = self.tab;
        self.drain();
        let e = self.settings.english;
        if self.tab == 2 && !ctx.wants_keyboard_input() && !self.busy && self.confirm.is_none() {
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
            if let Some(p) = prefix {
                self.send(Command::OnlineFirmware(p.into()));
            }
        }
        egui::TopBottomPanel::top("connection").show(ctx, |ui| {
            ui.add_enabled_ui(self.confirm.is_none(), |ui| self.connection(ui));
        });
        egui::TopBottomPanel::bottom("status").show(ctx, |ui| {
            ui.horizontal_wrapped(|ui| {
                if self.busy {
                    ui.spinner();
                }
                ui.label(&self.status);
                ui.separator();
                ui.label(format!(
                    "TX {} B / RX {} B · {} μs",
                    self.tx, self.rx, self.latency
                ));
            });
            if let Some(error) = &self.error {
                ui.colored_label(Color32::from_rgb(160, 25, 25), error);
            }
        });
        egui::SidePanel::left("devices")
            .default_width(210.)
            .min_width(180.)
            .resizable(true)
            .show(ctx, |ui| {
                ui.add_enabled_ui(self.confirm.is_none(), |ui| self.devices_panel(ui));
            });
        egui::CentralPanel::default().show(ctx, |ui| {
            ui.add_enabled_ui(self.confirm.is_none(), |ui| {
                ui.horizontal(|ui| {
                    for (i, label) in [
                        t(e, "调试", "Debug"),
                        t(e, "参数", "Parameters"),
                        t(e, "固件升级", "Firmware"),
                    ]
                    .iter()
                    .enumerate()
                    {
                        ui.selectable_value(&mut self.tab, i, label);
                    }
                });
                ui.separator();
                egui::ScrollArea::vertical().show(ui, |ui| match self.tab {
                    0 => self.debug(ui),
                    1 => self.parameters(ui),
                    _ => self.firmware(ui),
                });
            });
        });
        if previous_tab != self.tab {
            self.testing=false;
            if previous_tab == 0 {
                self.record = false;
                self.recorder = None;
            }
            self.polling = self.tab == 0 && self.selected.is_some();
            self.quiet(Command::Page(self.tab));
        }
        if !self.busy && self.confirm.is_none() {
            if ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::N)) {
                self.send(Command::ConfigSource(Source::Local));
            }
            if ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::M)) {
                match std::env::current_dir() {
                    Ok(p) => self.send(Command::ImportCatalog(p)),
                    Err(error) => self.error = Some(error.to_string()),
                }
            }
            if self.tab == 0 && ctx.input(|i| i.modifiers.ctrl && i.key_pressed(egui::Key::S)) {
                self.curves[1] = true;
                self.curves[7] = true;
            }
            if self.tab==1&&!ctx.wants_keyboard_input(){let direction=ctx.input(|i|if i.key_released(egui::Key::ArrowDown){1}else if i.key_released(egui::Key::ArrowUp){-1}else{0});if direction!=0{if let Some(d)=&self.selected{let len=d.profile.registers.len();if len>0{let old=self.register.and_then(|address|d.profile.registers.iter().position(|r|r.address==address)).unwrap_or(0);let index=(old as i32+direction).clamp(0,len as i32-1)as usize;let r=&d.profile.registers[index];self.register=Some(r.address);self.edit_value=self.values.get(&r.address).copied().unwrap_or(0);}}}}
            let enter = ctx.input(|i| i.key_pressed(egui::Key::Enter) && !i.modifiers.shift);
            if self.tab == 0 && enter && self.selected.is_some() {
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
                    if let Some(address) = self.register {
                        self.send(Command::Write(
                            address,
                            self.edit_value,
                            self.allow_defaults,
                        ));
                    }
                }
            }
        }
        if self.sequence && !self.busy && self.confirm.is_none() {
            self.quiet(Command::SequenceUpdate(
                self.motion.clone(),
                self.mode,
                self.ids.clone(),
            ));
        }
        self.confirmation(ctx);
        ctx.request_repaint_after(Duration::from_millis(33));
    }
}
impl Drop for App {
    fn drop(&mut self) {
        self.worker.cancel.store(true, Ordering::Relaxed);
        let _ = self.worker.commands.try_send(Command::Shutdown);
        let path = settings_path();
        if let Some(parent) = path.parent() {
            let _ = std::fs::create_dir_all(parent);
        }
        if let Ok(bytes) = serde_json::to_vec_pretty(&self.settings) {
            let _ = std::fs::write(path, bytes);
        }
    }
}
