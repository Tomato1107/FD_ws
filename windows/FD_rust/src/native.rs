//! Native dialogs use the original resource templates; all handlers execute Rust code.
use crate::{
    action_messages::{self, Action, Message},
    config_store::Source,
    device::{Device, Motion},
    firmware::FirmwareMode,
    formats::{FirmwareImage, ParameterFile},
    native_plot::{self, PlotSample},
    native_progress,
    protocol::{self, Protocol, WriteMode},
    recording::Recording,
    worker::{self, Command, Event, Sequence},
};
use std::{
    cell::{Cell, RefCell},
    collections::BTreeMap,
    mem::{size_of, zeroed},
    path::PathBuf,
    ptr::{null, null_mut},
    sync::atomic::Ordering,
};
use windows_sys::Win32::{
    Foundation::*,
    Globalization::GetUserDefaultLangID,
    Graphics::Gdi::*,
    System::{LibraryLoader::*, Registry::*},
    UI::{Controls::*, HiDpi::*, Input::KeyboardAndMouse::*, WindowsAndMessaging::*},
};
const TIMER: usize = 1;
const WORKER_READY: u32 = WM_APP + 1;
const TBM_GETPOS: u32 = WM_USER;
thread_local! {
    static DIAGNOSTIC_ERRORS: RefCell<Option<Vec<String>>> = const { RefCell::new(None) };
}
const CURVES: [i32; 8] = [1239, 1257, 1240, 1241, 1242, 1243, 1244, 1267];
#[cfg(test)]
thread_local! {
    static INVALIDATIONS: RefCell<BTreeMap<usize, usize>> = RefCell::new(BTreeMap::new());
}
unsafe fn invalidate(h: HWND) {
    #[cfg(test)]
    INVALIDATIONS.with(|calls| *calls.borrow_mut().entry(h as usize).or_default() += 1);
    InvalidateRect(h, null(), 0);
}
fn wide(s: &str) -> Vec<u16> {
    s.encode_utf16().chain(Some(0)).collect()
}
unsafe fn text(h: HWND, id: i32, s: &str) {
    // Timer and worker drains revisit unchanged labels; WM_SETTEXT repaints them.
    if get(h, id) != s {
        SetDlgItemTextW(h, id, wide(s).as_ptr());
    }
}
unsafe fn get(h: HWND, id: i32) -> String {
    let c = GetDlgItem(h, id);
    let len = GetWindowTextLengthW(c).max(0) as usize;
    let mut b = vec![0u16; len + 1];
    GetWindowTextW(c, b.as_mut_ptr(), b.len() as i32);
    String::from_utf16_lossy(&b[..len])
}
unsafe fn number(h: HWND, id: i32) -> Result<i32, String> {
    get(h, id)
        .trim()
        .parse()
        .map_err(|_| format!("请输入有效整数 / Enter an integer (control {id})"))
}
unsafe fn checked(h: HWND, id: i32) -> bool {
    SendDlgItemMessageW(h, id, BM_GETCHECK, 0, 0) == BST_CHECKED as isize
}
unsafe fn check(h: HWND, id: i32, on: bool) {
    SendDlgItemMessageW(
        h,
        id,
        BM_SETCHECK,
        if on { BST_CHECKED } else { BST_UNCHECKED } as usize,
        0,
    );
}
unsafe fn enabled(h: HWND, id: i32, on: bool) {
    let control = GetDlgItem(h, id);
    if !control.is_null() && (IsWindowEnabled(control) != 0) != on {
        EnableWindow(control, on as i32);
    }
}
unsafe fn combo(h: HWND, id: i32, items: &[String], selected: usize) {
    for (index, s) in items.iter().enumerate() {
        // Original uses CB_INSERTSTRING: resource CBS_SORT must not reorder baud/parity values.
        SendDlgItemMessageW(h, id, CB_INSERTSTRING, index, wide(s).as_ptr() as isize);
    }
    SendDlgItemMessageW(h, id, CB_SETCURSEL, selected, 0);
}
unsafe fn info(h: HWND, s: &str, error: bool) {
    if DIAGNOSTIC_ERRORS.with(|slot| {
        if let Some(errors) = slot.borrow_mut().as_mut() { errors.push(s.into()); true } else { false }
    }) { return; }
    MessageBoxW(
        h,
        wide(s).as_ptr(),
        wide("FD Rust").as_ptr(),
        MB_OK
            | if error {
                MB_ICONERROR
            } else {
                MB_ICONINFORMATION
            },
    );
}
unsafe fn action_info(owner: HWND, message: &Message) {
    MessageBoxW(
        owner,
        wide(&message.body).as_ptr(),
        wide(message.title).as_ptr(),
        message.flags,
    );
}
unsafe fn action_completion(
    owner: HWND,
    action: Action,
    english: bool,
    result: &Result<String, String>,
) {
    if let Some(message) = action.completion(english, result) {
        action_info(owner, &message);
    }
}
unsafe fn online_info(h: HWND, s: &str, english: bool, error: bool) {
    MessageBoxW(
        h,
        wide(s).as_ptr(),
        wide(if english {
            "Online detection"
        } else {
            "在线检测"
        })
        .as_ptr(),
        MB_OK | if error { MB_ICONERROR } else { MB_ICONWARNING },
    );
}
unsafe fn confirm(h: HWND, s: &str) -> bool {
    MessageBoxW(
        h,
        wide(s).as_ptr(),
        wide("FD Rust").as_ptr(),
        MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2,
    ) == IDYES
}
fn say(en: bool, zh: &str, english: &str) -> String {
    if en {
        english.into()
    } else {
        zh.into()
    }
}
fn language_path() -> PathBuf {
    std::env::var_os("LOCALAPPDATA")
        .map(PathBuf::from)
        .unwrap_or_else(std::env::temp_dir)
        .join("FD_rust")
        .join("language.txt")
}
fn initial_english() -> bool {
    unsafe {
        let mut data = [0u16; 32];
        let mut bytes = (data.len() * 2) as u32;
        if RegGetValueW(
            HKEY_CURRENT_USER,
            wide("Software\\FD").as_ptr(),
            wide("Langu").as_ptr(),
            RRF_RT_REG_SZ,
            null_mut(),
            data.as_mut_ptr().cast(),
            &mut bytes,
        ) == 0
        {
            return data[0] == b'1' as u16;
        }
        GetUserDefaultLangID() != 2052
    }
}
fn status_text(status: u8, english: bool, multiline: bool) -> String {
    let mut labels = Vec::new();
    for (bit, zh, en) in [
        (1, "过压/欠压", "Voltage"),
        (4, "过热", "Heat"),
        (8, "过流", "Current"),
        (32, "过载", "Load"),
        (2, "传感器出错", "Sensor"),
    ] {
        if status & bit != 0 {
            labels.push(if english { en } else { zh });
        }
    }
    if labels.is_empty() {
        return say(english, "通信正常", "Normal");
    }
    if multiline {
        labels.join("\r\n") + "\r\n"
    } else {
        labels.join(" ")
    }
}
fn template(id: u16, en: bool) -> &'static [u8] {
    match (id, en) {
        (130, false) => include_bytes!("../assets/dialog_130_2052.bin"),
        (130, true) => include_bytes!("../assets/dialog_130_1033.bin"),
        (131, false) => include_bytes!("../assets/dialog_131_2052.bin"),
        (131, true) => include_bytes!("../assets/dialog_131_1033.bin"),
        (103, false) => include_bytes!("../assets/dialog_103_2052.bin"),
        (103, true) => include_bytes!("../assets/dialog_103_1033.bin"),
        (129, false) => include_bytes!("../assets/dialog_129_2052.bin"),
        (129, true) => include_bytes!("../assets/dialog_129_1033.bin"),
        _ => unreachable!(),
    }
}
unsafe fn dialog(id: u16, en: bool, parent: HWND, data: isize) -> HWND {
    // DLGTEMPLATE requires DWORD alignment; include_bytes alone does not guarantee it.
    let raw = template(id, en);
    let mut aligned = vec![0u32; raw.len().div_ceil(4)];
    std::ptr::copy_nonoverlapping(raw.as_ptr(), aligned.as_mut_ptr() as *mut u8, raw.len());
    CreateDialogIndirectParamW(
        GetModuleHandleW(null()),
        aligned.as_ptr() as *const DLGTEMPLATE,
        parent,
        Some(dialog_proc),
        data,
    )
}
struct Runtime {
    app: RefCell<Native>,
    main: Cell<HWND>,
    debug: Cell<HWND>,
    plot_original: Cell<isize>,
    position_scale: Cell<i32>,
    progress_original: Cell<isize>,
    progress_done: Cell<usize>,
    progress_total: Cell<usize>,
    samples: RefCell<Vec<PlotSample>>,
}
impl Runtime {
    fn new() -> Box<Self> {
        Box::new(Runtime {
            app: RefCell::new(Native::new()),
            main: Cell::new(null_mut()),
            debug: Cell::new(null_mut()),
            plot_original: Cell::new(0),
            progress_original: Cell::new(0),
            progress_done: Cell::new(0),
            progress_total: Cell::new(100),
            position_scale: Cell::new(1),
            samples: RefCell::new(Vec::new()),
        })
    }
}
struct Native {
    runtime: *const Runtime,
    pending_import: Option<(ParameterFile, String)>,
    pending_motion: Option<Motion>,
    pending_scan_selection: Option<u8>,
    moving: bool,
    main: HWND,
    pages: [HWND; 3],
    tab: usize,
    en: bool,
    worker: worker::Worker,
    connected: bool,
    busy: bool,
    searching: bool,
    selected: Option<Device>,
    devices: Vec<Device>,
    protocols: BTreeMap<u8, Protocol>,
    protocol: Protocol,
    values: BTreeMap<u16, i32>,
    register: Option<u16>,
    mode: WriteMode,
    allow_defaults: bool,
    torque_state: Option<bool>,
    sequence: Option<bool>,
    testing: bool,
    firmware: Option<FirmwareImage>,
    firmware_name: String,
    hex_mode: FirmwareMode,
    recorder: Option<Recording>,
    record_limit: u64,
    record_count: u64,

    hidden_curves: bool,
    uploading: bool,
    hex_enabled: bool,
    completion_popup: bool,
    action_popup: Option<Action>,
    online_popup: bool,
    checking_catalogs: bool,
    catalog_messages: Vec<String>,
    closing: bool,
}
impl Native {
    fn new() -> Self {
        let en = initial_english();
        Self {
            runtime: null(),
            pending_import: None,
            pending_motion: None,
            pending_scan_selection: None,
            moving: false,
            main: null_mut(),
            pages: [null_mut(); 3],
            tab: 0,
            en,
            worker: worker::spawn(),
            connected: false,
            busy: false,
            searching: false,
            selected: None,
            devices: vec![],
            protocols: BTreeMap::new(),
            protocol: Protocol::ScServo,
            values: BTreeMap::new(),
            register: None,
            mode: WriteMode::Normal,
            allow_defaults: false,
            torque_state: None,
            sequence: None,
            testing: false,
            firmware: None,
            firmware_name: String::new(),
            hex_mode: FirmwareMode::Bus,
            recorder: None,
            record_limit: 0,
            record_count: 0,

            hidden_curves: false,
            uploading: false,
            hex_enabled: false,
            completion_popup: false,
            action_popup: None,
            online_popup: false,
            checking_catalogs: false,
            catalog_messages: Vec::new(),
            closing: false,
        }
    }
    unsafe fn init(&mut self) -> Result<(), String> {
        let icon = LoadIconW(GetModuleHandleW(null()), 187usize as *const u16);
        SendMessageW(self.main, WM_SETICON, ICON_SMALL as usize, icon as isize);
        SendMessageW(self.main, WM_SETICON, ICON_BIG as usize, icon as isize);
        SetWindowTextW(self.main, wide("FT SCServo Debug V1.9.8.5").as_ptr());
        let tabs = GetDlgItem(self.main, 1010);
        let labels = if self.en {
            ["Debug", "Programming", "Upgrade"]
        } else {
            ["调试", "编程", "升级"]
        };
        for (i, label) in labels.iter().enumerate() {
            let mut w = wide(label);
            let mut item: TCITEMW = zeroed();
            item.mask = TCIF_TEXT;
            item.pszText = w.as_mut_ptr();
            SendMessageW(tabs, TCM_INSERTITEMW, i, &item as *const _ as isize);
        }
        let ptr = self.runtime as isize;
        for (i, id) in [131, 103, 129].into_iter().enumerate() {
            let h = dialog(id, self.en, tabs, ptr);
            if h.is_null() {
                return Err(format!("CreateDialog {id} failed: {}", GetLastError()));
            }
            self.pages[i] = h;
            let mut r: RECT = zeroed();
            GetClientRect(h, &mut r);
            MoveWindow(h, 0, 30, r.right, r.bottom, 1);
            ShowWindow(h, if i == 0 { SW_SHOW } else { SW_HIDE });
        }
        let ports = protocol::ports();
        combo(self.main, 1174, &ports, 0);
        let rates = [
            1000000, 500000, 250000, 256000, 128000, 115200, 76800, 57600, 56000, 38400, 19200,
            14400, 9600, 4800,
        ]
        .map(|n| n.to_string());
        combo(self.main, 1173, &rates, 5);
        combo(
            self.main,
            1177,
            &["NONE".into(), "ODD".into(), "EVEN".into()],
            0,
        );
        combo(
            self.main,
            1180,
            &["简体中文".into(), "English".into()],
            self.en as usize,
        );
        text(self.main, 1298, "25");
        list_columns(
            GetDlgItem(self.main, 1172),
            &[
                (say(self.en, "ID号", "ID"), 40),
                (say(self.en, "型号", "Modle"), 110),
            ],
        );
        let d = self.pages[0];
        let torque_control = GetDlgItem(d, 1169);
        SetWindowLongPtrW(torque_control, GWL_STYLE,
            (GetWindowLongPtrW(torque_control, GWL_STYLE) & !0xf) | BS_AUTO3STATE as isize);
        self.show_torque_state(None);
        (*self.runtime).debug.set(d);
        for (id, value) in [
            (1258, "0"),
            (1259, "2047"),
            (1263, "0"),
            (1264, "0"),
            (1282, "0"),
            (1283, "1023"),
            (1284, "2500"),
            (1286, "4"),
            (1294, "20"),
            (1288, "0"),
            (1289, "0"),
            (1290, "0"),
            (1292, "record.txt"),
            (1295, "0"),
        ] {
            text(d, id, value);
        }
        for id in [1165, 1167, 1168, 1077, 1170, 1247, 1172] {
            text(d, id, "0");
        }
        text(d, 1166, "0.0 V");
        text(d, 1173, &say(self.en, "通信超时", "Timeout"));
        check(d, 1224, true);
        for id in [1239, 1240, 1241] {
            check(d, id, true);
        }
        for id in [1257, 1267] {
            ShowWindow(GetDlgItem(d, id), SW_HIDE);
        }
        for (id, min, max, pos) in [(1105, 0, 4095, 2047), (1261, 8, 64, 8), (1262, 0, 2000, 0)] {
            SendDlgItemMessageW(d, id, TBM_SETRANGEMIN, 0, min);
            SendDlgItemMessageW(d, id, TBM_SETRANGEMAX, 0, max);
            SendDlgItemMessageW(d, id, TBM_SETPOS, 1, pos);
        }
        for (id, limit) in [
            (1259, 6),
            (1258, 5),
            (1263, 5),
            (1264, 5),
            (1282, 5),
            (1283, 5),
            (1284, 5),
            (1286, 4),
            (1294, 4),
            (1288, 5),
            (1289, 5),
            (1290, 5),
        ] {
            SendDlgItemMessageW(d, id, EM_SETLIMITTEXT, limit, 0);
        }
        SendDlgItemMessageW(self.main, 1298, EM_SETLIMITTEXT, 3, 0);
        let rows = std::fs::read("record.txt")
            .map(|b| {
                let lines = b.iter().filter(|&&c| c == b'\n').count()
                    + usize::from(b.last().is_some_and(|&c| c != b'\n'));
                lines.saturating_sub(1)
            })
            .unwrap_or(0);
        text(d, 1295, &rows.to_string());
        let plot = GetDlgItem(d, 1250);
        SetWindowLongPtrW(plot, GWLP_USERDATA, ptr);
        (*self.runtime).plot_original.set(SetWindowLongPtrW(
            plot,
            GWLP_WNDPROC,
            plot_proc as *const () as isize,
        ));
        list_columns(
            GetDlgItem(self.pages[1], 1276),
            &[
                (say(self.en, "地址", "Address"), 60),
                (say(self.en, "内存", "Memory"), 160),
                (say(self.en, "数值", "Value"), 80),
                (say(self.en, "存储区域", "Area"), 80),
                (say(self.en, "读写", "R/W"), 80),
            ],
        );
        let progress = GetDlgItem(self.pages[2], 1121);
        SetWindowLongPtrW(progress, GWLP_USERDATA, ptr);
        (*self.runtime).progress_original.set(SetWindowLongPtrW(
            progress,
            GWLP_WNDPROC,
            progress_proc as *const () as isize,
        ));
        text(self.pages[1], 1031, &say(self.en, "通信超时", "Timeout"));
        self.update_enabled();
        let target = self.main as usize;
        self.worker.set_wakeup(Some(Box::new(move || unsafe {
            PostMessageW(target as HWND, WORKER_READY, 0, 0);
        })));
        SetTimer(self.main, TIMER, 33, None);
        Ok(())
    }
    unsafe fn queue(&mut self, c: Command) {
        if self.busy || self.closing {
            return;
        }
        if let Command::Write(address, value, allow_defaults) = &c {
            if let Some(device) = &self.selected {
                if let Err(error) = crate::parameters::validate_write(self.protocol, device, *address, *value, *allow_defaults) {
                    info(self.main, &error, true);
                    return;
                }
            }
        }
        self.action_popup = Action::from_command(&c);
        self.completion_popup = matches!(
            &c,
            Command::OnlineFirmware(_) | Command::ConfigSource(_) | Command::ImportCatalog(_)
        );
        self.online_popup = matches!(&c, Command::OnlineFirmware(_));
        if self.online_popup {
            self.firmware = None;
            self.firmware_name.clear();
            text(
                self.pages[2],
                1266,
                &say(self.en, "正在查询在线固件…", "Checking online firmware…"),
            );
        }
        if matches!(&c, Command::UpdateCatalog(_)) {
            self.checking_catalogs = true;
            self.catalog_messages.clear();
        }
        self.moving = matches!(&c, Command::Move(..));
        self.uploading = matches!(&c, Command::Upload(_));
        if self.uploading {
            (*self.runtime).progress_done.set(0);
            (*self.runtime).progress_total.set(100);
            invalidate(GetDlgItem(self.pages[2], 1121));
        }
        self.worker.cancel.store(false, Ordering::Relaxed);
        match self.worker.commands.try_send(c) {
            Ok(()) => self.busy = true,
            Err(e) => {
                self.action_popup = None;
                self.completion_popup = false;
                self.online_popup = false;
                info(self.main, &e.to_string(), true);
            }
        }
        self.update_enabled();
    }
    unsafe fn quiet(&mut self, c: Command) {
        if let Err(e) = self.worker.commands.try_send(c) {
            info(self.main, &e.to_string(), true);
        }
    }
    unsafe fn select_device_row(&mut self, index: i32) {
        if self.closing || !self.connected || index < 0 { return; }
        let Some(device) = self.devices.get(index as usize) else { return; };
        let id = device.id;
        if self.searching {
            self.pending_scan_selection = Some(id);
            self.worker.request_scan_selection(id);
        } else if !self.busy {
            self.queue(Command::Select(id));
        } else { return; }
        text(self.main, 1178, &if self.en { format!("Select ID:{id}") } else { format!("选中ID:{id}") });
    }
    unsafe fn show_torque_state(&mut self, state: Option<bool>) {
        self.torque_state = state;
        let value = state.map(usize::from).unwrap_or(2);
        if SendDlgItemMessageW(self.pages[0], 1169, BM_GETCHECK, 0, 0) as usize != value {
            SendDlgItemMessageW(self.pages[0], 1169, BM_SETCHECK, value, 0);
        }
    }
    unsafe fn clear_device(&mut self) {
        self.show_torque_state(None);
        (*self.runtime).samples.borrow_mut().clear();
        invalidate(GetDlgItem(self.pages[0], 1250));
        self.pending_motion = None;
        self.pending_scan_selection = None;
        self.selected = None;
        self.register = None;
        self.values.clear();
        self.sequence = None;
        self.testing = false;
        self.stop_recording();
        text(self.pages[1], 1277, "");
        text(self.pages[1], 1280, "--");
        text(self.pages[1], 1031, &say(self.en, "通信超时", "Timeout"));
        SendDlgItemMessageW(self.pages[1], 1276, LVM_DELETEALLITEMS, 0, 0);
    }
    unsafe fn update_enabled(&mut self) {
        enabled(self.main, 1172, !self.busy || self.searching);
        enabled(self.main, 1010, !self.uploading);
        for id in [1173, 1174, 1177, 1298] {
            enabled(self.main, id, !self.connected && !self.busy);
        }
        enabled(self.main, 1175, !self.busy);
        enabled(self.main, 1176, !self.busy || self.searching);
        text(
            self.main,
            1175,
            &say(
                self.en,
                if self.connected { "关闭" } else { "打开" },
                if self.connected { "Close" } else { "Open" },
            ),
        );
        text(
            self.main,
            1176,
            &say(
                self.en,
                if self.searching { "停止" } else { "搜索" },
                if self.searching { "Stop" } else { "Search" },
            ),
        );
        let idle = !self.busy;
        let ready = self.connected && self.selected.is_some() && idle;
        let d = self.pages[0];
        enabled(d, 1225, idle && self.mode == WriteMode::Deferred);
        enabled(d, 1285, idle && self.sequence != Some(false));
        enabled(d, 1287, idle && self.sequence != Some(true));
        enabled(d, 1260, idle);
        enabled(d, 1169, idle);
        enabled(d, 1105, idle || self.moving);
        enabled(d, 1291, idle || self.recorder.is_some());
        enabled(d, 1293, self.recorder.is_none());
        text(
            d,
            1285,
            &say(
                self.en,
                if self.sequence == Some(true) {
                    "停止"
                } else {
                    "扫描"
                },
                if self.sequence == Some(true) {
                    "Stop"
                } else {
                    "Sweep"
                },
            ),
        );
        text(
            d,
            1287,
            &say(
                self.en,
                if self.sequence == Some(false) {
                    "停止"
                } else {
                    "步进"
                },
                if self.sequence == Some(false) {
                    "Stop"
                } else {
                    "Setp"
                },
            ),
        );
        for id in [1222, 1223] {
            enabled(d, id, self.protocol == Protocol::ScServo);
        }
        let p = self.pages[1];
        for id in [1070, 1067, 1068, 1069, 1321] {
            enabled(
                p,
                id,
                idle && (id != 1321 || self.protocol != Protocol::Pwm),
            );
        }
        let writable = self
            .register
            .and_then(|address| self.selected.as_ref()?.profile.register(address))
            .is_some_and(|r| r.writable() || (r.default_only() && self.allow_defaults));
        enabled(p, 1277, ready && writable);
        enabled(p, 1278, ready && writable);
        let f = self.pages[2];
        enabled(f, 1260, idle || self.testing);
        enabled(f, 1122, !self.busy);
        enabled(f, 1124, idle);
        enabled(
            f,
            1123,
            (self.connected && self.firmware.is_some() && !self.busy) || self.uploading,
        );
        text(
            f,
            1123,
            &say(
                self.en,
                if self.uploading {
                    "取消"
                } else {
                    "升级固件"
                },
                if self.uploading { "Cancel" } else { "Upgrade" },
            ),
        );
        text(
            f,
            1260,
            &say(
                self.en,
                if self.testing { "停止" } else { "测试" },
                if self.testing { "Stop" } else { "Test" },
            ),
        );
    }
    unsafe fn motion(&self) -> Result<Motion, String> {
        let d = self.pages[0];
        Ok(Motion {
            position: number(d, 1259)?,
            acceleration: number(d, 1258)?,
            speed: number(d, 1263)?,
            torque: number(d, 1264)?,
        })
    }
    fn sync_ids(&self) -> Vec<u8> {
        let Some(selected) = &self.selected else {
            return vec![];
        };
        self.devices
            .iter()
            .filter(|d| {
                self.protocols.get(&d.id) == Some(&Protocol::ScServo)
                    && d.endian == selected.endian
                    && d.debug == selected.debug
            })
            .map(|d| d.id)
            .collect()
    }
    unsafe fn switch_page(&mut self, index: usize) {
        if index >= 3 || index == self.tab {
            return;
        }
        if let Err(error) = self.worker.commands.try_send(Command::Page(index)) {
            SendDlgItemMessageW(self.main, 1010, TCM_SETCURSEL, self.tab, 0);
            info(self.main, &error.to_string(), true);
            return;
        }
        self.stop_recording();
        self.sequence = None;
        self.testing = false;
        self.pending_motion = None;
        self.tab = index;
        for (i, &h) in self.pages.iter().enumerate() {
            ShowWindow(h, if i == index { SW_SHOW } else { SW_HIDE });
        }
        self.update_enabled();
    }
    unsafe fn command(&mut self, h: HWND, id: i32, notification: u16) -> Result<(), String> {
        if self.closing {
            return Ok(());
        }
        if h == self.main {
            match id {
                1174 if notification == CBN_DROPDOWN as u16 => {
                    let ports = protocol::ports();
                    SendDlgItemMessageW(h, id, CB_RESETCONTENT, 0, 0);
                    combo(h, id, &ports, 0);
                }
                1175 if notification == BN_CLICKED as u16 => {
                    if self.connected {
                        self.queue(Command::Close);
                    } else {
                        let port = get(h, 1174);
                        let baud =
                            u32::try_from(number(h, 1173)?).map_err(|_| "波特率必须为正数")?;
                        let parity = SendDlgItemMessageW(h, 1177, CB_GETCURSEL, 0, 0).max(0) as u8;
                        let timeout =
                            u64::try_from(number(h, 1298)?).map_err(|_| "超时必须为正数")?;
                        self.queue(Command::Open(worker::Connection {
                            port,
                            baud,
                            parity,
                            timeout,
                            protocol: Protocol::ScServo,
                            english: self.en,
                        }));
                    }
                }
                1176 if notification == BN_CLICKED as u16 => {
                    if !self.connected {
                        return Ok(());
                    }
                    if self.searching {
                        self.worker.cancel.store(true, Ordering::Relaxed);
                    } else {
                        self.clear_device();
                        self.devices.clear();
                        self.protocols.clear();
                        SendDlgItemMessageW(h, 1172, LVM_DELETEALLITEMS, 0, 0);
                        self.searching = true;
                        self.queue(Command::Scan(0, 253));
                    }
                }
                1180 if notification == CBN_SELCHANGE as u16 => {
                    let en = SendDlgItemMessageW(h, id, CB_GETCURSEL, 0, 0) == 1;
                    let value = wide(if en { "1" } else { "0" });
                    let status = RegSetKeyValueW(
                        HKEY_CURRENT_USER,
                        wide("Software\\FD").as_ptr(),
                        wide("Langu").as_ptr(),
                        REG_SZ,
                        value.as_ptr().cast(),
                        (value.len() * 2) as u32,
                    );
                    if status != 0 {
                        return Err(format!("Language setting could not be saved: {status}"));
                    }
                    info(
                        h,
                        &say(
                            self.en,
                            "语言将在下次启动生效。",
                            "Language takes effect after restart.",
                        ),
                        false,
                    );
                }
                _ => {}
            }
            return Ok(());
        }
        if h == self.pages[0] {
            if [1169, 1260, 1225, 1285, 1287].contains(&id)
                && (!self.connected || self.selected.is_none())
            {
                return Ok(());
            }
            match id {
                1222 | 1223 | 1224 if notification == BN_CLICKED as u16 => {
                    self.mode = match id {
                        1222 => WriteMode::Deferred,
                        1223 => WriteMode::Sync,
                        _ => WriteMode::Normal,
                    };
                    for r in [1222, 1223, 1224] {
                        check(h, r, r == id);
                    }
                    self.update_enabled();
                }
                1169 if notification == BN_CLICKED as u16 => {
                    let requested = !self.torque_state.unwrap_or(false);
                    self.show_torque_state(self.torque_state);
                    self.queue(Command::Torque(requested, self.mode, self.sync_ids()))
                }
                1260 if notification == BN_CLICKED as u16 => {
                    let motion = self.motion()?;
                    SendDlgItemMessageW(h, 1105, TBM_SETPOS, 1, motion.position as isize);
                    self.queue(Command::Move(motion, self.mode, self.sync_ids()))
                }
                1225 if notification == BN_CLICKED as u16 => self.queue(Command::Action),
                1285 | 1287 if notification == BN_CLICKED as u16 => {
                    if self.sequence.is_some() {
                        self.queue(Command::Stop);
                    } else {
                        let alternate = id == 1285;
                        let delay = number(h, if alternate { 1284 } else { 1294 })?;
                        if delay <= 0 {
                            return Err("延时必须大于0 / Delay must be positive".into());
                        }
                        let seq = Sequence {
                            motion: self.motion()?,
                            first: number(h, 1282)?,
                            last: number(h, 1283)?,
                            step: number(h, 1286)?,
                            delay_ms: delay as u64,
                            alternate,
                            mode: self.mode,
                            ids: self.sync_ids(),
                        };
                        self.sequence = Some(alternate);
                        self.queue(Command::Sequence(seq));
                    }
                    self.update_enabled();
                }
                1291 if notification == BN_CLICKED as u16 => {
                    if self.recorder.is_some() {
                        self.stop_recording();
                    } else {
                        let filename = get(h, 1292);
                        let seconds = number(h, 1290)?;
                        if seconds < 0 {
                            return Err("时间不能为负数".into());
                        }
                        self.recorder =
                            Some(Recording::open(std::path::Path::new(&filename), self.en)?);
                        self.record_limit = seconds as u64 * 20;
                        self.record_count = 0;
                        text(h, id, &say(self.en, "停止", "Stop"));
                        self.quiet(Command::Poll(true, 50));
                    }
                    self.update_enabled();
                }
                1293 if notification == BN_CLICKED as u16 => {
                    let filename = get(h, 1292);
                    if confirm(
                        self.main,
                        &format!(
                            "{}\n{}",
                            say(
                                self.en,
                                "清空这个采集文件？此操作不可撤销。",
                                "Empty this recording file? This cannot be undone."
                            ),
                            filename
                        ),
                    ) {
                        std::fs::write(filename, []).map_err(|e| e.to_string())?;
                        text(h, 1295, "0");
                    }
                }
                1288 | 1289 if notification == EN_CHANGE as u16 => {
                    invalidate(GetDlgItem(h, 1250));
                }
                _ if CURVES.contains(&id) && notification == BN_CLICKED as u16 => {
                    invalidate(GetDlgItem(h, 1250));
                }
                _ => {}
            }
        } else if h == self.pages[1] {
            if [1070, 1067, 1068, 1069, 1321, 1278].contains(&id)
                && (!self.connected || self.selected.is_none())
            {
                return Ok(());
            }
            match id {
                1070 if notification == BN_CLICKED as u16 => {
                    if let Some(path) = crate::file_dialog::parameter(h, true, self.protocol)? {
                        self.queue(Command::Export(path));
                    }
                }
                1067 if notification == BN_CLICKED as u16 => {
                    if let Some(path) = crate::file_dialog::parameter(h, false, self.protocol)? {
                        let bytes = std::fs::read(&path).map_err(|e| e.to_string())?;
                        let start = self
                            .selected
                            .as_ref()
                            .and_then(|d| d.profile.region_span("EPROM"))
                            .map(|s| s.0)
                            .unwrap_or(0);
                        let file = ParameterFile::decode(
                            path.extension().and_then(|s| s.to_str()).unwrap_or(""),
                            &bytes,
                            start,
                        )?;
                        if confirm(
                            self.main,
                            &format!(
                                "{}\n{}",
                                say(
                                    self.en,
                                    "载入参数到当前设备？",
                                    "Load parameters into this device?"
                                ),
                                path.display()
                            ),
                        ) {
                            self.queue(Command::Import(file));
                        }
                    }
                }
                1069 if notification == BN_CLICKED as u16 => self.queue(Command::OnlineParameters),
                1068 if notification == BN_CLICKED as u16 => {
                    if confirm(
                        self.main,
                        &say(
                            self.en,
                            "恢复参数可能改变ID和波特率，是否继续？",
                            "Restore parameters? This may change ID and baud rate.",
                        ),
                    ) {
                        self.queue(Command::Restore);
                    }
                }
                1321 if notification == BN_CLICKED as u16 => {
                    if confirm(
                        self.main,
                        &say(
                            self.en,
                            "确认当前位置为中位并校准？",
                            "Calibrate the current position as center?",
                        ),
                    ) {
                        self.queue(Command::Calibrate);
                    }
                }
                1278 if notification == BN_CLICKED as u16 => {
                    if let Some(address) = self.register {
                        let value = number(h, 1277)?;
                        if let Some(register) = self
                            .selected
                            .as_ref()
                            .and_then(|device| device.profile.register(address))
                        {
                            if let Some(message) =
                                action_messages::range_error(register, value, self.en)
                            {
                                action_info(h, &message);
                                return Ok(());
                            }
                        }
                        if let Some(device) = &self.selected {
                            let row = SendDlgItemMessageW(
                                self.main,
                                1172,
                                LVM_GETNEXTITEM,
                                usize::MAX,
                                LVNI_SELECTED as isize,
                            );
                            let selected_index = usize::try_from(row).ok();
                            if let Err(error) = crate::parameters::check_id_collision(
                                self.protocol,
                                device,
                                address,
                                value,
                                &self.devices,
                                selected_index,
                            ) {
                                action_completion(h, Action::Write, self.en, &Err(error));
                                return Ok(());
                            }
                        }
                        self.queue(Command::Write(address, value, self.allow_defaults));
                    }
                }
                _ => {}
            }
        } else if h == self.pages[2] {
            match id {
                1122 if notification == BN_CLICKED as u16 => {
                    if let Some(path) =
                        crate::file_dialog::firmware(h, self.hex_enabled.then_some(self.hex_mode))?
                    {
                        self.firmware = None;
                        self.firmware_name.clear();
                        text(h, 1266, "");
                        self.update_enabled();
                        let bytes = std::fs::read(&path).map_err(|e| e.to_string())?;
                        let image = FirmwareImage::decode(
                            path.extension().and_then(|s| s.to_str()).unwrap_or(""),
                            &bytes,
                            self.hex_mode,
                        )?;
                        self.firmware_name = path.display().to_string();
                        text(
                            h,
                            1266,
                            &format!(
                                "{}\r\n{:?} · {} bytes",
                                self.firmware_name,
                                image.mode,
                                image.data.len()
                            ),
                        );
                        self.firmware = Some(image);
                        self.update_enabled();
                    }
                }
                1123 if notification == BN_CLICKED as u16 => {
                    if self.uploading {
                        self.worker.cancel.store(true, Ordering::Relaxed);
                    } else if let Some(image) = self.firmware.clone() {
                        if confirm(
                            self.main,
                            &format!(
                                "{}\r\n{}",
                                self.firmware_name,
                                say(
                                    self.en,
                                    "确认固件适用于当前设备并开始升级？",
                                    "Confirm firmware matches this device and start upgrade?"
                                )
                            ),
                        ) {
                            self.queue(Command::Upload(image));
                        }
                    }
                }
                1124 if notification == BN_CLICKED as u16 => {
                    if self.selected.is_none() {
                        text(
                            h,
                            1266,
                            &say(self.en, "请选择舵机！", "Please select the servo!"),
                        );
                        return Ok(());
                    }
                    self.queue(Command::OnlineFirmware(String::new()))
                }
                1260 if notification == BN_CLICKED as u16 => {
                    if !self.connected || self.selected.is_none() {
                        return Ok(());
                    }
                    if self.testing && self.busy {
                        self.worker.cancel.store(true, Ordering::Relaxed);
                        self.testing = false;
                    } else {
                        self.testing = !self.testing;
                        self.queue(Command::Communication(self.testing));
                    }
                    text(
                        h,
                        id,
                        &say(
                            self.en,
                            if self.testing { "停止" } else { "测试" },
                            if self.testing { "Stop" } else { "Test" },
                        ),
                    );
                }
                1264 if notification == BN_CLICKED as u16 => self.queue(Command::ClearStatistics),
                _ => {}
            }
        }
        Ok(())
    }
    unsafe fn stop_recording(&mut self) {
        if let Some(r) = self.recorder.take() {
            text(self.pages[0], 1295, &r.rows.to_string());
        }
        text(self.pages[0], 1291, &say(self.en, "导出", "Export"));
    }
    unsafe fn select_register(&mut self, row: usize) {
        if let Some(d) = &self.selected {
            if let Some(r) = d.profile.registers.get(row) {
                self.register = Some(r.address);
                text(self.pages[1], 1280, &r.name);
                let persistent =
                    ["EPROM", "EPROM1", "DEFAULT", "INFO"].contains(&r.region.as_str());
                text(
                    self.pages[1],
                    1278,
                    &say(
                        self.en,
                        if persistent { "保存" } else { "设置" },
                        if persistent { "Save" } else { "Set" },
                    ),
                );
                text(
                    self.pages[1],
                    1277,
                    &self
                        .values
                        .get(&r.address)
                        .map(ToString::to_string)
                        .unwrap_or_default(),
                );
            }
        }
        self.update_enabled();
    }
    unsafe fn drain(&mut self) {
        if self.closing {
            if self.worker.finished.load(Ordering::Acquire) {
                self.worker.set_wakeup(None);
                KillTimer(self.main, TIMER);
                DestroyWindow(self.main);
            }
            return;
        }
        while let Ok(event) = self.worker.events.try_recv() {
            match event {
                Event::Opened => self.connected = true,
                Event::Closed => {
                    self.connected = false;
                    self.clear_device();
                    self.devices.clear();
                    self.protocols.clear();
                    SendDlgItemMessageW(self.main, 1172, LVM_DELETEALLITEMS, 0, 0);
                }
                Event::Found(p, d) => {
                    self.protocols.insert(d.id, p);
                    if let Some(index) = self.devices.iter().position(|existing| existing.id == d.id) {
                        list_cell(GetDlgItem(self.main, 1172), index, 1, &d.name);
                        self.devices[index] = d;
                    } else {
                        list_row(GetDlgItem(self.main, 1172), self.devices.len(), &[d.id.to_string(), d.name.clone()]);
                        self.devices.push(d);
                    }
                }
                Event::Device(p, d) => {
                    self.show_torque_state(None);
                    (*self.runtime).samples.borrow_mut().clear();
                    invalidate(GetDlgItem(self.pages[0], 1250));
                    self.stop_recording();
                    self.firmware = None;
                    self.firmware_name.clear();
                    text(self.pages[2], 1266, "");
                    self.protocol = p;
                    self.hex_mode = match p {
                        Protocol::ScServo => FirmwareMode::Bus,
                        Protocol::Pwm => FirmwareMode::Pwm,
                        Protocol::Modbus => FirmwareMode::Modbus,
                    };
                    self.register = None;
                    self.values.clear();
                    let max = 4095 / i32::from(d.debug.position_scale.max(1));
                    text(self.pages[0], 1259, &(max / 2).to_string());
                    SendDlgItemMessageW(self.pages[0], 1105, TBM_SETRANGEMAX, 0, max as isize);
                    SendDlgItemMessageW(self.pages[0], 1105, TBM_SETPOS, 1, (max / 2) as isize);
                    if p != Protocol::ScServo {
                        self.mode = WriteMode::Normal;
                        check(self.pages[0], 1224, true);
                        check(self.pages[0], 1222, false);
                        check(self.pages[0], 1223, false);
                    }
                    (*self.runtime)
                        .position_scale
                        .set(i32::from(d.debug.position_scale.max(1)));
                    self.protocols.insert(d.id, p);
                    if let Some(existing) = self.devices.iter_mut().find(|item| item.id == d.id) {
                        *existing = d.clone();
                    } else {
                        self.devices.push(d.clone());
                    }
                    let index = self.devices.iter().position(|item| item.id == d.id).unwrap();
                    let list = GetDlgItem(self.main, 1172);
                    if index >= SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) as usize {
                        list_row(list, index, &[d.id.to_string(), d.name.clone()]);
                    } else {
                        list_cell(list, index, 1, &d.name);
                    }
                    self.selected = Some(d);
                    let mut item: LVITEMW = zeroed();
                    item.state = LVIS_SELECTED | LVIS_FOCUSED;
                    item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
                    SendMessageW(list, LVM_SETITEMSTATE, index, &item as *const _ as isize);
                    self.render_parameters();
                }
                Event::TorqueState(state) => self.show_torque_state(state),
                Event::DeviceCleared => self.clear_device(),
                Event::IdChanged(old, _) => {
                    self.devices.retain(|d| d.id != old);
                    self.protocols.remove(&old);
                    self.render_devices();
                }
                Event::ConnectionSettings(baud, parity) => {
                    let rate = wide(&baud.to_string());
                    let index = SendDlgItemMessageW(
                        self.main,
                        1173,
                        CB_FINDSTRINGEXACT,
                        usize::MAX,
                        rate.as_ptr() as isize,
                    );
                    if index >= 0 {
                        SendDlgItemMessageW(self.main, 1173, CB_SETCURSEL, index as usize, 0);
                    }
                    SendDlgItemMessageW(self.main, 1177, CB_SETCURSEL, parity as usize, 0);
                }
                Event::ScanProgress(id) => {
                    let count = if id == 253 { 0 } else { u16::from(id) + 1 };
                    text(self.main, 1178, &if self.en { format!("Ping ID:{count} Servo...") } else { format!("正在查找 ID:{count} ...") });
                }
                Event::Feedback(f, _, _, _) => {
                    let d = self.pages[0];
                    for (id, index) in [
                        (1168, 0),
                        (1247, 1),
                        (1167, 2),
                        (1077, 3),
                        (1170, 4),
                        (1165, 5),
                        (1172, 7),
                    ] {
                        text(
                            d,
                            id,
                            &if f.values[index].is_finite() {
                                format!("{}", f.values[index] as i32)
                            } else {
                                "—".into()
                            },
                        );
                    }
                    text(
                        d,
                        1166,
                        &if f.values[6].is_finite() {
                            format!("{:.1} V", f.values[6])
                        } else {
                            "—".into()
                        },
                    );
                    text(d, 1173, &status_text(f.status, self.en, false));
                    let mut values = [
                        f.values[0],
                        f.values[1],
                        f.values[2],
                        f.values[3],
                        f.values[4],
                        f.values[5] * 10.,
                        f.values[6] * 10.,
                        f.goal_speed,
                    ];
                    if let Some(device) = &self.selected {
                        values[0] *= f64::from(device.debug.position_scale);
                        values[1] *= f64::from(device.debug.position_scale);
                        for i in [3, 7] {
                            values[i] =
                                (values[i] * f64::from(device.debug.speed_scale) / 10.).trunc();
                        }
                    }
                    for v in &mut values[2..] {
                        *v = 2000. + 2. * *v;
                    }
                    {
                        let mut samples = (*self.runtime).samples.borrow_mut();
                        samples.push(PlotSample { values });
                        if samples.len() > 20000 {
                            samples.drain(..1000);
                        }
                    }
                    invalidate(GetDlgItem(d, 1250));
                    if let Some(r) = &mut self.recorder {
                        if let Some(raw) = f.raw_csv {
                            if let Err(e) = r.append(raw) {
                                self.stop_recording();
                                info(self.main, &e, true);
                            } else {
                                self.record_count += 1;
                                text(d, 1295, &r.rows.to_string());
                                if self.record_limit != 0 && self.record_count >= self.record_limit
                                {
                                    self.stop_recording();
                                }
                            }
                        } else {
                            self.stop_recording();
                            info(
                                self.main,
                                "反馈字段不足，采集已停止 / Incomplete feedback; recording stopped",
                                true,
                            );
                        }
                    }
                }
                Event::ParameterStatus(status) => {
                    let value = status
                        .map(|status| status_text(status, self.en, true))
                        .unwrap_or_else(|| say(self.en, "通信超时", "Timeout"));
                    text(self.pages[1], 1031, &value);
                }
                Event::Parameters(values) => {
                    self.values = values.into_iter().collect();
                    self.update_parameter_values();
                }
                Event::FirmwareMessage(message) => {
                    text(self.pages[2], 1266, &message);
                }
                Event::Firmware(image, name, description) => {
                    text(self.pages[2], 1266, &description);
                    self.firmware = Some(image);
                    self.firmware_name = name;
                }
                Event::ParameterFile(file, name) => {
                    self.pending_import = Some((file, name));
                }
                Event::Progress(a, b) => {
                    let runtime = &*self.runtime;
                    if (runtime.progress_done.get(), runtime.progress_total.get()) != (a, b) {
                        runtime.progress_done.set(a);
                        runtime.progress_total.set(b);
                        invalidate(GetDlgItem(self.pages[2], 1121));
                    }
                }
                Event::CommunicationStats(stats, _, _) => {
                    let mut output = String::new();
                    for s in stats {
                        output.push_str(&format!(
                            "ID:{}  {:.0} us   {}:{}  {:.2} kb/s\r\n",
                            s.id,
                            s.last_us as f64,
                            say(self.en, "超时", "Timeout"),
                            s.failures,
                            s.kbps
                        ));
                    }
                    text(self.pages[2], 1263, &output);
                }
                Event::SequenceStopped => {
                    self.sequence = None;
                }
                Event::Notice(s) => {
                    if self.checking_catalogs {
                        self.catalog_messages.push(s.clone());
                    }
                    if self.tab == 1 {
                        text(self.pages[1], 1031, &s);
                    }
                    text(self.main, 1178, &s);
                }
                Event::Done(result) => {
                    self.busy = false;
                    self.moving = false;
                    self.uploading = false;
                    if self.searching {
                        self.searching = false;

                    }
                    if self.checking_catalogs {
                        self.checking_catalogs = false;
                        let report = self.catalog_messages.join("\r\n");
                        let root = language_path().parent().unwrap().to_path_buf();
                        let _ = std::fs::create_dir_all(&root);
                        let _ = std::fs::write(root.join("catalog-check.log"), &report);
                        if result.is_err() {
                            SetWindowTextW(self.main, wide("FT SCServo Debug V1.9.8.5").as_ptr());
                        }
                    }
                    let completed = std::mem::take(&mut self.completion_popup);
                    let online = std::mem::take(&mut self.online_popup);
                    let action = self.action_popup.take();
                    if let Some(action) = action {
                        action_completion(self.pages[action.page()], action, self.en, &result);
                    }
                    match result {
                        Ok(s) => {
                            if !s.is_empty() {
                                text(self.main, 1178, &s);
                            }
                            if action.is_none() && completed && !s.is_empty() {
                                if online {
                                    online_info(self.main, &s, self.en, false);
                                } else {
                                    info(self.main, &s, false);
                                }
                            }
                        }
                        Err(e) => {
                            self.sequence = None;
                            self.testing = false;
                            if action.is_none() {
                                if online {
                                    online_info(self.main, &e, self.en, true);
                                } else {
                                    info(self.main, &e, true);
                                }
                            }
                        }
                    }
                }
                Event::Error(e) => {
                    text(self.pages[0], 1173, &say(self.en, "通信超时", "Timeout"));
                    self.stop_recording();
                    info(self.main, &e, true);
                }
            }
        }
        if !self.busy {
            if let Some(id) = self.pending_scan_selection.take() {
                // A click can arrive after the last probe but before its Done event reaches the UI.
                if self.connected && !self.worker.cancel.load(Ordering::Relaxed)
                    && self.selected.as_ref().map(|d| d.id) != Some(id) {
                    self.queue(Command::Select(id));
                }
            }
        }
        if !self.busy {
            if let Some((file, name)) = self.pending_import.take() {
                if confirm(
                    self.main,
                    &format!(
                        "{name}\r\n{}",
                        say(
                            self.en,
                            "载入参数到当前设备？",
                            "Apply parameters to this device?"
                        )
                    ),
                ) {
                    self.queue(Command::Import(file));
                }
            }
        }
        if !self.busy && self.tab == 0 {
            if let Some(motion) = self.pending_motion.take() {
                if self.connected && self.selected.is_some() {
                    self.queue(Command::Move(motion, self.mode, self.sync_ids()));
                }
            }
        }
        self.update_enabled();
        if self.sequence.is_some() && !self.busy {
            if let Ok(m) = self.motion() {
                self.quiet(Command::SequenceUpdate(m, self.mode, self.sync_ids()));
            }
        }
    }
    unsafe fn render_devices(&self) {
        let list = GetDlgItem(self.main, 1172);
        SendMessageW(list, LVM_DELETEALLITEMS, 0, 0);
        for (i, d) in self.devices.iter().enumerate() {
            list_row(list, i, &[d.id.to_string(), d.name.clone()]);
            if self
                .selected
                .as_ref()
                .is_some_and(|selected| selected.id == d.id)
            {
                let mut item: LVITEMW = zeroed();
                item.state = LVIS_SELECTED | LVIS_FOCUSED;
                item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
                SendMessageW(list, LVM_SETITEMSTATE, i, &item as *const _ as isize);
            }
        }
    }
    unsafe fn render_parameters(&self) {
        let list = GetDlgItem(self.pages[1], 1276);
        SendMessageW(list, LVM_DELETEALLITEMS, 0, 0);
        if let Some(d) = &self.selected {
            for (i, r) in d.profile.registers.iter().enumerate() {
                list_row(
                    list,
                    i,
                    &[
                        r.address.to_string(),
                        r.name.clone(),
                        "—".into(),
                        r.region.clone(),
                        if r.writable() { say(self.en,"读写","RW") } else if r.default_only() { say(self.en,"默认","Default") } else { say(self.en,"只读","RO") },
                    ],
                );
            }
        }
    }
    unsafe fn update_parameter_values(&self) {
        if let Some(d) = &self.selected {
            for (i, r) in d.profile.registers.iter().enumerate() {
                list_cell(
                    GetDlgItem(self.pages[1], 1276),
                    i,
                    2,
                    &self
                        .values
                        .get(&r.address)
                        .map(ToString::to_string)
                        .unwrap_or_else(|| "—".into()),
                );
            }
        }
    }
}
unsafe fn list_columns(h: HWND, columns: &[(String, i32)]) {
    SetWindowLongPtrW(
        h,
        GWL_STYLE,
        (GetWindowLongPtrW(h, GWL_STYLE) & !3) | LVS_REPORT as isize,
    );
    SendMessageW(
        h,
        LVM_SETEXTENDEDLISTVIEWSTYLE,
        0,
        (LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES) as isize,
    );
    for (i, (name, width)) in columns.iter().enumerate() {
        let mut s = wide(name);
        let mut col: LVCOLUMNW = zeroed();
        col.mask = LVCF_TEXT | LVCF_WIDTH;
        col.pszText = s.as_mut_ptr();
        col.cx = *width;
        SendMessageW(h, LVM_INSERTCOLUMNW, i, &col as *const _ as isize);
    }
}
unsafe fn list_row(h: HWND, row: usize, cells: &[String]) {
    if cells.is_empty() {
        return;
    }
    let mut s = wide(&cells[0]);
    let mut item: LVITEMW = zeroed();
    item.mask = LVIF_TEXT;
    item.iItem = row as i32;
    item.pszText = s.as_mut_ptr();
    SendMessageW(h, LVM_INSERTITEMW, 0, &item as *const _ as isize);
    for (i, value) in cells.iter().enumerate().skip(1) {
        list_cell(h, row, i, value);
    }
}
unsafe fn list_cell(h: HWND, row: usize, col: usize, value: &str) {
    let mut s = wide(value);
    // One extra code unit distinguishes a longer current value with the same prefix.
    let mut current = vec![0u16; s.len() + 1];
    let mut item: LVITEMW = zeroed();
    item.iSubItem = col as i32;
    item.pszText = current.as_mut_ptr();
    item.cchTextMax = current.len() as i32;
    let length = SendMessageW(h, LVM_GETITEMTEXTW, row, &item as *const _ as isize) as usize;
    if length == s.len() - 1 && current[..length] == s[..length] {
        return;
    }
    item.pszText = s.as_mut_ptr();
    SendMessageW(h, LVM_SETITEMTEXTW, row, &item as *const _ as isize);
}
unsafe extern "system" fn plot_proc(h: HWND, msg: u32, w: WPARAM, l: LPARAM) -> LRESULT {
    let ptr = GetWindowLongPtrW(h, GWLP_USERDATA) as *const Runtime;
    if ptr.is_null() {
        return DefWindowProcW(h, msg, w, l);
    }
    let runtime = &*ptr;
    if msg == WM_PAINT {
        let mut ps: PAINTSTRUCT = zeroed();
        let dc = BeginPaint(h, &mut ps);
        let mut r: RECT = zeroed();
        GetClientRect(h, &mut r);
        let d = runtime.debug.get();
        let curves = CURVES.map(|id| checked(d, id));
        let offset = SendDlgItemMessageW(d, 1262, TBM_GETPOS, 0, 0).max(0) as usize;
        let scale = SendDlgItemMessageW(d, 1261, TBM_GETPOS, 0, 0).max(0) as usize;
        native_plot::draw_with_position_scale(
            dc,
            r,
            &runtime.samples.borrow(),
            &curves,
            offset,
            scale,
            number(d, 1288).unwrap_or(0),
            number(d, 1289).unwrap_or(0),
            runtime.position_scale.get(),
        );
        EndPaint(h, &ps);
        return 0;
    }
    if msg == WM_ERASEBKGND {
        return 1;
    }
    CallWindowProcW(
        Some(std::mem::transmute::<
            isize,
            unsafe extern "system" fn(HWND, u32, WPARAM, LPARAM) -> LRESULT,
        >(runtime.plot_original.get())),
        h,
        msg,
        w,
        l,
    )
}
unsafe extern "system" fn progress_proc(h: HWND, msg: u32, w: WPARAM, l: LPARAM) -> LRESULT {
    let ptr = GetWindowLongPtrW(h, GWLP_USERDATA) as *const Runtime;
    if ptr.is_null() {
        return DefWindowProcW(h, msg, w, l);
    }
    let runtime = &*ptr;
    if msg == WM_PAINT {
        let mut ps: PAINTSTRUCT = zeroed();
        let dc = BeginPaint(h, &mut ps);
        let mut rect: RECT = zeroed();
        GetClientRect(h, &mut rect);
        native_progress::draw(
            dc,
            rect,
            runtime.progress_done.get(),
            runtime.progress_total.get(),
        );
        EndPaint(h, &ps);
        return 0;
    }
    if msg == WM_ERASEBKGND {
        return 1;
    }
    CallWindowProcW(
        Some(std::mem::transmute::<
            isize,
            unsafe extern "system" fn(HWND, u32, WPARAM, LPARAM) -> LRESULT,
        >(runtime.progress_original.get())),
        h,
        msg,
        w,
        l,
    )
}
unsafe extern "system" fn dialog_proc(h: HWND, msg: u32, w: WPARAM, l: LPARAM) -> isize {
    if msg == WM_INITDIALOG {
        SetWindowLongPtrW(h, GWLP_USERDATA, l);
        return 1;
    }
    let ptr = GetWindowLongPtrW(h, GWLP_USERDATA) as *const Runtime;
    if ptr.is_null() {
        return 0;
    }
    let runtime = &*ptr;
    if msg == WM_DESTROY && h == runtime.main.get() {
        PostQuitMessage(0);
        return 1;
    }
    if msg == WM_CTLCOLORSTATIC {
        if h == runtime.debug.get()
            && [1165, 1166, 1167, 1168, 1077, 1170, 1247, 1172].contains(&GetDlgCtrlID(l as HWND))
        {
            SetTextColor(w as HDC, 0x00800000);
            SetBkMode(w as HDC, TRANSPARENT as i32);
            return GetSysColorBrush(COLOR_BTNFACE) as isize;
        }
        return 0;
    }
    if !matches!(
        msg,
        WM_COMMAND | WM_NOTIFY | WM_HSCROLL | WM_VSCROLL | WM_TIMER | WM_CLOSE | WORKER_READY
    ) {
        return 0;
    }
    // Native SendMessage and modal dialogs can reenter this callback. Never alias Native.
    let Ok(mut guard) = runtime.app.try_borrow_mut() else {
        return 0;
    };
    let app = &mut *guard;
    match msg {
        WM_COMMAND => {
            let id = (w & 0xffff) as i32;
            let code = ((w >> 16) & 0xffff) as u16;
            if id == IDCANCEL {
                return 1;
            }
            if let Err(e) = app.command(h, id, code) {
                info(app.main, &e, true);
            }
            1
        }
        WM_NOTIFY => {
            let header = &*(l as *const NMHDR);
            if h == app.main && header.idFrom == 1010 && header.code == TCN_SELCHANGE {
                let index = SendDlgItemMessageW(h, 1010, TCM_GETCURSEL, 0, 0);
                app.switch_page(index as usize);
            } else if h == app.main && header.idFrom == 1172 && header.code == NM_CLICK {
                let n = &*(l as *const NMLISTVIEW);
                app.select_device_row(n.iItem);
            } else if h == app.pages[1] && header.idFrom == 1276 && header.code == NM_DBLCLK {
                let n = &*(l as *const NMLISTVIEW);
                if n.iItem >= 0 {
                    app.select_register(n.iItem as usize);
                    let editor = GetDlgItem(h, 1277);
                    if IsWindowEnabled(editor) != 0 {
                        SetFocus(editor);
                        SendMessageW(editor, EM_SETSEL, 0, -1);
                    }
                }
            } else if header.code == LVN_ITEMCHANGED {
                let n = &*(l as *const NMLISTVIEW);
                if n.uNewState & LVIS_SELECTED != 0
                    && n.uOldState & LVIS_SELECTED == 0
                    && n.iItem >= 0
                {
                    if h == app.main && header.idFrom == 1172 {
                        app.select_device_row(n.iItem);
                    } else if h == app.pages[1] && header.idFrom == 1276 {
                        app.select_register(n.iItem as usize);
                    }
                }
            }
            0
        }
        WM_HSCROLL | WM_VSCROLL => {
            if h == app.pages[0] && !l.eq(&0) {
                let id = GetDlgCtrlID(l as HWND);
                if id == 1105 {
                    let value = SendMessageW(l as HWND, TBM_GETPOS, 0, 0);
                    text(h, 1259, &value.to_string());
                    if app.connected && app.selected.is_some() {
                        if let Ok(m) = app.motion() {
                            if app.busy && app.moving {
                                app.pending_motion = Some(m);
                            } else if !app.busy {
                                app.queue(Command::Move(m, app.mode, app.sync_ids()));
                            }
                        }
                    }
                } else {
                    invalidate(GetDlgItem(h, 1250));
                }
            }
            1
        }
        WM_TIMER | WORKER_READY if h == app.main => {
            app.drain();
            1
        }
        WM_CLOSE if h == app.main => {
            if app.busy
                && !confirm(
                    h,
                    &say(
                        app.en,
                        "操作仍在进行。取消并关闭？",
                        "An operation is running. Cancel and close?",
                    ),
                )
            {
                return 1;
            }
            if app.closing {
                return 1;
            }
            app.closing = true;
            app.worker.cancel.store(true, Ordering::Relaxed);
            app.worker.shutdown.store(true, Ordering::Release);
            let _ = app.worker.commands.try_send(Command::Shutdown);
            app.stop_recording();
            for id in [1010, 1172, 1173, 1174, 1175, 1176, 1177, 1180, 1298] {
                enabled(h, id, false);
            }
            text(
                h,
                1178,
                &say(
                    app.en,
                    "等待当前操作安全结束…",
                    "Waiting for the current operation to finish…",
                ),
            );
            1
        }
        _ => 0,
    }
}
unsafe fn keyboard(app: &mut Native, msg: &MSG) -> bool {
    if app.closing || msg.message != WM_KEYDOWN {
        return false;
    }
    let ctrl = GetKeyState(VK_CONTROL as i32) < 0;
    let shift = GetKeyState(VK_SHIFT as i32) < 0;
    let key = msg.wParam as u16;
    if ctrl && key == b'N' as u16 {
        app.queue(Command::ConfigSource(Source::Local));
        return true;
    }
    if ctrl && key == b'M' as u16 {
        if let Ok(path) = std::env::current_dir() {
            app.queue(Command::ImportCatalog(path));
        }
        return true;
    }
    if app.tab == 0 && ctrl && key == b'S' as u16 {
        app.hidden_curves = true;
        for id in [1257, 1267] {
            ShowWindow(GetDlgItem(app.pages[0], id), SW_SHOW);
        }
        return true;
    }
    if app.tab == 1 && ctrl && key == b'D' as u16 {
        app.allow_defaults = !app.allow_defaults;
        app.update_enabled();
        return true;
    }
    if app.tab == 1 && ctrl && key == b'B' as u16 {
        if app.connected && app.selected.is_some() {
            app.queue(Command::Backup);
        }
        return true;
    }
    if key == VK_RETURN && !shift {
        let id = if app.tab == 0 {
            1260
        } else if app.tab == 1 {
            1278
        } else {
            return false;
        };
        if IsWindowEnabled(GetDlgItem(app.pages[app.tab], id)) != 0 {
            if let Err(e) = app.command(app.pages[app.tab], id, BN_CLICKED as u16) {
                info(app.main, &e, true);
            }
            return true;
        }
    }
    if app.tab == 2 && !ctrl {
        match key {
            66 => {
                app.hex_mode = FirmwareMode::Bus;
                app.hex_enabled = true;
            }
            82 => {
                app.hex_mode = FirmwareMode::Pwm;
                app.hex_enabled = true;
            }
            77 => {
                app.hex_mode = FirmwareMode::Modbus;
                app.hex_enabled = true;
            }
            84 | 85 | 89 => {
                let mut class = [0u16; 32];
                GetClassNameW(msg.hwnd, class.as_mut_ptr(), 32);
                if String::from_utf16_lossy(&class).starts_with("Edit") {
                    return false;
                }
                if app.selected.is_none() {
                    text(
                        app.pages[2],
                        1266,
                        &say(app.en, "请选择舵机！", "Please select the servo!"),
                    );
                    return true;
                }
                app.queue(Command::OnlineFirmware(
                    (key as u8 as char).to_ascii_lowercase().to_string(),
                ));
            }
            _ => return false,
        }
        return true;
    }
    false
}
pub fn show_startup_error(error: &str) {
    unsafe {
        info(null_mut(), error, true);
    }
}
/// Explicit read-only diagnostic of this executable's own hidden controls and serial worker.
pub fn scan_check(port: &str, baud: u32, output: &str, english: bool) -> Result<(), String> {
    use std::io::Write;
    use std::time::{Duration, Instant};
    let mut report = std::fs::OpenOptions::new().write(true).create_new(true).open(output).map_err(|e| e.to_string())?;
    unsafe {
        SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_SYSTEM_AWARE);
        let ic = INITCOMMONCONTROLSEX { dwSize: size_of::<INITCOMMONCONTROLSEX>() as u32, dwICC: ICC_WIN95_CLASSES };
        InitCommonControlsEx(&ic);
        let runtime = Runtime::new();
        let ptr = &*runtime as *const Runtime;
        { let mut app = runtime.app.borrow_mut(); app.runtime = ptr; app.en = english; }
        DIAGNOSTIC_ERRORS.with(|errors| *errors.borrow_mut() = Some(vec![]));
        let mut result = serde_json::json!({"kind":"packaged own hidden controls + real serial scan", "desktop_verified":false, "baud":baud, "parity":"NONE", "timeout_ms":25});
        let checked = (|| -> Result<(), String> {
            let hwnd = dialog(130, english, null_mut(), ptr as isize);
            if hwnd.is_null() { return Err(format!("Dialog creation failed: {}", GetLastError())); }
            runtime.main.set(hwnd);
            { let mut app = runtime.app.borrow_mut(); app.main = hwnd; app.init()?; }
            ShowWindow(hwnd, SW_HIDE);
            let wait_idle = || -> Result<(), String> {
                let until = Instant::now() + Duration::from_secs(60);
                loop {
                    let mut msg: MSG = zeroed();
                    while PeekMessageW(&mut msg, null_mut(), 0, 0, PM_REMOVE) != 0 { TranslateMessage(&msg); DispatchMessageW(&msg); }
                    if !runtime.app.borrow().busy { break; }
                    if Instant::now() >= until { return Err("Scan UI stayed busy for 60 seconds".into()); }
                    std::thread::sleep(Duration::from_millis(1));
                }
                if DIAGNOSTIC_ERRORS.with(|e| e.borrow().as_ref().is_some_and(|x| !x.is_empty())) { return Err("Native callback reported an error".into()); }
                Ok(())
            };
            result["default_port"] = get(hwnd, 1174).into();
            if !port.eq_ignore_ascii_case("AUTO") {
                let selected = wide(port);
                let index = SendDlgItemMessageW(hwnd,1174,CB_FINDSTRINGEXACT,usize::MAX,selected.as_ptr() as isize);
                if index < 0 { return Err("Requested port is not in the current list".into()); }
                SendDlgItemMessageW(hwnd,1174,CB_SETCURSEL,index as usize,0);
            }
            if get(hwnd, 1174).is_empty() { return Err("No automatic serial port selection".into()); }
            result["port"] = get(hwnd, 1174).into();
            let rate = wide(&baud.to_string());
            let index = SendDlgItemMessageW(hwnd, 1173, CB_FINDSTRINGEXACT, usize::MAX, rate.as_ptr() as isize);
            if index < 0 { return Err("Unsupported baud rate".into()); }
            SendDlgItemMessageW(hwnd, 1173, CB_SETCURSEL, index as usize, 0);
            result["control_settings"] = serde_json::json!({"1174":get(hwnd,1174), "1173":get(hwnd,1173), "1177":get(hwnd,1177), "1298":get(hwnd,1298)});
            if get(hwnd,1173) != baud.to_string() { return Err("Baud combo selection failed".into()); }
            runtime.app.borrow_mut().command(hwnd, 1175, 0)?; wait_idle()?;
            if !runtime.app.borrow().connected { return Err("Serial port did not open".into()); }
            let started = Instant::now();
            runtime.app.borrow_mut().command(hwnd, 1176, 0)?;
            let list = GetDlgItem(hwnd, 1172);
            result["search_list_enabled"] = (IsWindowEnabled(list) != 0).into();
            wait_idle()?;
            result["scan_seconds"] = started.elapsed().as_secs_f64().into();
            result["status"] = get(hwnd, 1178).into();
            result["search_button"] = get(hwnd, 1176).into();
            let expected: Vec<Vec<String>> = runtime.app.borrow().devices.iter().map(|d| vec![d.id.to_string(), d.name.clone()]).collect();
            let mut rows = vec![];
            for index in 0..SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) {
                let mut cells = vec![];
                for col in 0..2 {
                    let mut buffer = [0u16; 256];
                    let mut item: LVITEMW = zeroed(); item.iSubItem = col; item.pszText = buffer.as_mut_ptr(); item.cchTextMax = 256;
                    let length = SendMessageW(list, LVM_GETITEMTEXTW, index as usize, &mut item as *mut _ as isize).max(0) as usize;
                    cells.push(String::from_utf16_lossy(&buffer[..length.min(255)]));
                }
                rows.push(cells);
            }
            result["native_rows"] = serde_json::json!(rows);
            if rows != expected || runtime.app.borrow().selected.is_some() || get(hwnd,1178) != say(english,"停止","Stop") || IsWindowEnabled(list)==0 { return Err("Search state differs from expected original behavior".into()); }
            if !rows.is_empty() {
                runtime.app.borrow_mut().select_device_row(0); wait_idle()?;
                result["selected_id"] = runtime.app.borrow().selected.as_ref().map(|d| d.id).into();
                result["selected_status"] = get(hwnd,1178).into();
                if runtime.app.borrow().selected.is_none() { return Err("Device selection failed".into()); }
            }
            Ok(())
        })();
        {
            let app = runtime.app.borrow();
            app.worker.cancel.store(true, Ordering::Relaxed);
            app.worker.shutdown.store(true, Ordering::Release);
        }
        let until = Instant::now() + Duration::from_secs(5);
        while !runtime.app.borrow().worker.finished.load(Ordering::Acquire) && Instant::now() < until { std::thread::sleep(Duration::from_millis(5)); }
        let stopped = runtime.app.borrow().worker.finished.load(Ordering::Acquire);
        runtime.app.borrow().worker.set_wakeup(None);
        let hwnd = runtime.main.get();
        if !hwnd.is_null() { KillTimer(hwnd, TIMER); DestroyWindow(hwnd); }
        let errors = DIAGNOSTIC_ERRORS.with(|errors| errors.borrow_mut().take().unwrap_or_default());
        result["worker_stopped"] = stopped.into(); result["errors"] = serde_json::json!(errors);
        result["success"] = (checked.is_ok() && stopped && errors.is_empty()).into();
        if let Err(e) = &checked { result["error"] = e.clone().into(); }
        report.write_all(&serde_json::to_vec_pretty(&result).map_err(|e| e.to_string())?).map_err(|e| e.to_string())?;
        checked?;
        if !stopped || !errors.is_empty() { return Err("Scan diagnostic failed; see report".into()); }
        Ok(())
    }
}
pub fn run() -> Result<(), String> {
    unsafe {
        SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_SYSTEM_AWARE);
        let ic = INITCOMMONCONTROLSEX {
            dwSize: size_of::<INITCOMMONCONTROLSEX>() as u32,
            dwICC: ICC_WIN95_CLASSES,
        };
        InitCommonControlsEx(&ic);
        let runtime = Runtime::new();
        let ptr = &*runtime as *const Runtime;
        runtime.app.borrow_mut().runtime = ptr;
        {
            let args: Vec<String> = std::env::args().collect();
            if let Some(language) = args
                .windows(2)
                .find(|v| v[0] == "--language")
                .map(|v| v[1].as_str())
            {
                runtime.app.borrow_mut().en = language == "en";
            }
        }
        let english = runtime.app.borrow().en;
        let hwnd = dialog(130, english, null_mut(), ptr as isize);
        if hwnd.is_null() {
            return Err(format!("Main dialog creation failed: {}", GetLastError()));
        }
        runtime.main.set(hwnd);
        {
            let mut app = runtime.app.borrow_mut();
            app.main = hwnd;
            if let Err(error) = app.init() {
                app.worker.set_wakeup(None);
                DestroyWindow(hwnd);
                return Err(error);
            }
        }
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
        if !std::env::args().any(|arg| arg == "--offline") {
            runtime
                .app
                .borrow_mut()
                .queue(Command::UpdateCatalog(english));
        } else {
            SetWindowTextW(hwnd, wide("FT SCServo Debug V1.9.8.5").as_ptr());
        }
        let mut msg: MSG = zeroed();
        loop {
            let r = GetMessageW(&mut msg, null_mut(), 0, 0);
            if r == 0 {
                break;
            }
            if r < 0 {
                return Err(format!("Message loop failed: {}", GetLastError()));
            }
            let handled = {
                let mut app = runtime.app.borrow_mut();
                keyboard(&mut app, &msg)
            };
            if handled {
                continue;
            }
            let page = {
                let app = runtime.app.borrow();
                app.pages[app.tab]
            };
            if IsDialogMessageW(page, &msg) == 0 && IsDialogMessageW(hwnd, &msg) == 0 {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        Ok(())
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::sync::{atomic::AtomicBool, mpsc, Arc};
    struct ControlMessages {
        original: isize,
        class: String,
        counts: [usize; 6],
        paints: [usize; 3],
    }
    thread_local! {
        static CONTROL_MESSAGES: RefCell<BTreeMap<usize, ControlMessages>> = RefCell::new(BTreeMap::new());
    }
    unsafe extern "system" fn observe_control(
        h: HWND,
        message: u32,
        w: WPARAM,
        l: LPARAM,
    ) -> LRESULT {
        let original = CONTROL_MESSAGES.with(|controls| {
            let mut controls = controls.borrow_mut();
            let control = controls.get_mut(&(h as usize)).unwrap();
            if message == WM_PAINT { control.paints[0] += 1; }
            if message == WM_ERASEBKGND { control.paints[1] += 1; }
            if message == WM_TIMER { control.paints[2] += 1; }
            if message == WM_SETTEXT {
                control.counts[0] += 1;
            }
            if message == WM_ENABLE {
                control.counts[1] += 1;
            }
            if control.class == "Button" && message == BM_SETCHECK {
                control.counts[2] += 1;
            }
            if control.class == "msctls_trackbar32"
                && [TBM_SETPOS, TBM_SETRANGE, TBM_SETRANGEMIN, TBM_SETRANGEMAX].contains(&message)
            {
                control.counts[3] += 1;
            }
            if control.class == "SysListView32" {
                if message == LVM_SETITEMTEXTW {
                    control.counts[4] += 1;
                }
                if message == LVM_DELETEALLITEMS {
                    control.counts[5] += 1;
                }
            }
            control.original
        });
        CallWindowProcW(
            Some(std::mem::transmute::<
                isize,
                unsafe extern "system" fn(HWND, u32, WPARAM, LPARAM) -> LRESULT,
            >(original)),
            h,
            message,
            w,
            l,
        )
    }
    unsafe fn observe(h: HWND) -> isize {
        let mut class = [0u16; 64];
        let length = GetClassNameW(h, class.as_mut_ptr(), class.len() as i32);
        let original = SetWindowLongPtrW(h, GWLP_WNDPROC, observe_control as *const () as isize);
        assert_ne!(original, 0);
        CONTROL_MESSAGES.with(|controls| {
            controls.borrow_mut().insert(
                h as usize,
                ControlMessages {
                    original,
                    class: String::from_utf16_lossy(&class[..length as usize]),
                    counts: [0; 6],
                    paints: [0; 3],
                },
            );
        });
        original
    }
    fn detailed_counts() -> [usize; 6] {
        CONTROL_MESSAGES.with(|controls| {
            let mut counts = [0; 6];
            for control in controls.borrow().values() {
                for (sum, value) in counts.iter_mut().zip(control.counts) {
                    *sum += value;
                }
            }
            counts
        })
    }
    fn reset_counts() {
        CONTROL_MESSAGES.with(|controls| {
            for control in controls.borrow_mut().values_mut() {
                control.counts = [0; 6];
            }
        });
    }
    unsafe fn stop_observing() {
        let controls =
            CONTROL_MESSAGES.with(|controls| std::mem::take(&mut *controls.borrow_mut()));
        for (control, state) in controls {
            SetWindowLongPtrW(control as HWND, GWLP_WNDPROC, state.original);
        }
    }
    fn message_counts() -> (usize, usize) {
        let counts = detailed_counts();
        (counts[0], counts[1])
    }
    struct HiddenUi {
        runtime: Box<Runtime>,
        events: mpsc::Sender<Event>,
        requests: mpsc::Receiver<Command>,
    }
    impl HiddenUi {
        unsafe fn new() -> Self { Self::new_language(true) }
        unsafe fn new_language(english: bool) -> Self {
            let ic = INITCOMMONCONTROLSEX {
                dwSize: size_of::<INITCOMMONCONTROLSEX>() as u32,
                dwICC: ICC_WIN95_CLASSES,
            };
            assert_ne!(InitCommonControlsEx(&ic), 0);
            let runtime = Runtime::new();
            let ptr = &*runtime as *const Runtime;
            let (commands, requests) = mpsc::sync_channel(16);
            let (events, receiver) = mpsc::channel();
            {
                let mut app = runtime.app.borrow_mut();
                app.worker.shutdown.store(true, Ordering::Release);
                app.worker = worker::Worker {
                    commands,
                    events: receiver,
                    cancel: Arc::new(AtomicBool::new(false)),
                    shutdown: Arc::new(AtomicBool::new(false)),
                    finished: Arc::new(AtomicBool::new(false)),
                    wakeup: Arc::new(std::sync::Mutex::new(None)),
                    scan_selection: Arc::new(std::sync::Mutex::new(None)),
                };
                app.runtime = ptr;
                app.en = english;
            }
            let hwnd = dialog(130, english, null_mut(), ptr as isize);
            assert!(!hwnd.is_null());
            runtime.main.set(hwnd);
            ShowWindow(hwnd, SW_HIDE);
            {
                let mut app = runtime.app.borrow_mut();
                app.main = hwnd;
                app.init().unwrap();
                for parent in [hwnd, app.pages[0], app.pages[1], app.pages[2]] {
                    let mut child = GetWindow(parent, GW_CHILD);
                    while !child.is_null() {
                        observe(child);
                        child = GetWindow(child, GW_HWNDNEXT);
                    }
                }
            }
            Self {
                runtime,
                events,
                requests,
            }
        }
        unsafe fn timer(&self) {
            SendMessageW(self.runtime.main.get(), WM_TIMER, TIMER, 0);
        }
        unsafe fn event(&self, event: Event) {
            self.events.send(event).unwrap();
            SendMessageW(self.runtime.main.get(), WORKER_READY, 0, 0);
        }
    }
    impl Drop for HiddenUi {
        fn drop(&mut self) {
            unsafe {
                stop_observing();
                let hwnd = self.runtime.main.get();
                self.runtime.app.borrow().worker.set_wakeup(None);
                KillTimer(hwnd, TIMER);
                DestroyWindow(hwnd);
                let mut msg: MSG = zeroed();
                while PeekMessageW(&mut msg, null_mut(), 0, 0, PM_REMOVE) != 0 {}
            }
        }
    }
    #[test]
    fn torque_checkbox_waits_for_readback_and_clears_with_device() {
        unsafe {
            let ui = HiddenUi::new();
            ui.runtime.app.borrow_mut().connected = true;
            ui.event(Event::Device(Protocol::ScServo, test_device()));
            let page = ui.runtime.app.borrow().pages[0];
            assert_eq!(SendDlgItemMessageW(page, 1169, BM_GETCHECK, 0, 0), 2);
            ui.event(Event::TorqueState(Some(true)));
            // Simulate the native button's automatic state change before BN_CLICKED.
            SendDlgItemMessageW(page, 1169, BM_SETCHECK, 2, 0);
            ui.runtime.app.borrow_mut().command(page, 1169, BN_CLICKED as u16).unwrap();
            assert!(matches!(ui.requests.try_recv().unwrap(), Command::Torque(false, WriteMode::Normal, _)));
            assert_eq!(SendDlgItemMessageW(page, 1169, BM_GETCHECK, 0, 0), 1);
            ui.event(Event::TorqueState(None));
            assert_eq!(SendDlgItemMessageW(page, 1169, BM_GETCHECK, 0, 0), 2);
            ui.event(Event::TorqueState(Some(false)));
            assert_eq!(SendDlgItemMessageW(page, 1169, BM_GETCHECK, 0, 0), 0);
            ui.event(Event::DeviceCleared);
            assert_eq!(SendDlgItemMessageW(page, 1169, BM_GETCHECK, 0, 0), 2);
            assert!(ui.runtime.samples.borrow().is_empty());
        }
    }
    #[test]
    fn search_list_and_status_match_original() {
        unsafe {
            for english in [false, true] {
                let ui = HiddenUi::new();
                let hwnd = ui.runtime.main.get();
                {
                    let mut app = ui.runtime.app.borrow_mut();
                    app.en = english;
                    app.connected = true;
                    assert_eq!(get(hwnd, 1178), "");
                    app.command(hwnd, 1176, 0).unwrap();
                }
                assert!(matches!(ui.requests.try_recv().unwrap(), Command::Scan(0, 253)));
                let list = GetDlgItem(hwnd, 1172);
                assert_ne!(IsWindowEnabled(list), 0);
                for (actual, count) in [(253, 0), (0, 1), (252, 253)] {
                    ui.event(Event::ScanProgress(actual));
                    assert_eq!(get(hwnd, 1178), if english { format!("Ping ID:{count} Servo...") } else { format!("正在查找 ID:{count} ...") });
                }
                let mut d = test_device(); d.id = 9;
                ui.event(Event::Found(Protocol::ScServo, d.clone()));
                assert!(ui.runtime.app.borrow().selected.is_none());
                reset_counts();
                let mut click: NMLISTVIEW = zeroed();
                click.hdr.hwndFrom = list; click.hdr.idFrom = 1172; click.hdr.code = NM_CLICK; click.iItem = 0;
                SendMessageW(hwnd, WM_NOTIFY, 1172, &click as *const _ as isize);
                assert_eq!(get(hwnd, 1178), say(english, "选中ID:9", "Select ID:9"));
                ui.event(Event::Device(Protocol::ScServo, d.clone()));
                CONTROL_MESSAGES.with(|controls| assert_eq!(controls.borrow()[&(list as usize)].counts[5], 0));
                let mut second = d.clone(); second.id = 10;
                ui.event(Event::Found(Protocol::ScServo, second));
                assert_eq!(SendMessageW(list, LVM_GETITEMCOUNT, 0, 0), 2);
                assert_eq!(SendMessageW(list, LVM_GETITEMSTATE, 0, LVIS_SELECTED as isize), LVIS_SELECTED as isize);
                ui.event(Event::Done(Ok(say(english, "停止", "Stop"))));
                assert_eq!(get(hwnd, 1178), say(english, "停止", "Stop"));
                assert_eq!(get(hwnd, 1176), say(english, "搜索", "Search"));
                assert!(!ui.runtime.app.borrow().busy);
                SendMessageW(hwnd, WM_NOTIFY, 1172, &click as *const _ as isize);
                assert!(matches!(ui.requests.try_recv().unwrap(), Command::Select(9)));
                assert_eq!(get(hwnd, 1178), say(english, "选中ID:9", "Select ID:9"));
            }
        }
    }
    #[test]
    fn last_scan_click_is_not_lost_before_done() {
        unsafe {
            let ui = HiddenUi::new();
            let mut d = test_device(); d.id = 9;
            { let mut app = ui.runtime.app.borrow_mut(); app.connected = true; app.searching = true; app.busy = true; }
            ui.event(Event::Found(Protocol::ScServo, d));
            ui.runtime.app.borrow_mut().select_device_row(0);
            ui.event(Event::Done(Ok("Stop".into())));
            assert!(matches!(ui.requests.try_recv().unwrap(), Command::Select(9)));
            assert!(ui.runtime.app.borrow().busy);
            assert!(ui.runtime.app.borrow().pending_scan_selection.is_none());
        }
    }
    #[test]
    #[ignore = "Creates its own briefly visible UI; never opens hardware"]
    fn visible_paint_settles_on_all_pages() {
        unsafe {
            let mut reports = vec![];
            for english in [false,true] {
                let ui = HiddenUi::new_language(english);
                let hwnd = ui.runtime.main.get();
                let pages = ui.runtime.app.borrow().pages;
                observe(hwnd);
                for page in pages { observe(page); }
                let list = GetDlgItem(hwnd,1172);
                let header = SendMessageW(list,LVM_GETHEADER,0,0) as HWND;
                observe(header);
                assert_eq!(GetWindowLongPtrW(hwnd,GWL_EXSTYLE) & WS_EX_COMPOSITED as isize,0);
                ShowWindow(hwnd,SW_SHOWNOACTIVATE);
                let pump = |milliseconds: u64| {
                    let until = std::time::Instant::now() + std::time::Duration::from_millis(milliseconds);
                    let mut msg: MSG = zeroed();
                    while std::time::Instant::now() < until {
                        if PeekMessageW(&mut msg,null_mut(),0,0,PM_REMOVE) != 0 {
                            let page = {let app = ui.runtime.app.borrow();app.pages[app.tab]};
                            if IsDialogMessageW(page,&msg)==0 && IsDialogMessageW(hwnd,&msg)==0 { TranslateMessage(&msg); DispatchMessageW(&msg); }
                        } else { std::thread::sleep(std::time::Duration::from_millis(1)); }
                    }
                };
                for tab in [0,1,2,0] {
                    ui.runtime.app.borrow_mut().switch_page(tab);
                    while ui.requests.try_recv().is_ok() {}
                    // Exercise real background/child paint paths after a page change.
                    RedrawWindow(hwnd,null(),null_mut(),RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_ERASE);
                    pump(300);
                    CONTROL_MESSAGES.with(|controls| for control in controls.borrow_mut().values_mut() {control.paints=[0;3];});
                    pump(500);
                    let entries = CONTROL_MESSAGES.with(|controls| controls.borrow().iter().map(|(h,c)| serde_json::json!({"id":GetDlgCtrlID(*h as HWND),"class":c.class,"paints":c.paints,"update_pending":GetUpdateRect(*h as HWND,null_mut(),0)!=0})).collect::<Vec<_>>());
                    // Focus/default-button animation is allowed; full-window/list repaint loops are not.
                    CONTROL_MESSAGES.with(|controls| {
                        let controls = controls.borrow();
                        for target in [hwnd,pages[tab],list,header] {
                            let counts = controls[&(target as usize)].paints;
                            assert!(counts[0]<=2 && counts[1]<=2,"idle paint loop: tab={tab}, class={}, counts={counts:?}",controls[&(target as usize)].class);
                            assert_eq!(GetUpdateRect(target,null_mut(),0),0,"idle update region remains dirty");
                        }
                        assert!(controls[&(hwnd as usize)].paints[2]>0,"timer must keep running");
                    });
                    reports.push(serde_json::json!({"english":english,"tab":tab,"idle_ms":500,"windows":entries}));
                }
                // Search progress changes only its status control; repeated feedback stays local.
                let main_paints = || CONTROL_MESSAGES.with(|controls| controls.borrow()[&(hwnd as usize)].paints);
                ui.runtime.app.borrow_mut().connected = true;
                ui.runtime.app.borrow_mut().command(hwnd,1176,0).unwrap();
                ui.event(Event::Found(Protocol::ScServo,test_device()));
                pump(200);
                CONTROL_MESSAGES.with(|controls| for control in controls.borrow_mut().values_mut() {control.paints=[0;3];});
                for id in 0..8 { ui.event(Event::ScanProgress(id)); pump(40); }
                assert!(main_paints()[0]<=2,"search progress repaints whole window");
                ui.event(Event::Done(Ok(say(english,"停止","Stop"))));
                ui.event(Event::Device(Protocol::ScServo,test_device()));
                pump(200);
                // New feedback must still paint the graph, and then settle again.
                let plot = GetDlgItem(pages[0],1250);
                CONTROL_MESSAGES.with(|controls| controls.borrow_mut().get_mut(&(plot as usize)).unwrap().paints=[0;3]);
                ui.event(Event::Feedback(crate::device::Feedback {values:[1.;8],status:0,goal_speed:2.,raw_csv:None},0,0,0));
                pump(200);
                CONTROL_MESSAGES.with(|controls| assert!(controls.borrow()[&(plot as usize)].paints[0]>0,"feedback must paint graph"));
                assert_eq!(GetUpdateRect(plot,null_mut(),0),0);
                pump(200);
                CONTROL_MESSAGES.with(|controls| for control in controls.borrow_mut().values_mut() {control.paints=[0;3];});
                for value in 0..8 {
                    ui.event(Event::Feedback(crate::device::Feedback {values:[value as f64;8],status:0,goal_speed:2.,raw_csv:None},0,0,0));
                    pump(50);
                }
                assert!(main_paints()[0]<=2,"feedback repaints whole window");
                // Moving this owned test window must not leave repaint work running after movement.
                for offset in [20,0] { SetWindowPos(hwnd,null_mut(),offset,offset,0,0,SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE); pump(100); }
                pump(200);
                CONTROL_MESSAGES.with(|controls| for control in controls.borrow_mut().values_mut() {control.paints=[0;3];});
                pump(500);
                assert!(main_paints()[0]<=2,"window movement leaves paint loop running");
                reports.push(serde_json::json!({"english":english,"scenario":"search, feedback and owned-window movement settled","main_paints":main_paints()}));
            }
            std::fs::write(std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("evidence/paint-loop-after-fix.json"),serde_json::to_vec_pretty(&reports).unwrap()).unwrap();
        }
    }
    fn test_device() -> Device {
        let catalog = crate::catalog::Catalog::embedded(Protocol::ScServo, true).unwrap();
        Device {
            id: 1,
            identity: [3, 0, 0, 9, 3],
            endian: 0,
            name: "STS3215".into(),
            profile: catalog.profile_for_endian(3, 0, 0).unwrap().clone(),
            debug: catalog.debug_profile_for_endian(3, 0, 0).unwrap().clone(),
        }
    }
    fn clear_paints() {
        INVALIDATIONS.with(|calls| calls.borrow_mut().clear());
    }
    fn paint_requests(h: HWND) -> usize {
        INVALIDATIONS.with(|calls| calls.borrow().get(&(h as usize)).copied().unwrap_or(0))
    }
    #[test]
    fn timer_matrix_preserves_controls_and_paints_on_all_pages_and_active_states() {
        unsafe {
            let ui = HiddenUi::new();
            let pages = ui.runtime.app.borrow().pages;
            let paints = [GetDlgItem(pages[0], 1250), GetDlgItem(pages[2], 1121)];
            for page in 0..3 {
                for state in [
                    "idle",
                    "connected",
                    "searching",
                    "moving",
                    "sweep",
                    "step",
                    "testing",
                    "uploading",
                ] {
                    {
                        let mut app = ui.runtime.app.borrow_mut();
                        app.tab = page;
                        for (i, &h) in pages.iter().enumerate() {
                            ShowWindow(h, if i == page { SW_SHOW } else { SW_HIDE });
                        }
                        app.connected = state != "idle";
                        app.selected = app.connected.then(test_device);
                        app.busy = ["searching", "moving", "uploading"].contains(&state);
                        app.searching = state == "searching";
                        app.moving = state == "moving";
                        app.sequence = match state {
                            "sweep" => Some(true),
                            "step" => Some(false),
                            _ => None,
                        };
                        app.testing = state == "testing";
                        app.uploading = state == "uploading";
                    }
                    ui.timer();
                    while ui.requests.try_recv().is_ok() {}
                    reset_counts();
                    clear_paints();
                    let mut config_updates = 0;
                    for _ in 0..100 {
                        ui.timer();
                        while let Ok(command) = ui.requests.try_recv() {
                            assert!(matches!(command, Command::SequenceUpdate(..)));
                            config_updates += 1;
                        }
                    }
                    let counts = detailed_counts();
                    let repaints = paints.map(paint_requests);
                    eprintln!("page={page} state={state} timers=100 writes={counts:?} invalidations={repaints:?} sequence_configs={config_updates}");
                    assert_eq!(counts, [0; 6], "page={page}, state={state}");
                    assert_eq!(repaints, [0; 2], "page={page}, state={state}");
                    assert_eq!(
                        config_updates,
                        if ["sweep", "step"].contains(&state) {
                            100
                        } else {
                            0
                        }
                    );
                }
            }
            // Sequence polling must see edits made while the sequence is running.
            {
                let mut app = ui.runtime.app.borrow_mut();
                app.busy = false;
                app.sequence = Some(true);
                app.mode = WriteMode::Deferred;
            }
            text(pages[0], 1263, "321");
            ui.timer();
            assert!(matches!(
                ui.requests.try_recv().unwrap(),
                Command::SequenceUpdate(Motion { speed: 321, .. }, WriteMode::Deferred, _)
            ));
            text(pages[0], 1263, "654");
            ui.timer();
            assert!(matches!(
                ui.requests.try_recv().unwrap(),
                Command::SequenceUpdate(Motion { speed: 654, .. }, WriteMode::Deferred, _)
            ));
        }
    }
    #[test]
    fn repeated_parameter_and_progress_events_skip_writes_but_real_changes_apply() {
        unsafe {
            let ui = HiddenUi::new();
            let device = test_device();
            let address = device.profile.registers[0].address;
            ui.event(Event::Device(Protocol::ScServo, device));
            let pages = ui.runtime.app.borrow().pages;
            let list = GetDlgItem(pages[1], 1276);
            let progress = GetDlgItem(pages[2], 1121);
            reset_counts();
            ui.event(Event::Parameters(vec![(address, 123)]));
            let first = detailed_counts()[4];
            reset_counts();
            for _ in 0..100 {
                ui.event(Event::Parameters(vec![(address, 123)]));
            }
            let repeated = detailed_counts()[4];
            reset_counts();
            ui.event(Event::Parameters(vec![(address, 124)]));
            let changed = detailed_counts()[4];
            clear_paints();
            ui.event(Event::Progress(10, 100));
            assert_eq!(paint_requests(progress), 1);
            clear_paints();
            for _ in 0..100 {
                ui.event(Event::Progress(10, 100));
            }
            let repeated_progress = paint_requests(progress);
            eprintln!("parameter cells: first={first}, repeated_100={repeated}, changed={changed}; repeated_progress_invalidations={repeated_progress}");
            assert_eq!((first, repeated, changed), (1, 0, 1));
            assert_eq!(repeated_progress, 0);
            ui.event(Event::Progress(10, 200));
            assert_eq!(paint_requests(progress), 1);
            assert_eq!(
                (
                    ui.runtime.progress_done.get(),
                    ui.runtime.progress_total.get()
                ),
                (10, 200)
            );
            // A longer live cell with the same prefix must not be mistaken for equality.
            let mut external = wide("124 extra");
            let mut item: LVITEMW = zeroed();
            item.iSubItem = 2;
            item.pszText = external.as_mut_ptr();
            SendMessageW(list, LVM_SETITEMTEXTW, 0, &item as *const _ as isize);
            reset_counts();
            ui.event(Event::Parameters(vec![(address, 124)]));
            assert_eq!(detailed_counts()[4], 1);
            reset_counts();
            list_cell(list, 0, 2, "多字节🙂");
            list_cell(list, 0, 2, "多字节🙂");
            list_cell(list, 0, 2, "");
            list_cell(list, 0, 2, "");
            assert_eq!(detailed_counts()[4], 2);
        }
    }
    #[test]
    fn event_updates_preserve_feedback_history_and_required_discrete_changes() {
        unsafe {
            let ui = HiddenUi::new();
            let pages = ui.runtime.app.borrow().pages;
            let plot = GetDlgItem(pages[0], 1250);
            reset_counts();
            ui.event(Event::Device(Protocol::Pwm, test_device()));
            let device_writes = detailed_counts();
            eprintln!("new device event writes={device_writes:?}");
            assert_eq!(device_writes[2], 3);
            assert_eq!(device_writes[3], 2);
            assert_eq!(
                device_writes[5], 1,
                "only parameter list rebuilds; device row updates in place"
            );
            let feedback = crate::device::Feedback {
                values: [1.; 8],
                status: 0,
                goal_speed: 2.,
                raw_csv: None,
            };
            clear_paints();
            ui.event(Event::Feedback(feedback.clone(), 0, 0, 0));
            assert_eq!(paint_requests(plot), 1);
            let before = ui.runtime.samples.borrow().len();
            reset_counts();
            clear_paints();
            ui.event(Event::Feedback(feedback, 1, 0, 0));
            assert_eq!(ui.runtime.samples.borrow().len(), before + 1);
            assert_eq!(paint_requests(plot), 1);
            assert_eq!(detailed_counts(), [0; 6]);
            ui.runtime.app.borrow_mut().tab = 1;
            for make_event in [
                || Event::ScanProgress(42),
                || Event::ParameterStatus(Some(0)),
                || Event::FirmwareMessage("Uploading".into()),
                || {
                    Event::CommunicationStats(
                        vec![crate::communication::Stats {
                            id: 1,
                            last_us: 125,
                            kbps: 2.,
                            ..Default::default()
                        }],
                        0,
                        0,
                    )
                },
                || Event::Notice("Ready".into()),
            ] {
                ui.event(make_event());
                reset_counts();
                for _ in 0..100 {
                    ui.event(make_event());
                }
                assert_eq!(detailed_counts(), [0; 6]);
            }
            ui.runtime.app.borrow_mut().sequence = Some(false);
            ui.runtime.app.borrow_mut().update_enabled();
            reset_counts();
            ui.event(Event::SequenceStopped);
            assert_eq!(get(pages[0], 1287), "Setp");
            assert_eq!(
                detailed_counts()[0],
                1,
                "stop should set the final label once"
            );
            reset_counts();
            ui.event(Event::SequenceStopped);
            assert_eq!(detailed_counts(), [0; 6]);
            ui.runtime
                .app
                .borrow_mut()
                .command(pages[0], 1222, BN_CLICKED as u16)
                .unwrap();
            assert!(checked(pages[0], 1222));
            assert!(!checked(pages[0], 1224));
            assert_eq!(detailed_counts()[2], 3);
        }
    }
    #[test]
    fn unchanged_timer_state_does_not_rewrite_controls_but_changes_still_apply() {
        unsafe {
            let ic = INITCOMMONCONTROLSEX {
                dwSize: size_of::<INITCOMMONCONTROLSEX>() as u32,
                dwICC: ICC_WIN95_CLASSES,
            };
            assert_ne!(InitCommonControlsEx(&ic), 0);
            let runtime = Runtime::new();
            let ptr = &*runtime as *const Runtime;
            runtime.app.borrow_mut().runtime = ptr;
            runtime.app.borrow_mut().en = true;
            let hwnd = dialog(130, true, null_mut(), ptr as isize);
            assert!(!hwnd.is_null());
            runtime.main.set(hwnd);
            ShowWindow(hwnd, SW_HIDE);
            {
                let mut app = runtime.app.borrow_mut();
                app.main = hwnd;
                app.init().unwrap();
            }
            let pages = runtime.app.borrow().pages;
            for parent in [hwnd, pages[0], pages[1], pages[2]] {
                let mut child = GetWindow(parent, GW_CHILD);
                while !child.is_null() {
                    observe(child);
                    child = GetWindow(child, GW_HWNDNEXT);
                }
            }
            for _ in 0..100 {
                SendMessageW(hwnd, WM_TIMER, TIMER, 0);
            }
            let repeated = message_counts();
            eprintln!(
                "100 unchanged native timer drains: WM_SETTEXT={}, WM_ENABLE={}",
                repeated.0, repeated.1
            );
            // Remove observation before cleanup so no callback retains a dropped state.
            stop_observing();
            assert_eq!(
                repeated,
                (0, 0),
                "unchanged UI state must not rewrite text or enabled state"
            );
            let control = GetDlgItem(hwnd, 1175);
            let original = observe(control);
            runtime.app.borrow_mut().connected = true;
            runtime.app.borrow_mut().update_enabled();
            assert_eq!(get(hwnd, 1175), "Close");
            assert_eq!(message_counts(), (1, 0));
            // Read the live value: an external edit cannot leave a stale helper cache.
            SetDlgItemTextW(hwnd, 1175, wide("External change").as_ptr());
            text(hwnd, 1175, "Close");
            text(hwnd, 1175, "Close");
            enabled(hwnd, 1175, false);
            enabled(hwnd, 1175, false);
            enabled(hwnd, 1175, true);
            enabled(hwnd, 1175, true);
            assert_eq!(get(hwnd, 1175), "Close");
            assert_ne!(IsWindowEnabled(control), 0);
            assert_eq!(message_counts(), (3, 2));
            SetWindowLongPtrW(control, GWLP_WNDPROC, original);
            CONTROL_MESSAGES.with(|controls| controls.borrow_mut().clear());
            runtime
                .app
                .borrow()
                .worker
                .shutdown
                .store(true, Ordering::Release);
            runtime.app.borrow().worker.set_wakeup(None);
            KillTimer(hwnd, TIMER);
            DestroyWindow(hwnd);
            let mut msg: MSG = zeroed();
            while PeekMessageW(&mut msg, null_mut(), 0, 0, PM_REMOVE) != 0 {}
        }
    }
    #[test]
    fn action_queue_state_survives_device_clear_and_export_is_silent() {
        use std::sync::{atomic::AtomicBool, mpsc, Arc};
        let mut app = Native::new();
        app.worker.shutdown.store(true, Ordering::Release);
        let (commands, requests) = mpsc::sync_channel(16);
        let (events, receiver) = mpsc::channel();
        app.worker = worker::Worker {
            commands,
            events: receiver,
            cancel: Arc::new(AtomicBool::new(false)),
            shutdown: Arc::new(AtomicBool::new(false)),
            finished: Arc::new(AtomicBool::new(false)),
            wakeup: Arc::new(std::sync::Mutex::new(None)),
            scan_selection: Arc::new(std::sync::Mutex::new(None)),
        };
        unsafe {
            app.queue(Command::Write(5, 2, false));
            assert_eq!(app.action_popup, Some(Action::Write));
            assert!(!app.completion_popup && !app.online_popup);
            assert!(matches!(
                requests.try_recv().unwrap(),
                Command::Write(5, 2, false)
            ));
            app.queue(Command::Backup);
            assert_eq!(app.action_popup, Some(Action::Write));
            assert!(requests.try_recv().is_err());
            app.clear_device();
            assert_eq!(app.action_popup, Some(Action::Write));
            app.busy = false;
            app.queue(Command::Export("test.xdat".into()));
            assert_eq!(app.action_popup, None);
            assert!(!app.completion_popup && !app.online_popup);
            assert!(matches!(requests.try_recv().unwrap(), Command::Export(_)));
            events.send(Event::Done(Ok("Saved".into()))).unwrap();
            app.drain();
            assert!(!app.busy);
            assert_eq!(app.action_popup, None);
            let catalog = crate::catalog::Catalog::embedded(Protocol::ScServo, true).unwrap();
            app.selected = Some(Device {
                id: 9,
                identity: [0, 5, 1, 5, 35],
                endian: 1,
                name: "SCS215".into(),
                profile: catalog.profile_for_endian(0, 5, 1).unwrap().clone(),
                debug: catalog.debug_profile_for_endian(0, 5, 1).unwrap().clone(),
            });
            app.connected = true;
            app.busy = true;
            app.moving = true;
            app.pending_motion = Some(Motion {
                position: 456,
                acceleration: 0,
                speed: 0,
                torque: 0,
            });
            events.send(Event::Done(Ok(String::new()))).unwrap();
            app.drain();
            assert!(matches!(
                requests.try_recv().unwrap(),
                Command::Move(Motion { position: 456, .. }, WriteMode::Normal, _)
            ));
            assert!(app.busy && app.moving && app.pending_motion.is_none());
        }
    }
    #[test]
    fn original_fault_labels_and_order() {
        assert_eq!(
            status_text(0x2f, false, false),
            "过压/欠压 过热 过流 过载 传感器出错"
        );
        assert_eq!(status_text(12, true, true), "Heat\r\nCurrent\r\n");
        assert_eq!(status_text(0x80, true, false), "Normal");
    }
    #[test]
    fn both_language_dialogs_create_all_controls_and_accept_native_notifications() {
        unsafe {
            let ic = INITCOMMONCONTROLSEX {
                dwSize: size_of::<INITCOMMONCONTROLSEX>() as u32,
                dwICC: ICC_WIN95_CLASSES,
            };
            assert_ne!(InitCommonControlsEx(&ic), 0);
            let mut measured = Vec::new();
            let resources: serde_json::Value =
                serde_json::from_str(include_str!("../evidence/ui-resources.json")).unwrap();
            for english in [false, true] {
                let runtime = Runtime::new();
                let ptr = &*runtime as *const Runtime;
                runtime.app.borrow_mut().runtime = ptr;
                runtime.app.borrow_mut().en = english;
                let hwnd = dialog(130, english, null_mut(), ptr as isize);
                assert!(!hwnd.is_null(), "main dialog: {}", GetLastError());
                runtime.main.set(hwnd);
                ShowWindow(hwnd, SW_HIDE);
                {
                    let mut app = runtime.app.borrow_mut();
                    app.main = hwnd;
                    app.init().unwrap();
                }
                // The root must buffer descendant paints; a quiet timer alone cannot prevent flashing.
                assert_eq!(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_COMPOSITED as isize, 0);
                assert_eq!(GetClassLongW(hwnd, GCL_STYLE) & (CS_OWNDC | CS_CLASSDC | CS_PARENTDC), 0);
                let pages = runtime.app.borrow().pages;
                for (id, h) in [
                    (130, hwnd),
                    (131, pages[0]),
                    (103, pages[1]),
                    (129, pages[2]),
                ] {
                    let record = resources["dialogs"]
                        .as_array()
                        .unwrap()
                        .iter()
                        .find(|v| {
                            v["id"] == id && v["language"] == if english { 1033 } else { 2052 }
                        })
                        .unwrap();
                    let mut child = GetWindow(h, GW_CHILD);
                    let mut count = 0;
                    while !child.is_null() {
                        assert_eq!(GetClassLongW(child, GCL_STYLE) & (CS_OWNDC | CS_CLASSDC), 0, "descendant has no retained own/class DC");
                        count += 1;
                        child = GetWindow(child, GW_HWNDNEXT);
                    }
                    assert_eq!(count, record["control_count"].as_u64().unwrap());
                    for c in record["controls"].as_array().unwrap() {
                        let cid = c["id"].as_u64().unwrap();
                        if cid != u32::MAX as u64 {
                            let expected_disabled =
                                [(131, 1225), (103, 1277), (103, 1278), (129, 1123)]
                                    .contains(&(id, cid as i32));
                            assert_eq!(
                                IsWindowEnabled(GetDlgItem(h, cid as i32)) == 0,
                                expected_disabled,
                                "idle state {id}/{cid}"
                            );
                            assert!(!GetDlgItem(h, cid as i32).is_null(), "missing {id}/{cid}");
                        }
                    }
                }
                let mut window_rect: RECT = zeroed();
                GetWindowRect(hwnd, &mut window_rect);
                let mut client_rect: RECT = zeroed();
                GetClientRect(hwnd, &mut client_rect);
                let font = SendMessageW(hwnd, WM_GETFONT, 0, 0) as HFONT;
                let mut lf: LOGFONTW = zeroed();
                GetObjectW(
                    font,
                    size_of::<LOGFONTW>() as i32,
                    (&mut lf as *mut LOGFONTW).cast(),
                );
                measured.push(serde_json::json!({"english":english,"window":[window_rect.right-window_rect.left,window_rect.bottom-window_rect.top],"client":[client_rect.right,client_rect.bottom],"font_height":lf.lfHeight,"font":String::from_utf16_lossy(&lf.lfFaceName).trim_end_matches('\0'),"controls":109,"evidence":"Win32 control instantiation; not screenshot acceptance"}));
                assert_eq!(SendDlgItemMessageW(hwnd, 1010, TCM_GETITEMCOUNT, 0, 0), 3);
                assert_eq!(get(hwnd, 1173), "115200");
                assert_eq!(get(hwnd, 1298), "25");
                assert_eq!(get(pages[0], 1259), "2047");
                assert_eq!(SendDlgItemMessageW(pages[0], 1261, TBM_GETPOS, 0, 0), 8);
                assert_eq!(
                    SendDlgItemMessageW(pages[0], 1261, TBM_GETRANGEMIN, 0, 0),
                    8
                );
                assert_eq!(
                    SendDlgItemMessageW(pages[0], 1261, TBM_GETRANGEMAX, 0, 0),
                    64
                );
                assert_eq!(
                    SendDlgItemMessageW(pages[0], 1262, TBM_GETRANGEMAX, 0, 0),
                    2000
                );
                let header = SendDlgItemMessageW(pages[1], 1276, LVM_GETHEADER, 0, 0) as HWND;
                assert_eq!(SendMessageW(header, HDM_GETITEMCOUNT, 0, 0), 5);
                assert_eq!(get(pages[1], 1031), say(english, "通信超时", "Timeout"));
                assert_eq!(
                    SendDlgItemMessageW(pages[0], 1259, EM_GETLIMITTEXT, 0, 0),
                    6
                );
                // Programmatic edits synchronously send EN_CHANGE; dispatch must not alias Native.
                {
                    let _guard = runtime.app.borrow_mut();
                    text(pages[0], 1288, "125");
                }
                let mut notification = NMHDR {
                    hwndFrom: GetDlgItem(hwnd, 1010),
                    idFrom: 1010,
                    code: TCN_SELCHANGE,
                };
                for tab in [1, 2, 0] {
                    SendDlgItemMessageW(hwnd, 1010, TCM_SETCURSEL, tab, 0);
                    SendMessageW(hwnd, WM_NOTIFY, 1010, &mut notification as *mut _ as isize);
                    assert_eq!(runtime.app.borrow().tab, tab);
                    for (i, page) in pages.iter().enumerate() {
                        assert_eq!(
                            GetWindowLongPtrW(*page, GWL_STYLE) & WS_VISIBLE as isize != 0,
                            i == tab
                        );
                    }
                }
                SendDlgItemMessageW(pages[0], 1242, BM_CLICK, 0, 0);
                assert!(checked(pages[0], 1242));
                {
                    let catalog =
                        crate::catalog::Catalog::embedded(Protocol::ScServo, false).unwrap();
                    let mut app = runtime.app.borrow_mut();
                    app.connected = true;
                    app.busy = true;
                    app.moving = true;
                    app.selected = Some(Device {
                        id: 1,
                        identity: [3, 0, 0, 9, 3],
                        endian: 0,
                        name: "STS3215".into(),
                        profile: catalog.profile_for_endian(3, 0, 0).unwrap().clone(),
                        debug: catalog.debug_profile_for_endian(3, 0, 0).unwrap().clone(),
                    });
                }
                for position in [123, 456] {
                    SendDlgItemMessageW(pages[0], 1105, TBM_SETPOS, 1, position);
                    SendMessageW(
                        pages[0],
                        WM_HSCROLL,
                        TB_THUMBTRACK as usize,
                        GetDlgItem(pages[0], 1105) as isize,
                    );
                }
                assert_eq!(
                    runtime
                        .app
                        .borrow()
                        .pending_motion
                        .as_ref()
                        .unwrap()
                        .position,
                    456
                );
                {
                    let mut app = runtime.app.borrow_mut();
                    app.clear_device();
                    app.busy = false;
                    app.moving = false;
                    app.connected = false;
                }
                assert!(runtime.app.borrow().pending_motion.is_none());
                // A real worker completion must arrive through the posted message, without WM_TIMER.
                runtime.app.borrow_mut().queue(Command::Close);
                assert!(runtime.app.borrow().busy);
                let deadline = std::time::Instant::now() + std::time::Duration::from_secs(2);
                while runtime.app.borrow().busy {
                    let mut ready: MSG = zeroed();
                    if PeekMessageW(&mut ready, hwnd, WORKER_READY, WORKER_READY, PM_REMOVE) != 0 {
                        SendMessageW(hwnd, ready.message, ready.wParam, ready.lParam);
                        assert!(
                            !runtime.app.borrow().busy,
                            "WORKER_READY was filtered before drain"
                        );
                    }
                    assert!(
                        std::time::Instant::now() < deadline,
                        "worker completion notification missing"
                    );
                    std::thread::sleep(std::time::Duration::from_millis(1));
                }
                SendMessageW(hwnd, WM_CLOSE, 0, 0);
                assert!(runtime.app.borrow().closing);
                let until = std::time::Instant::now() + std::time::Duration::from_secs(2);
                while !runtime.app.borrow().worker.finished.load(Ordering::Acquire) {
                    assert!(std::time::Instant::now() < until);
                    std::thread::sleep(std::time::Duration::from_millis(5));
                }
                runtime.app.borrow_mut().drain();
                assert_eq!(IsWindow(hwnd), 0);
                let mut msg: MSG = zeroed();
                while PeekMessageW(&mut msg, null_mut(), 0, 0, PM_REMOVE) != 0 {}
            }
            std::fs::write(
                std::path::Path::new(env!("CARGO_MANIFEST_DIR"))
                    .join("evidence/native-dialog-check.json"),
                serde_json::to_vec_pretty(&measured).unwrap(),
            )
            .unwrap();
        }
    }
}
