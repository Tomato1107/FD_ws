# Rust COM5 comparison runner — ready, not executed

Owner: parent agent exclusively owns COM5. This subtask wrote and built the runner; it did not open COM5, enumerate hardware, make HTTP requests, run the original program, or send movement. Only four in-memory, no-hardware runner tests were executed.

Source: `FD_rust/evidence/live-com5-check/main.rs`. Manifest: same directory `Cargo.toml`; it imports product protocol/catalog/device/parameters/communication/formats/firmware modules through `#[path]`. No product source edits. Firmware is a compilation dependency of formats; the runner never calls firmware or network functions.

Binary: `FD_rust/evidence/live-com5-check/target/debug/fd-live-com5-check.exe`. Source/binary SHA-256 and sizes are in `FD_rust/evidence/live-com5-check/build-manifest.json`. Offline build succeeded; `runner_tests` passed 4/4. Logs: `build.log`, `tests.log` in the runner directory.

## Parent-controlled commands

Run from workspace only after releasing COM5 from every other app/process. Commands below are instructions, not a record of execution. Report paths must be new; the runner reserves a new report file before opening COM5 and refuses to overwrite existing evidence.

```powershell
& './FD_rust/evidence/live-com5-check/target/debug/fd-live-com5-check.exe' read './FD_python/evidence/live-com5-20261116/rust-read.json'
```

Only when the parent chooses the authorized movement comparison:

```powershell
& './FD_rust/evidence/live-com5-check/target/debug/fd-live-com5-check.exe' move './FD_python/evidence/live-com5-20261116/rust-move.json'
```

Exit 0 means recorded checks passed; exit 1 means a device/read/movement/restoration/snapshot check failed, with details in JSON; exit 2 means invalid arguments, unavailable report output or report-save failure. Inspect `errors`, `persistent_memory_unchanged` and, for move, `restoration.motion_bytes_match`; do not infer movement success from process launch.

## Configuration and evidence

Fixed COM5, baud 1,000,000, NONE, 8 data bits, 1 stop bit, no flow control, ID9. Effective timeout is 26 ms: product Bus::open computes 25 + floor(0x157c00 / 1000000). Sets DTR=true, RTS=false, clears both serial buffers, then uses Bus::from_port. Forwarding SerialPort captures successfully transferred byte chunks and failed I/O attempts with direction, relative start microseconds and duration. `events` are stream chunks, not guaranteed whole-packet boundaries; concatenating a direction reconstructs that byte stream. Driver clear, flush and OS-level wire delivery are not byte-capture observations.

The runner uses the bundled original Chinese catalogs, identifies through identify_auto_with_catalogs, and requires SC identity [0,5,1,5,35] before the device-specific reads. Records complete identity/profile/debug data, strict read_all values, read_poll values and per-region errors. Reads EPROM bytes0..39 and DEFAULT78..83 before and after; missing/different snapshots fail the report. No EEPROM/default writes exist in this runner.

Read mode records100 feedback attempts with timestamps/durations and10 ms sleep, followed by20 communication::probe attempts and aggregate stats. Every failed sample/probe is retained and marks the report unsuccessful; remaining read-mode samples continue.

Move mode reads original volatile motion bytes41..47 and position56..57 before sending anything. Requires torque already enabled1, expected identity/control addresses, exact angle bounds20..1003, status0, finite voltage >=4.5 V, finite temperature <=50 C, and current position within20 counts of the saved target. Baseline is measured dynamically; stale earlier values630/628 or278/281 are not hard-coded. Goals are prior+8, prior-8, prior, clamped to bounds inset10; every goal must remain within20 counts of current. Safety window is intersection of inset angle limits and baseline±20. Each trial uses product Motion(acceleration0,speed100,torque/time0), normal mode, then feedback checks spaced50 ms for a1 s observation window. Valid nonzero movement ACK status, unsafe/missing feedback, read error, low voltage, high temperature, or excursion aborts trials.

Once any trial write is attempted, cleanup always attempts an ordinary normal-mode write of the **exact saved seven bytes41..47**, including original acceleration, target, runtime and speed. This occurs even if the trial write returned an error because bytes may have reached the device. It then samples feedback and verifies all seven bytes by readback; original and cleanup errors coexist in `errors`. This is volatile normal-motion restoration, not calibration, factory restore, backup, torque toggle, persistent parameter write or firmware upgrade. A physical disconnect, process kill or power loss can still prevent restoration; the runner cannot guarantee cleanup after forced termination.

## Offline checks actually run

```powershell
$env:RUSTUP_HOME=(Resolve-Path tools/rust/rustup).Path
$env:CARGO_HOME=(Resolve-Path tools/rust/cargo).Path
$env:Path="$env:CARGO_HOME/bin;$env:Path"
cargo build --offline --manifest-path FD_rust/evidence/live-com5-check/Cargo.toml
cargo test --offline --manifest-path FD_rust/evidence/live-com5-check/Cargo.toml runner_tests -- --nocapture
```

Four tests cover small/clamped goals and invalid baselines; status/voltage/temperature/position guards; exact seven-byte cleanup and captured transferred bytes through a scripted SerialPort; and retention of the original fault plus restoration/readback failures on a scripted disconnect. These tests never call the COM5 open function. No claim of real device acceptance is made by this readiness report.
