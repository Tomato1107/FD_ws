# Protocol and device differential checks

This independent Cargo project imports the actual `src/protocol.rs`, `src/device.rs`, `src/catalog.rs`, and `src/firmware.rs`; it does not copy their logic. It is test evidence, not part of the GUI runtime.

Run from the workspace with the configured Rust toolchain:

```powershell
cargo test --manifest-path FD_rust/evidence/protocol-check/Cargo.toml
cargo build --manifest-path FD_rust/evidence/protocol-check/Cargo.toml --bins
python -m pip install -r FD_rust/evidence/protocol-check/requirements.txt
python FD_rust/evidence/protocol-check/compare_original.py FD1985-250729/FD.exe FD_rust/evidence/protocol-check/target/debug/fd-protocol-check.exe
python FD_rust/evidence/protocol-check/compare_device.py FD1985-250729/FD.exe FD_rust/evidence/protocol-check/target/debug/fd-device-compare.exe
```

The scripts map original PE machine code into Unicorn. Serial and UI boundary methods are replaced with local callbacks; no operating-system serial handles, physical devices, firmware writes, or network calls are used. `differential-result.json` and `device-differential.json` record the observed results and input SHA-256.

`check_device.py` is the original one-off direct-rustc fallback used while Cargo's shared cache lock was held. It depends on previously built paths and is not required for reproduction; prefer Cargo commands above.
