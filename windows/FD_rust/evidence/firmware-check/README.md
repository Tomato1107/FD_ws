# Reproduce the original-code differential checks

From the workspace root, run:

```powershell
powershell -ExecutionPolicy Bypass -File FD_rust/evidence/firmware-check/run.ps1 -InstallDependencies
```

For subsequent offline runs, omit `-InstallDependencies` after Python packages and Cargo dependencies are cached. The script uses the workspace Rust toolchain under `tools/rust`, builds the actual `src/firmware.rs`, verifies the original executable's SHA-256, runs its x86 instructions inside Unicorn, and saves `frame-results.json` and `loop-results.json`.

`compare.rs` calls the real Rust frame builder. `compare_loop.rs` calls the real upload state machine with a scripted transport. `compare.py` invokes original CRC initialization and frame-building functions. `compare_loop.py` invokes the original upload loop while replacing serial I/O, boot preparation, UI calls, and cookie checks with explicit test stubs. Both reject an FD.exe with a different SHA-256.

The preserved results cover 288 frame cases and 96 upload cases. They prove equality only for those routines and tested inputs, not hardware or GUI compatibility. The scripts do not launch FD.exe as a Windows process and never open a serial port or request a vendor URL. Dependency acquisition occurs only when explicitly requested with `-InstallDependencies`, or if Cargo dependencies are not yet cached.

`message-maps.json` was extracted from 7 MFC message maps. `ui-handlers.asm.txt` preserves bounded direct disassembly for event handlers missing from the decompile export. `extract_message_maps.py` regenerates the map JSON from the original PE and existing dialog-resource inventory.
