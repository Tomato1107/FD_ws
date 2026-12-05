# Windows port order and automatic choice — 2026-11-16

## Implemented behavior

Rust `src/protocol.rs` and Python `protocol.py` now enumerate readable REG_SZ data from HKLM `HARDWARE\DEVICEMAP\SERIALCOMM`. They reverse registry enumeration order to reproduce original combo insertion. Existing native combo helpers insert this returned list in index order and select index zero at startup and dropdown refresh; no native/worker source changes were needed.

A separately authorized usability correction prefers a **single unambiguous USB serial adapter** in that registry list, using installed `serialport`/pyserial device metadata. This is not original auto-probing and does not verify attached servo identity. No fixed COM number, manufacturer, or vendor/product ID is used. Zero or multiple matching USB adapters retain the original reversed order. Stale metadata for a removed adapter is ignored; the list is recomputed on each call. Metadata errors retain original order. No port is opened or sent data.

Missing/inaccessible registry keys return an empty list. Enumeration errors stop the list and preserve already read entries. Non-string, empty, or unreadable values are skipped. Rust uses UTF-16 registry APIs and resizes buffers after ERROR_MORE_DATA; Python winreg manages value storage. Both close registry handles. The original fixed 25-byte buffer/truncated-data behavior is intentionally not reproduced. Non-Windows paths retain the existing serial-library sorting/deduplication behavior.

## Original evidence and observed gap

Retained original SHA-256: `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`.

- `application-code/functions/0x415950.c`: RegOpenKeyExA and sequential RegEnumValueA (0x4159e1); RegCloseKey at 0x415a70.
- `0x405570.c`: startup sends CB_INSERTSTRING (0x14A), insertion index 0 at 0x4059a9; CB_SETCURSEL zero at 0x4059ca.
- `0x405d00.c`: refresh resets contents, inserts each value at index zero at 0x405d60, then selects zero at 0x405d83.
- Both port combo resources have style `0x50210102`, which includes CBS_SORT. CB_INSERTSTRING uses the explicit insertion index and does not perform CBS_SORT insertion ordering. The reconstruction's helper also uses CB_INSERTSTRING with explicit increasing indices.

The current machine's measured RegEnumValueA and winreg.EnumValue orders are both **COM5, COM3, COM6, COM4, COM7**. Thus static original insertion implies **COM7, COM4, COM6, COM3, COM5**, selected COM7. Previous reconstruction sorted numerically and selected COM3. Neither rule alone explains the user's observation that the original selected the servo's COM5 on an earlier run; registry enumeration order can change and no original UI was measured in this task. This gap was reported before implementation decisions. Do not attribute USB preference to the original executable.

## Current machine result

Both actual revised implementations returned **COM5, COM7, COM4, COM6, COM3**, so index zero selects COM5. Metadata identifies only COM5 as USB-SERIAL CH340 (VID 1A86, PID 7523); the other four entries are Bluetooth/unknown to Rust's library. The code matches USB type metadata, not those IDs. It has selected the sole USB adapter; it has not automatically confirmed an SCS215 or ID 9.

Raw current registry records, metadata, source hashes and timestamp: `port-order-local.json`. Actual Rust enumeration and choice are printed in `port-order-tests.txt`; Python was called directly without creating a bus.

## Validation

`cargo test --manifest-path FD_rust/Cargo.toml --release protocol:: -- --nocapture`: **11 passed, 0 failed, 97 filtered out**. Two new Rust tests cover original ordering, preserved labels, skipped invalid values, partial-error/empty handling, absent real registry subkey, unique/duplicate USB metadata, multiple adapters, stale metadata and an empty list. The live read-only listing is captured in the same log.

`python -m unittest FD_python.tests.test_protocol -v`: **20 passed**, including seven new enumeration tests. These cover the same order/selection rules, missing and denied keys, close-on-error, current-list hotplug simulation, metadata failure, and a mocked non-Windows fallback. The command used no physical bus; existing transport tests use scripted ports.

No Linux executable was built; the non-Windows Python branch was exercised with mocks and Rust's existing cfg(not(windows)) body was preserved. No full application suite or final release build was run by this subtask after these edits. The parent agent owns full-suite validation, delivery build/copy, and UI/status work. No hardware, original process, desktop or Frida access occurred.
