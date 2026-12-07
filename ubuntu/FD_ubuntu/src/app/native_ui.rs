//! Linux widgets use the original FD dialog coordinates; device work stays in Worker.
use super::*;
use egui::{Align2, FontId, Pos2, Rect, Stroke, Vec2};
use std::sync::OnceLock;

#[derive(Deserialize)]
struct Dialog {
    id: u32,
    language: u32,
    controls: Vec<Control>,
}
#[derive(Deserialize)]
struct Control {
    id: u32,
    text: String,
    rect: [f32; 4],
    class: serde_json::Value,
    style: String,
}
fn dialog(id: u32, english: bool) -> &'static Dialog {
    static LAYOUT: OnceLock<Vec<Dialog>> = OnceLock::new();
    LAYOUT
        .get_or_init(|| {
            serde_json::from_str(include_str!("../../assets/native-layout.json"))
                .expect("embedded FD layout")
        })
        .iter()
        .find(|d| d.id == id && d.language == if english { 1033 } else { 2052 })
        .expect("FD dialog")
}
#[derive(Clone, Copy)]
struct Pane {
    origin: Pos2,
    scale: Vec2,
}
impl Pane {
    fn rect(self, values: [f32; 4]) -> Rect {
        Rect::from_min_size(
            self.origin + egui::vec2(values[0], values[1]) * self.scale,
            egui::vec2(values[2], values[3]) * self.scale,
        )
    }
    fn control(self, d: &Dialog, id: u32) -> Rect {
        self.rect(
            d.controls
                .iter()
                .find(|c| c.id == id)
                .expect("FD control")
                .rect,
        )
    }
}
fn statics(ui: &mut egui::Ui, pane: Pane, d: &Dialog) {
    for c in &d.controls {
        if c.id != u32::MAX {
            continue;
        }
        let rect = pane.rect(c.rect);
        if c.class.get("ordinal").and_then(|x| x.as_u64()) == Some(128)
            && u32::from_str_radix(c.style.trim_start_matches("0x"), 16).unwrap_or(0) & 15 == 7
        {
            let border = Rect::from_min_max(rect.min + egui::vec2(0., 7.), rect.max);
            ui.painter().rect_stroke(
                border,
                0.,
                Stroke::new(1., Color32::from_gray(178)),
                egui::StrokeKind::Inside,
            );
            let text_pos = rect.min + egui::vec2(7., 0.);
            let font = FontId::proportional(13.);
            let galley = ui
                .painter()
                .layout_no_wrap(c.text.clone(), font, Color32::BLACK);
            ui.painter().rect_filled(
                Rect::from_min_size(
                    text_pos - egui::vec2(2., 0.),
                    galley.size() + egui::vec2(4., 0.),
                ),
                0.,
                ui.visuals().panel_fill,
            );
            ui.painter().galley(text_pos, galley, Color32::BLACK);
        } else if !c.text.is_empty() {
            ui.put(rect, egui::Label::new(&c.text).wrap());
        }
    }
}
fn button(ui: &mut egui::Ui, rect: Rect, enabled: bool, text: impl Into<egui::WidgetText>) -> bool {
    ui.scope_builder(egui::UiBuilder::new().max_rect(rect), |ui| {
        if !(enabled) {
            ui.disable();
        }
        ui.add_sized(rect.size(), egui::Button::new(text)).clicked()
    })
    .inner
}
fn number<N: egui::emath::Numeric>(ui: &mut egui::Ui, rect: Rect, value: &mut N) -> bool {
    let response = ui.put(rect, egui::DragValue::new(value));
    entered(ui, &response)
}
const COLORS: [Color32; 8] = [
    Color32::BLACK,
    Color32::BLUE,
    Color32::RED,
    Color32::GREEN,
    Color32::from_rgb(0, 255, 255),
    Color32::from_rgb(128, 128, 0),
    Color32::from_rgb(128, 0, 128),
    Color32::YELLOW,
];
fn plot_value(sample: &Sample, channel: usize, position: f64, speed: f64) -> f64 {
    let raw = if channel == 7 {
        sample.goal_speed
    } else {
        sample.values[channel]
    };
    match channel {
        0 | 1 => raw * position,
        3 | 7 => 2000. + 2. * (raw * speed / 10.).trunc(),
        5 | 6 => 2000. + 20. * raw,
        _ => 2000. + 2. * raw,
    }
}

impl App {
    pub(super) fn native_ui(&mut self, ui: &mut egui::Ui, frame: &eframe::Frame) {
        let e = self.settings.english;
        let bounds = ui.available_rect_before_wrap();
        let pane = Pane {
            origin: bounds.min,
            scale: egui::vec2(bounds.width() / 523., bounds.height() / 344.),
        };
        let main = dialog(130, e);
        statics(ui, pane, main);
        for (i, label) in [
            t(e, "调试", "Debug"),
            t(e, "编程", "Programming"),
            t(e, "升级", "Upgrade"),
        ]
        .into_iter()
        .enumerate()
        {
            let rect = pane.rect([114. + i as f32 * 56., 7., 54., 14.]);
            if button(
                ui,
                rect,
                !self.uploading,
                egui::RichText::new(label).color(if self.tab == i {
                    Color32::from_rgb(0, 65, 115)
                } else {
                    Color32::BLACK
                }),
            ) {
                self.tab = i;
            }
        }
        self.native_connection(ui, pane);
        self.native_devices(ui, pane);
        let page = Pane {
            origin: pane.rect([114., 23., 0., 0.]).min,
            scale: pane.scale,
        };
        match self.tab {
            0 => self.native_debug(ui, page),
            1 => self.native_parameters(ui, page, frame),
            _ => self.native_firmware(ui, page, frame),
        }
        ui.allocate_rect(bounds, egui::Sense::hover());
    }
    fn native_connection(&mut self, ui: &mut egui::Ui, p: Pane) {
        let e = self.settings.english;
        let d = dialog(130, e);
        let enabled = !self.connected && !self.busy;
        for id in [1174, 1173, 1177] {
            let mut rect = p.control(d, id);
            rect.set_height(24.);
            ui.scope_builder(egui::UiBuilder::new().max_rect(rect), |ui| {
                if !(enabled) {
                    ui.disable();
                }
                egui::ComboBox::from_id_salt(id)
                    .width(rect.width() - 8.)
                    .selected_text(match id {
                        1174 if self.settings.port.is_empty() => t(e, "请选择串口", "Select port"),
                        1174 => self.settings.port.clone(),
                        1173 => self.settings.baud.to_string(),
                        _ => ["NONE", "ODD", "EVEN"][self.settings.parity.min(2) as usize].into(),
                    })
                    .show_ui(ui, |ui| match id {
                        1174 => {
                            ui.add(
                                egui::TextEdit::singleline(&mut self.settings.port)
                                    .desired_width(240.)
                                    .hint_text("/dev/ttyUSB0"),
                            );
                            for port in &self.ports {
                                ui.selectable_value(&mut self.settings.port, port.clone(), port);
                            }
                            if ui.button(t(e, "刷新端口", "Refresh ports")).clicked() {
                                self.refresh_ports(true, false);
                            }
                        }
                        1173 => {
                            for baud in [
                                4800, 9600, 14400, 19200, 38400, 56000, 57600, 76800, 115200,
                                128000, 250000, 256000, 500000, 1000000,
                            ] {
                                ui.selectable_value(
                                    &mut self.settings.baud,
                                    baud,
                                    baud.to_string(),
                                );
                            }
                        }
                        _ => {
                            for (i, name) in ["NONE", "ODD", "EVEN"].into_iter().enumerate() {
                                ui.selectable_value(&mut self.settings.parity, i as u8, name);
                            }
                        }
                    });
            });
        }
        ui.scope_builder(egui::UiBuilder::new().max_rect(p.control(d, 1298)), |ui| {
            if !(enabled) {
                ui.disable();
            }
            ui.add(egui::DragValue::new(&mut self.settings.timeout).range(1..=10000));
        });
        if button(
            ui,
            p.control(d, 1175),
            !self.busy && (self.connected || crate::serial_ports::is_device(&self.settings.port)),
            t(
                e,
                if self.connected { "关闭" } else { "打开" },
                if self.connected { "Close" } else { "Open" },
            ),
        ) {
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
        let mut language = p.control(d, 1180);
        language.set_height(24.);
        ui.scope_builder(egui::UiBuilder::new().max_rect(language), |ui| {
            if self.busy {
                ui.disable();
            }
            egui::ComboBox::from_id_salt("language")
                .width(language.width() - 8.)
                .selected_text(if e { "English" } else { "简体中文" })
                .show_ui(ui, |ui| {
                    ui.selectable_value(&mut self.settings.english, false, "简体中文");
                    ui.selectable_value(&mut self.settings.english, true, "English");
                });
        });
        if old != self.settings.english && self.send(Command::Language(self.settings.english)) {
            self.selected = None;
            self.pending_motion = None;
        }
    }
    fn native_devices(&mut self, ui: &mut egui::Ui, p: Pane) {
        let e = self.settings.english;
        let d = dialog(130, e);
        if button(
            ui,
            p.control(d, 1176),
            self.connected && (!self.busy || self.searching),
            t(
                e,
                if self.searching { "停止" } else { "搜索" },
                if self.searching { "Stop" } else { "Search" },
            ),
        ) {
            if self.searching {
                self.stop();
            } else if self.settings.first > self.settings.last {
                self.error = Some(t(
                    e,
                    "搜索起始 ID 不能大于结束 ID。",
                    "The first search ID must not exceed the last ID.",
                ));
            } else if self.send(Command::Scan(self.settings.first, self.settings.last)) {
                self.clear_firmware();
                self.devices.clear();
                self.device_protocols.clear();
                self.ids.clear();
                self.selected = None;
                self.pending_motion = None;
                self.pending_scan_selection = None;
                self.polling = false;
                self.values.clear();
                self.feedback = None;
            }
        }
        ui.put(
            p.control(d, 1178),
            egui::Label::new(if self.searching {
                crate::ui_text::message(&self.status, e)
            } else {
                String::new()
            }),
        );
        let rect = p.control(d, 1172);
        ui.painter().rect_filled(rect, 0., Color32::WHITE);
        ui.painter().rect_stroke(
            rect,
            0.,
            Stroke::new(1., Color32::GRAY),
            egui::StrokeKind::Inside,
        );
        ui.scope_builder(egui::UiBuilder::new().max_rect(rect.shrink(3.)), |ui| {
            ui.horizontal(|ui| {
                ui.label("ID");
                ui.label(t(e, "型号", "Model"));
            });
            ui.separator();
            egui::ScrollArea::vertical()
                .id_salt("native_devices")
                .show(ui, |ui| {
                    for device in self.devices.clone() {
                        ui.horizontal(|ui| {
                            let mut checked = self.ids.contains(&device.id);
                            if ui.checkbox(&mut checked, "").changed() {
                                if checked {
                                    self.ids.push(device.id);
                                } else {
                                    self.ids.retain(|id| *id != device.id);
                                }
                            }
                            let selected =
                                self.selected.as_ref().is_some_and(|d| d.id == device.id);
                            if ui
                                .add_enabled(
                                    !self.busy || self.searching,
                                    egui::Button::new(format!("{}  {}", device.id, device.name))
                                        .selected(selected),
                                )
                                .clicked()
                            {
                                if self.searching {
                                    self.pending_scan_selection = Some(device.id);
                                    self.worker.request_scan_selection(device.id);
                                } else {
                                    self.send(Command::Select(device.id));
                                }
                            }
                        });
                    }
                });
        });
    }
    fn native_debug(&mut self, ui: &mut egui::Ui, p: Pane) {
        let e = self.settings.english;
        let d = dialog(131, e);
        statics(ui, p, d);
        let ready = self.connected && self.selected.is_some() && !self.busy;
        for (id, mode) in [
            (1224, WriteMode::Normal),
            (1223, WriteMode::Sync),
            (1222, WriteMode::Deferred),
        ] {
            let c = d.controls.iter().find(|c| c.id == id).unwrap();
            ui.scope_builder(egui::UiBuilder::new().max_rect(p.rect(c.rect)), |ui| {
                if !(self.settings.protocol == Protocol::ScServo) {
                    ui.disable();
                }
                ui.radio_value(&mut self.mode, mode, &c.text);
            });
        }
        if self.settings.protocol != Protocol::ScServo {
            self.mode = WriteMode::Normal;
        }
        let mut requested_torque = self.torque_state.unwrap_or(false);
        let torque = ui
            .scope_builder(egui::UiBuilder::new().max_rect(p.control(d, 1169)), |ui| {
                if !(ready) {
                    ui.disable();
                }
                ui.add(egui::Checkbox::new(&mut requested_torque, t(e, "扭矩输出", "Torque Enable"))
                    .indeterminate(self.torque_state.is_none()))
                    .on_hover_text(t(e, "勾选表示设备已读回使能；横线表示状态未知。异步写需执行后生效。", "Checked means enable was read from the device; a dash means unknown. Deferred writes require Action."))
                    .changed()
            })
            .inner;
        if torque {
            self.send(Command::Torque(
                requested_torque,
                self.mode,
                self.ids.clone(),
            ));
        }
        let slider = ui
            .scope_builder(egui::UiBuilder::new().max_rect(p.control(d, 1105)), |ui| {
                if !ready || self.sequence {
                    ui.disable();
                }
                ui.spacing_mut().slider_width = ui.available_width();
                ui.add(
                    egui::Slider::new(&mut self.motion.position, 0..=self.slider_max)
                        .show_value(false),
                )
                .changed()
            })
            .inner;
        let mut submitted = number(ui, p.control(d, 1258), &mut self.motion.acceleration);
        submitted |= number(ui, p.control(d, 1259), &mut self.motion.position);
        submitted |= number(ui, p.control(d, 1263), &mut self.motion.speed);
        submitted |= number(ui, p.control(d, 1264), &mut self.motion.torque);
        if (submitted || slider) && ready {
            self.pending_motion = Some(self.motion.clone());
        }
        if button(ui, p.control(d, 1260), ready, t(e, "设置", "Set")) {
            self.send(Command::Move(
                self.motion.clone(),
                self.mode,
                self.ids.clone(),
            ));
        }
        if button(
            ui,
            p.control(d, 1225),
            ready && self.mode == WriteMode::Deferred,
            t(e, "异步执行", "Action"),
        ) {
            self.send(Command::Action);
        }
        for (id, index) in [
            (1165, 5),
            (1166, 6),
            (1167, 2),
            (1168, 0),
            (1077, 3),
            (1247, 1),
            (1170, 4),
            (1172, 7),
        ] {
            let value = self
                .feedback
                .as_ref()
                .map(|f| f.values[index])
                .filter(|v| v.is_finite());
            let text = value
                .map(|v| match index {
                    6 => format!("{v:.1} V"),
                    5 => format!("{v:.0} °C"),
                    _ => format!("{v:.0}"),
                })
                .unwrap_or_else(|| {
                    if index == 6 {
                        "0.0 V".into()
                    } else {
                        "0".into()
                    }
                });
            ui.put(
                p.control(d, id),
                egui::Label::new(egui::RichText::new(text).color(Color32::from_rgb(0, 45, 115))),
            );
        }
        let state_rect = p.control(d, 1173);
        if let Some(feedback) = self.feedback.as_ref().filter(|f| f.status != 0) {
            let detail = status_text(feedback.status, e);
            if ui
                .put(
                    state_rect,
                    egui::Button::new(format!(
                        "{} 0x{:02X} · {}",
                        t(e, "故障", "Fault"),
                        feedback.status,
                        t(e, "详情", "Details")
                    )),
                )
                .on_hover_text(&detail)
                .clicked()
            {
                self.status_details = Some(detail);
            }
        } else {
            ui.put(
                state_rect,
                egui::Label::new(
                    self.feedback
                        .as_ref()
                        .map(|f| status_text(f.status, e))
                        .unwrap_or_else(|| t(e, "通信超时", "Timeout")),
                ),
            );
        }
        for (id, index) in [
            (1239, 0),
            (1257, 1),
            (1240, 2),
            (1241, 3),
            (1242, 4),
            (1243, 5),
            (1244, 6),
            (1267, 7),
        ] {
            if matches!(index, 1 | 7) && !self.curves[index] {
                continue;
            }
            let c = d.controls.iter().find(|c| c.id == id).unwrap();
            ui.put(
                p.rect(c.rect),
                egui::Checkbox::new(&mut self.curves[index], &c.text),
            );
        }
        for (id, value, maximum) in [
            (1261, &mut self.x_window, 64.),
            (1262, &mut self.x_offset, 2000.),
        ] {
            ui.scope_builder(egui::UiBuilder::new().max_rect(p.control(d, id)), |ui| {
                ui.spacing_mut().slider_width = ui.available_width();
                ui.add(
                    egui::Slider::new(value, if id == 1261 { 8. } else { 0. }..=maximum)
                        .show_value(false),
                );
            });
        }
        number(ui, p.control(d, 1288), &mut self.reference_max);
        number(ui, p.control(d, 1289), &mut self.reference_min);
        self.native_plot(ui, p.control(d, 1250));
        number(ui, p.control(d, 1282), &mut self.scan_first);
        number(ui, p.control(d, 1283), &mut self.scan_last);
        number(ui, p.control(d, 1284), &mut self.scan_delay);
        number(ui, p.control(d, 1286), &mut self.step);
        number(ui, p.control(d, 1294), &mut self.step_delay);
        for (id, alternate) in [(1285, true), (1287, false)] {
            if button(
                ui,
                p.control(d, id),
                ready,
                t(
                    e,
                    if self.sequence {
                        "停止"
                    } else if alternate {
                        "扫描"
                    } else {
                        "步进"
                    },
                    if self.sequence {
                        "Stop"
                    } else if alternate {
                        "Sweep"
                    } else {
                        "Step"
                    },
                ),
            ) {
                if self.sequence {
                    self.stop();
                } else {
                    self.sequence = self.send(Command::Sequence(Sequence {
                        motion: self.motion.clone(),
                        first: self.scan_first,
                        last: self.scan_last,
                        step: if alternate { 0 } else { self.step },
                        delay_ms: if alternate {
                            self.scan_delay
                        } else {
                            self.step_delay
                        }
                        .clamp(1, 60000),
                        alternate,
                        mode: self.mode,
                        ids: self.ids.clone(),
                    }));
                }
            }
        }
        ui.scope_builder(egui::UiBuilder::new().max_rect(p.control(d, 1290)), |ui| {
            if self.record {
                ui.disable();
            }
            ui.add(egui::DragValue::new(&mut self.record_seconds).range(0..=86400));
        });
        ui.scope_builder(egui::UiBuilder::new().max_rect(p.control(d, 1292)), |ui| {
            if self.record {
                ui.disable();
            }
            ui.add(
                egui::TextEdit::singleline(&mut self.record_path)
                    .desired_width(ui.available_width()),
            );
        });
        ui.put(
            p.control(d, 1295),
            egui::Label::new(self.record_count.to_string()),
        );
        if button(
            ui,
            p.control(d, 1291),
            ready || self.record,
            t(
                e,
                if self.record { "停止" } else { "导出" },
                if self.record { "Stop" } else { "Export" },
            ),
        ) {
            if self.record {
                self.record = false;
                self.recorder = None;
            } else {
                match crate::recording::Recording::open(std::path::Path::new(&self.record_path), e)
                {
                    Ok(r) => {
                        self.record_count = r.rows;
                        self.recorder = Some(r);
                        self.record = true;
                        self.record_started = Instant::now();
                        self.polling = true;
                        if !self.quiet(Command::Poll(true, self.settings.poll_ms)) {
                            self.record = false;
                            self.recorder = None;
                            self.polling = false;
                        }
                    }
                    Err(error) => self.error = Some(error),
                }
            }
        }
        if button(ui, p.control(d, 1293), !self.record, t(e, "清空", "Empty")) {
            self.confirm = Some(Confirmation::ClearRecording);
        }
    }
    fn native_plot(&self, ui: &mut egui::Ui, rect: Rect) {
        let painter = ui.painter().with_clip_rect(rect);
        painter.rect_filled(rect, 0., Color32::WHITE);
        let graph = rect.shrink2(egui::vec2(25., 7.));
        let y = |value: f64| graph.bottom() - value as f32 / 4400. * graph.height();
        for tick in 0..=10 {
            let yy = y(f64::from(tick * 400));
            let color = Stroke::new(1., Color32::from_gray(155));
            for x in (0..(graph.width() / 10.) as usize).map(|i| graph.left() + i as f32 * 10.) {
                painter.line_segment(
                    [
                        egui::pos2(x, yy),
                        egui::pos2((x + 6.).min(graph.right()), yy),
                    ],
                    color,
                );
            }
            let position = self
                .selected
                .as_ref()
                .map(|d| d.debug.position_scale.max(1))
                .unwrap_or(1);
            painter.text(
                egui::pos2(rect.left(), yy),
                Align2::LEFT_CENTER,
                (tick * 400 / i32::from(position)).to_string(),
                FontId::proportional(11.),
                Color32::BLACK,
            );
            painter.text(
                egui::pos2(rect.right(), yy),
                Align2::RIGHT_CENTER,
                ((tick * 400 - 2000) / 2).to_string(),
                FontId::proportional(11.),
                Color32::BLACK,
            );
        }
        let step = self.x_window.max(1.) as f32 * 0.18;
        for col in 0..(graph.width() / (step * 10.)).ceil() as usize {
            let x = graph.right() - col as f32 * step * 10.;
            for row in 0..(graph.height() / 10.) as usize {
                let yy = graph.top() + row as f32 * 10.;
                painter.line_segment(
                    [
                        egui::pos2(x, yy),
                        egui::pos2(x, (yy + 6.).min(graph.bottom())),
                    ],
                    Stroke::new(1., Color32::from_gray(155)),
                );
            }
        }
        let graph_painter = painter.with_clip_rect(graph);
        for limit in [self.reference_min, self.reference_max]
            .into_iter()
            .filter(|v| *v != 0. && v.is_finite())
        {
            for signed in [limit, -limit] {
                let yy = y(2000. + 2. * signed);
                graph_painter.line_segment(
                    [egui::pos2(graph.left(), yy), egui::pos2(graph.right(), yy)],
                    Stroke::new(1., Color32::from_rgb(180, 0, 180)),
                );
            }
        }
        let (position, speed) = self
            .selected
            .as_ref()
            .map(|d| {
                (
                    f64::from(d.debug.position_scale),
                    f64::from(d.debug.speed_scale),
                )
            })
            .unwrap_or((1., 1.));
        for channel in [0, 2, 3, 1, 7, 4, 6, 5] {
            if !self.curves[channel] {
                continue;
            }
            let mut previous = None;
            for (age, sample) in self.samples.iter().rev().enumerate() {
                let x = graph.right() + self.x_offset as f32 * 0.18 - age as f32 * step;
                if x < graph.left() - step {
                    break;
                }
                let value = plot_value(sample, channel, position, speed);
                if !value.is_finite() {
                    previous = None;
                    continue;
                }
                let point = egui::pos2(x, y(value));
                if let Some((before, prior_value)) = previous {
                    if crate::plot_continuity::connect(channel, prior_value, value) {
                        graph_painter
                            .line_segment([before, point], Stroke::new(1.2, COLORS[channel]));
                    }
                }
                previous = Some((point, value));
            }
        }
    }
    fn native_parameters(&mut self, ui: &mut egui::Ui, p: Pane, frame: &eframe::Frame) {
        let e = self.settings.english;
        let d = dialog(103, e);
        let ready = self.selected.is_some() && self.connected && !self.busy;
        for (id, label) in [
            (1070, t(e, "保存参数", "Save")),
            (1067, t(e, "载入参数", "Load")),
            (1069, t(e, "在线载入", "Online")),
            (1068, t(e, "恢复参数", "Recovery")),
            (1321, t(e, "中位校准", "Offset")),
        ] {
            if !button(
                ui,
                p.control(d, id),
                ready
                    && (id != 1069 || !self.offline)
                    && (id != 1321 || self.settings.protocol != Protocol::Pwm),
                label,
            ) {
                continue;
            }
            match id {
                1070 => {
                    self.open_file_dialog(file_ui::FilePurpose::SaveParameters, frame, ui.ctx())
                }
                1067 => {
                    self.open_file_dialog(file_ui::FilePurpose::LoadParameters, frame, ui.ctx())
                }
                1069 => {
                    self.send(Command::OnlineParameters);
                }
                1068 => self.confirm = Some(Confirmation::Restore),
                _ => self.confirm = Some(Confirmation::Calibrate),
            }
        }
        let status = self
            .parameter_status
            .map(|s| status_text(s, e))
            .unwrap_or_else(|| t(e, "通信超时", "Timeout"));
        ui.put(p.control(d, 1031), egui::Label::new(status).wrap());
        let rect = p.control(d, 1276);
        ui.painter().rect_filled(rect, 0., Color32::WHITE);
        ui.painter().rect_stroke(
            rect,
            0.,
            Stroke::new(1., Color32::GRAY),
            egui::StrokeKind::Inside,
        );
        let registers = self
            .selected
            .as_ref()
            .map(|d| d.profile.registers.clone())
            .unwrap_or_default();
        let mut inline_submit = false;
        ui.scope_builder(egui::UiBuilder::new().max_rect(rect.shrink(3.)), |ui| {
            egui::ScrollArea::both()
                .id_salt("native_parameters")
                .show(ui, |ui| {
                    egui::Grid::new("register_table")
                        .striped(true)
                        .min_col_width(48.)
                        .show(ui, |ui| {
                            for label in if e {
                                ["Address", "Memory", "Value", "Area", "R/W"]
                            } else {
                                ["地址", "内存表", "值", "区域", "读写"]
                            } {
                                ui.label(label);
                            }
                            ui.end_row();
                            for r in registers.iter().filter(|r| {
                                self.filter.is_empty()
                                    || r.name.to_lowercase().contains(&self.filter.to_lowercase())
                                    || r.address.to_string().contains(&self.filter)
                            }) {
                                let selected = self.register == Some(r.address);
                                let value = self
                                    .values
                                    .get(&r.address)
                                    .map(|v| v.to_string())
                                    .unwrap_or_else(|| "—".into());
                                let editable = ready
                                    && (r.writable() || (self.allow_defaults && r.default_only()));
                                // Render every cell before combining clicks: short-circuit
                                // boolean expressions would omit columns on a clicked frame.
                                let address_clicked = ui
                                    .selectable_label(selected, r.address.to_string())
                                    .clicked();
                                let name_clicked =
                                    ui.selectable_label(selected, r.name.as_str()).clicked();
                                let value_clicked = if selected && editable {
                                    let response = ui
                                        .add(egui::DragValue::new(&mut self.edit_value))
                                        .on_hover_text(t(
                                            e,
                                            "双击输入数值，回车或点击保存/设置",
                                            "Double-click to type; Enter or Save/Set to apply",
                                        ));
                                    inline_submit |= entered(ui, &response);
                                    response.clicked()
                                } else {
                                    ui.selectable_label(selected, value.as_str()).clicked()
                                };
                                let region_clicked =
                                    ui.selectable_label(selected, r.region.as_str()).clicked();
                                let access_clicked = ui
                                    .selectable_label(
                                        selected,
                                        if r.writable() {
                                            t(e, "读写", "RW")
                                        } else if r.default_only() {
                                            t(e, "默认", "Default")
                                        } else {
                                            t(e, "只读", "RO")
                                        },
                                    )
                                    .clicked();
                                if (address_clicked
                                    || name_clicked
                                    || value_clicked
                                    || region_clicked
                                    || access_clicked)
                                    && !selected
                                {
                                    self.register = Some(r.address);
                                    self.edit_value =
                                        self.values.get(&r.address).copied().unwrap_or(0);
                                }
                                ui.end_row();
                            }
                        });
                });
        });
        if let Some(register) = self
            .register
            .and_then(|a| registers.iter().find(|r| r.address == a))
        {
            ui.put(
                p.rect([287., 271., 105., 19.]),
                egui::Label::new(format!("{}: {}", register.address, register.name)).wrap(),
            );
            let writable =
                ready && (register.writable() || (self.allow_defaults && register.default_only()));
            let submitted = ui
                .add_enabled_ui(writable, |ui| {
                    number(ui, p.control(d, 1277), &mut self.edit_value)
                })
                .inner;
            let action_label = if matches!(
                register.region.as_str(),
                "EPROM" | "EPROM1" | "DEFAULT" | "INFO"
            ) {
                t(e, "保存", "Save")
            } else {
                t(e, "设置", "Set")
            };
            let clicked = button(ui, p.control(d, 1278), writable, action_label);
            if writable && (submitted || inline_submit || clicked) {
                self.send(Command::Write(
                    register.address,
                    self.edit_value,
                    self.allow_defaults,
                ));
            }
        } else {
            button(ui, p.control(d, 1278), false, t(e, "保存", "Save"));
        }
        ui.put(
            p.rect([287., 235., 105., 35.]),
            egui::Label::new(t(e,
                "点击参数行，双击数值编辑；回车或保存/设置后写入。只读参数不能修改。",
                "Select a row, double-click its value to edit. Enter or Save/Set applies it. Read-only values cannot be changed.",
            )).wrap(),
        );
        ui.scope_builder(
            egui::UiBuilder::new().max_rect(p.rect([287., 80., 105., 150.])),
            |ui| {
                ui.label(t(e, "筛选", "Filter"));
                ui.add(
                    egui::TextEdit::singleline(&mut self.filter)
                        .desired_width(ui.available_width()),
                );
                if ui
                    .add_enabled(
                        ready,
                        egui::Button::new(t(e, "读取参数", "Read parameters")),
                    )
                    .clicked()
                {
                    self.send(Command::ReadParameters);
                }
                ui.checkbox(
                    &mut self.allow_defaults,
                    t(e, "编辑默认参数", "Edit defaults"),
                );
                if ui
                    .add_enabled(
                        ready,
                        egui::Button::new(t(e, "设备内备份", "Back up in device")),
                    )
                    .clicked()
                {
                    self.send(Command::Backup);
                }
                if let Some(register) = self
                    .register
                    .and_then(|a| registers.iter().find(|r| r.address == a))
                {
                    ui.label(format!(
                        "{} {} … {}",
                        t(e, "范围", "Range"),
                        register
                            .min
                            .map(|value| value.to_string())
                            .unwrap_or_else(|| "—".into()),
                        register
                            .max
                            .map(|value| value.to_string())
                            .unwrap_or_else(|| "—".into())
                    ));
                    ui.label(format!(
                        "{} {}",
                        t(e, "默认", "Default"),
                        register
                            .default
                            .map(|v| v.to_string())
                            .unwrap_or_else(|| "—".into())
                    ));
                }
            },
        );
    }
    fn native_firmware(&mut self, ui: &mut egui::Ui, p: Pane, frame: &eframe::Frame) {
        let e = self.settings.english;
        let d = dialog(129, e);
        statics(ui, p, d);
        let area = p.control(d, 1263);
        ui.scope_builder(egui::UiBuilder::new().max_rect(area), |ui| {
            egui::ScrollArea::both()
                .id_salt("native_stats")
                .show(ui, |ui| {
                    egui::Grid::new("comm_stats").striped(true).show(ui, |ui| {
                        for label in if e {
                            ["ID", "OK", "Fail", "µs", "Mean µs", "kbit/s"]
                        } else {
                            ["ID", "成功", "失败", "响应 µs", "平均 µs", "kbit/s"]
                        } {
                            ui.label(label);
                        }
                        ui.end_row();
                        for s in &self.comm_stats {
                            for text in [
                                s.id.to_string(),
                                s.successes.to_string(),
                                s.failures.to_string(),
                                s.last_us.to_string(),
                                format!("{:.1}", s.average_us),
                                format!("{:.2}", s.kbps),
                            ] {
                                ui.label(text);
                            }
                            ui.end_row();
                        }
                    });
                    ui.label(format!(
                        "TX {} B / RX {} B · {} {}",
                        self.tx,
                        self.rx,
                        t(e, "失败", "Failures"),
                        self.timeouts
                    ));
                });
        });
        if button(
            ui,
            p.control(d, 1260),
            self.selected.is_some() && !self.busy,
            t(
                e,
                if self.testing { "停止" } else { "测试" },
                if self.testing { "Stop" } else { "Test" },
            ),
        ) {
            let on = !self.testing;
            if self.send(Command::Communication(on)) {
                self.testing = on;
            }
        }
        if button(ui, p.control(d, 1264), !self.busy, t(e, "清除", "Clear")) {
            self.timeouts = 0;
            self.latency = 0;
            self.send(Command::ClearStatistics);
        }
        ui.scope_builder(egui::UiBuilder::new().max_rect(p.control(d, 1266)), |ui| {
            ui.label(&self.firmware_name);
            ui.label(&self.firmware_description);
            if let Some(f) = &self.firmware {
                ui.label(format!(
                    "{:?} · {} {} · 0x{:04X}",
                    f.mode,
                    f.data.len(),
                    t(e, "字节", "bytes"),
                    f.base_address
                ));
            }
        });
        let (a, b) = self.progress;
        ui.put(
            p.control(d, 1121),
            egui::ProgressBar::new(if b == 0 { 0. } else { a as f32 / b as f32 })
                .show_percentage()
                .text(format!(
                    "{}% · {a}/{b}",
                    if b == 0 { 0 } else { a * 100 / b }
                )),
        );
        if button(
            ui,
            p.control(d, 1124),
            self.selected.is_some() && !self.busy && !self.offline,
            t(e, "在线检测", "Online"),
        ) {
            self.send(Command::OnlineFirmware(String::new()));
        }
        if button(ui, p.control(d, 1122), !self.busy, t(e, "打开固件", "Open")) {
            self.open_file_dialog(file_ui::FilePurpose::Firmware, frame, ui.ctx());
        }
        if button(
            ui,
            p.control(d, 1123),
            self.uploading || (self.connected && self.firmware.is_some() && !self.busy),
            t(
                e,
                if self.uploading {
                    "取消传输"
                } else {
                    "升级固件"
                },
                if self.uploading { "Cancel" } else { "Upgrade" },
            ),
        ) {
            if self.uploading {
                self.worker.cancel.store(true, Ordering::Relaxed);
            } else {
                self.confirm = Some(Confirmation::Upload);
            }
        }
    }
    pub(super) fn extra_settings(&mut self, ui: &mut egui::Ui, frame: &eframe::Frame) {
        let e = self.settings.english;
        ui.label(t(
            e,
            "Ubuntu 串口与采样设置",
            "Ubuntu serial and sampling settings",
        ));
        ui.add_enabled_ui(!self.connected && !self.busy, |ui| {
            ui.text_edit_singleline(&mut self.settings.port);
            ui.add(egui::DragValue::new(&mut self.settings.baud).range(1200..=4_000_000));
            egui::ComboBox::from_id_salt("protocol")
                .selected_text(format!("{:?}", self.settings.protocol))
                .show_ui(ui, |ui| {
                    for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
                        if ui
                            .selectable_value(
                                &mut self.settings.protocol,
                                protocol,
                                format!("{protocol:?}"),
                            )
                            .changed()
                        {
                            self.hex_mode = firmware_mode(protocol);
                        }
                    }
                });
        });
        ui.horizontal(|ui| {
            ui.label("ID");
            ui.add(egui::DragValue::new(&mut self.settings.first).range(0..=253));
            ui.label("–");
            ui.add(egui::DragValue::new(&mut self.settings.last).range(0..=253));
        });
        if ui
            .add_enabled(
                self.connected && self.selected.is_some() && !self.busy,
                egui::Checkbox::new(&mut self.polling, t(e, "实时反馈", "Live feedback")),
            )
            .changed()
        {
            self.quiet(Command::Poll(self.polling, self.settings.poll_ms));
        }
        ui.horizontal(|ui| {
            ui.label(t(e, "采样间隔 ms", "Sample interval ms"));
            if ui
                .add(egui::DragValue::new(&mut self.settings.poll_ms).range(5..=60000))
                .changed()
                && self.polling
            {
                self.quiet(Command::Poll(true, self.settings.poll_ms));
            }
        });
        if ui
            .add_enabled(
                !self.busy,
                egui::Checkbox::new(
                    &mut self.response_level,
                    t(e, "写入应答", "Write acknowledgement"),
                ),
            )
            .changed()
        {
            self.quiet(Command::ResponseLevel(self.response_level));
        }
        ui.add_enabled(
            !self.record,
            egui::TextEdit::singleline(&mut self.record_path).desired_width(320.),
        );
        if ui
            .add_enabled(
                !self.record,
                egui::Button::new(t(e, "选择采集文件", "Browse recording file")),
            )
            .clicked()
        {
            self.open_file_dialog(file_ui::FilePurpose::Recording, frame, ui.ctx());
        }
        if ui.button(t(e, "清除曲线", "Clear plot")).clicked() {
            self.samples.clear();
        }
        ui.horizontal(|ui| {
            for mode in [FirmwareMode::Bus, FirmwareMode::Pwm, FirmwareMode::Modbus] {
                ui.selectable_value(&mut self.hex_mode, mode, format!("{mode:?}"));
            }
        });
        if ui
            .add_enabled(
                !self.busy && !self.offline,
                egui::Button::new(t(e, "更新型号配置", "Update catalog")),
            )
            .clicked()
        {
            self.send(Command::UpdateCatalog(e));
        }
        if ui
            .add_enabled(
                !self.busy,
                egui::Button::new(t(e, "导入离线配置", "Import offline catalogs")),
            )
            .clicked()
        {
            self.open_file_dialog(file_ui::FilePurpose::Catalog, frame, ui.ctx());
        }
        for (source, label) in [
            (Source::Local, t(e, "使用当前目录配置", "Local catalogs")),
            (Source::Cached, t(e, "使用缓存配置", "Cached catalogs")),
        ] {
            if ui
                .add_enabled(!self.busy, egui::Button::new(label))
                .clicked()
            {
                self.send(Command::ConfigSource(source));
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn original_dialog_layout_and_dual_axis_values_are_retained() {
        for english in [false, true] {
            for (id, count) in [(103, 10), (129, 10), (130, 17), (131, 72)] {
                let d = dialog(id, english);
                assert_eq!(d.controls.len(), count);
                for c in &d.controls {
                    assert!(c.rect[2] > 0. && c.rect[3] > 0.);
                }
            }
        }
        let sample = Sample {
            values: [100., 200., 123., -25., 88., 36., 12., 1.],
            goal_speed: 75.,
        };
        assert_eq!(plot_value(&sample, 0, 4., 10.), 400.);
        assert_eq!(plot_value(&sample, 3, 4., 10.), 1950.);
        assert_eq!(plot_value(&sample, 5, 4., 10.), 2720.);
        assert_eq!(plot_value(&sample, 6, 4., 10.), 2240.);
    }
}
