# ID collision and parameter-identity classification — completed component work

## Original observations

Original FD.exe SHA-256: `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`.

REA/IDA export: `FD_rust/evidence/application-code/functions/0x4054c0.c`, `0x40a0d0.c`, `0x409000.c`. Analysis profile `7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92`. These are provider pseudocode, not original source; recorded provider limitations remain in each file.

`0x4054C0` checks the cached discovered rows. Count is the dword at object offset 3552, selected row index at offset 3556; each row ID is a byte at offset 253 + 9 × row. It returns 1 when another row has the destination ID; it skips only the selected row index. It does not compare protocol, model, endian or identity. It contains no calls and performs no UART probe.

`0x40A0D0` (SC/PWM): if the written address is the configured `ID` register address and the helper reports collision, return -1 before mutex acquisition, timeout change, torque-disable, unlock or write. Destination is cast to unsigned byte before checking.

`0x409000` (Modbus): perform the same check only when address == 10; collision returns -1 before unlock/write. A same-ID request is allowed only when no other row carries that ID.

The duplicate popup is `Parameter save` / `The current ID servo already exists in the bus` (Chinese `参数保存` / `总线已经存在当前ID舵机`), flags 0x10. Exact source locations and mismatch message evidence remain in `ORIGINAL_ACTION_MESSAGES.md` and `original-action-messages.json`.

## Implemented API and integration

- Python: `check_id_collision(protocol, device, address, value, devices, selected_index)`. Returns None or raises `ValueError('FD_DUPLICATE_ID: The current ID servo already exists in the bus')`. `selected_index` is the selected cached row index, or None.
- Rust: `pub fn check_id_collision(protocol: Protocol, device: &Device, address: u16, value: i32, devices: &[Device], selected_index: Option<usize>) -> Result<(), String>`. Same marker and comparison semantics.
- Call the helper in the native write-button path after range validation and before queuing the write. Use the selected device's protocol and the complete discovery list. The UI implementations own integration; this component did not edit either native file or either worker.
- Existing `write_value` / `write_value_with_defaults` signatures are unchanged. These backend functions alone do not own a discovery list and cannot perform the cached-list check. Any future direct caller with discovery state must invoke this helper before writing.
- `validate_identity` marks only complete SC/Modbus compatibility mismatches with `FD_PARAMETER_MISMATCH: ` while retaining identity details. PWM DAT, malformed/missing identity, wrong format, transport and execution failures do not receive this marker.

## Verification actually completed

Python focused check: `python -m pytest FD_python/tests/test_id_collision.py FD_python/tests/test_data.py FD_python/tests/test_parameter_poll.py -q` — **34 passed, 27 subtests passed**.

Rust focused check: `cargo test --manifest-path FD_rust/evidence/parameters-check/Cargo.toml parameters::tests -- --nocapture` — **15 passed**. Rust formatting ran only on `src/parameters.rs`. No release build.

New tests cover occupied/vacant IDs, selected-row exemption, a different row with the same ID, no selected row, mixed protocol/identity lists, fixed Modbus address 10, configured SC/PWM ID address, low-byte comparison and retained range validation. Python fake-bus tests verify that an absent cached destination does not hide a source-device identity timeout or short read, and that successful writes read only the source device before relocking at the new ID. Classification tests cover valid mismatches, truncated identity and wrong file type for all three protocols.

`id_collision_original.py` executes the complete original helper bytes in Unicorn x86-32, with synthetic cached rows and no patched code or substituted functions. **535 original cases, 1605 comparisons across three protocol gates, all matched**; result in `id-collision-original.json`. Rust independently replays all **1605 comparisons** against the exact original-result fixture `FD_rust/evidence/parameters-check/id-collision-cases.json` in the local test `collision_matches_original_machine_code_cases`, also all matched. Parent write entry gates are statically traced and separately unit-tested; this is not a GUI or hardware execution result.

## Limits

Undiscovered devices remain unknown, matching the original cached-list behavior. An empty list does not prove bus vacancy. No destination-ID read was introduced. Real UART, servo hardware, vendor servers and original GUI dialogs were not exercised in this component task. Source identity verification remains the existing reconstruction safety check; no claim is made that it is part of original collision handling.

Changed product files: `FD_python/parameters.py`, `FD_rust/src/parameters.rs`. New Python test: `FD_python/tests/test_id_collision.py`. No edits to worker.py, native.py, native.rs or Cargo.toml, and no release executable built by this worker. Source hashes are in `id-collision-source-hashes.json`.
