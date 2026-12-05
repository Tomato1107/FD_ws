# Rust file dialog status

Implemented on 2026-11-16 in `FD_rust/src/file_dialog.rs`. Registered `mod file_dialog` in main.rs; added cached windows 0.58 COM/Shell features in Cargo.toml and updated Cargo.lock. No native.rs edits. Existing rfd/raw-window-handle dependencies remain until the parent removes their native callers.

## Parent integration API

```rust
crate::file_dialog::parameter(owner, save, protocol) -> Result<Option<PathBuf>, String>
crate::file_dialog::firmware(owner, hex_mode) -> Result<Option<PathBuf>, String>
```

`owner` is the existing windows_sys HWND type. Parameter export calls `parameter(self.pages[1], true, self.protocol)?`; import uses false. Firmware calls `firmware(self.pages[2], hex_mode)?`. The module converts HWND internally for windows 0.58. No unsafe wrapper is needed at callers. Success returns Some(path), user cancellation returns None, and COM/configuration/path/CWD failures return Err. Leave the existing selected-device guards and subsequent file parsing in native.rs.

`hex_mode=None` gives four separate filters. B/R/M pass Some(Bus/Pwm/Modbus), which prepends that device's HEX filter. Some(Open) uses the four normal filters because the original has no Open HEX shortcut.

## Original comparison

REA retained pseudocode: `application-code/functions/0x40cd30.c:65` export, `0x40c350.c:114` import, `0x40ef30.c:46` firmware. Each passes flags=6, a null initial filename, the page object as owner, and Vista style=1. Parameter filters are one protocol-specific Servo Files entry: PWM dat, Modbus mdat, SC xdat. Parameter default extension is always xdat, including PWM and Modbus. Firmware default extension is always bin. Firmware filter labels/order come from `0x40f5b0.c` and B/R/M prefixes from `0x410a70.c`.

The module creates real IFileOpenDialog/IFileSaveDialog objects. Options are FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | FOS_OVERWRITEPROMPT (0x4A) for both open and save, matching the shared flags=6 constructor input. The original OFN_HIDEREADONLY has no direct COM file-dialog flag; no readonly option is added. The OFN_OVERWRITEPROMPT mapping is retained for open and save; Windows determines its relevance to each dialog class. No invented FILEMUSTEXIST/PATHMUSTEXIST/strict-type flags are added. The selected filter index is 1; no title, filename, or initial folder is set.

STA initialization handles HRESULT failure. S_OK and S_FALSE are balanced by CoUninitialize; RPC_E_CHANGED_MODE returns an error without undoing the caller's MTA. Dialog interfaces are released before apartment cleanup. Selected paths preserve Windows UTF-16 via OsString and free the COM task allocation. The previous working directory is restored after success, cancellation, and COM failures; restoration failures are reported. FOS_NOCHANGEDIR prevents normal modal navigation from changing CWD.

## Verification

`cargo test --manifest-path FD_rust/Cargo.toml --offline file_dialog::tests -- --nocapture`: **5 passed, 0 failed**. Full native application test target compiled. Tests verify all parameter and firmware labels/patterns/defaults, cancellation versus failure, real COM configuration/GetOptions/GetFileTypeIndex for all supported modes without Show, nested STA initialization, and failed STA initialization leaving a caller MTA intact.

No dialog was displayed; no desktop automation, file selection, hardware I/O, or firmware upload occurred. Native caller integration, owner-modal behavior, extension resolution after a user enters a filename, initial filename/folder MRU behavior, and visual comparison need parent runtime acceptance. The MFC wrapper's private OFN-to-FOS implementation was not in the retained application pseudocode or checked local MFC source locations; its exact internal mapping remains unverified. The selected options follow the requested contract and visible original constructor arguments. No release build was produced by this worker.

Follow-up 2026-11-16: options corrected to 0x4A for open and save. Real COM GetOptions assertions now explicitly verify 0x4A in all cases. File dialog suite still passes 5/5. Private MFC internal mapping remains unverified.
