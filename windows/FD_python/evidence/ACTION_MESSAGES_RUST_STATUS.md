# Rust action message parity

Complete on 2026-11-16. Native ownership is released to the parent after this status was written. Changed files: `FD_rust/src/action_messages.rs`, `FD_rust/src/native.rs`, `FD_rust/src/main.rs`, `FD_rust/src/file_dialog.rs`, and file-dialog status documentation. No release build.

## Implemented behavior

The new pure `action_messages::Action` maps Write, Import, Restore, Calibrate, Backup, and Upgrade to original Chinese/English titles and result text. Upgrade success returns no popup; Upgrade failure uses the original title/body/flags on page 2, and parameter actions use page 1. Success uses flags 0x30; failure uses 0x10. Native queues retain `action_popup: Option<Action>` separately from the generic completion-popup flag. DeviceCleared events preserve the pending action until Done. Busy/closing commands cannot overwrite it, and queue submission failure clears popup state. Successful export now updates status without the added success popup. Online firmware and catalog completion handling remain separate.

`Action::completion(english, &Result<String,String>)` returns an optional `Message`. Native displays the original result text, followed by `\r\n\r\n` and all nonempty backend failure details in the same message box. Thus partial-write, connection, and cancellation diagnostics remain visible without a second modal. Success ignores generic backend completion wording. Duplicate-ID markers `FD_DUPLICATE_ID` or `FD_DUPLICATE_ID:` at the beginning of a Write error map to the original special duplicate-ID message and English title `Parameter save`; ordinary Write results use `Parameter saving`. The marker is not displayed or appended. A marker in another action or later inside an unrelated error is not treated as a collision.

Before a single Write enters the command queue, native parses the existing integer input and checks the selected profile register with `range_error(register,value,english)`. Below-minimum and above-maximum messages use the original parameter name, limit, title, and flags 0x10. Inclusive endpoints pass; unset and -1 limits do not invent a bound. After bounds validation, native calls parameters::check_id_collision with self.devices and the actual main-list selected row from LVM_GETNEXTITEM/LVNI_SELECTED. A collision shows the original duplicate-ID message and returns before queueing. This is a cached-list check with no UART probe. Parse failures and backend type/access/protection validation still propagate. Existing restore/calibration/import/firmware safety confirmations remain.

File dialogs now configure 0x4A (FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | FOS_OVERWRITEPROMPT) for both open and save. Real COM GetOptions tests assert 0x4A directly. This matches the parent Python configuration and the original constructors' shared flags=6 input; the private MFC OFN-to-FOS implementation remains unverified.

## Verification

- `cargo test --manifest-path FD_rust/Cargo.toml --offline action -- --nocapture`: 7 passed (6 action-message tests and 1 native queue test). Tests load `FD_python/evidence/original-action-messages.json` and compare all 15 extracted bilingual message variants, titles, and flags. They verify exact CRLF diagnostic concatenation in one message, original Upgrade failure, silent Upgrade success, page ownership selection, duplicate-ID routing, typed import-mismatch routing, parameter range boundaries, and classification excluding export.
- The native queue regression uses a local scripted channel and verifies busy command rejection, action retention across DeviceCleared, export classification, and a complete export Done path without a popup. No worker I/O is issued.
- `cargo test --manifest-path FD_rust/Cargo.toml --offline file_dialog::tests -- --nocapture`: 5 passed, including real COM configuration without Show.

The full native application test target compiled. Existing dead-code warnings remain. No MessageBox, file picker, hardware action, live download, or desktop automation was invoked by these tests.

## Explicit differences and remaining checks

Import errors beginning `FD_PARAMETER_MISMATCH:` now map to the original `parameter_import_mismatch` message/title/flags. The marker is removed, and the remaining diagnostic is appended after a blank CRLF line. Untyped import errors retain the generic failure plus detailed diagnostic. All 15 extracted message variants are covered, including firmware upgrade failure. Backend calibration success criteria were not changed here. Existing protective confirmations and diagnostic text appended to original failure messages are deliberate differences. Desktop visual/modal acceptance and the final release rebuild remain the parent's work.
