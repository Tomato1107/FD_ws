# Transport latency investigation — read-only product audit

The existing COM5 capture does **not** show a material Rust backend latency regression: comparable 100 × 17-byte feedback reads average 1.960 ms in original FD and 2.005 ms in Rust. Original timing resolution is 1 ms, so their 0.045 ms average difference cannot support a precise overhead estimate. Python averages 4.012 ms for its 100 feedback reads. Rust does add an unnecessary per-frame flush compared with the original serial path, and that flush is outside the write deadline. This is a confirmed code difference and a reproducible simulated deadline issue, not an established cause of the reported motor sound.

Scope: no COM5 access, no serial handle opened, no original process launched, no Frida or UI calls, no servo movement. Product source was read only. Saved live evidence was produced by the parent; all new execution here used a scripted SerialPort. Source/evidence hashes are retained beside this report.

## 1. Exact send path

| Implementation | End of frame write | Evidence |
|---|---|---|
| Original FD | `0x415410` calls synchronous `WriteFile(..., lpOverlapped=NULL)` and returns bytes written. SC frame generator writes header, payload and checksum through wrappers. Post-send virtual slot is a no-op. | REA files `0x415410.c`, `0x415B00.c`, `0x415DB0.c`; raw vtable VA `0x455A14` slot +16 = `0x401000`, bytes `C3 CC ...` |
| Rust | `Bus::write_raw` handles partial writes and `Interrupted`, then unconditionally calls `SerialPort::flush()`. Cached serialport 4.10.1 `windows/com.rs:255` implements it with synchronous `FlushFileBuffers(handle)`. | `FD_rust/src/protocol.rs:411`; cached crate `windows/com.rs:237..259` |
| Python | pySerial 3.5 writes through overlapped WriteFile + blocking GetOverlappedResult. FD `write_raw` then polls `out_waiting` (ClearCommError → COMSTAT.cbOutQue), sleeping up to 1 ms when queued bytes remain. | `FD_python/protocol.py:255`, installed pySerial `serialwin32.py` |

The original executable **does import FlushFileBuffers**, so no whole-binary absence is claimed. The traced serial WriteFile wrapper and actual SCServo post-send vtable do not call it. `transport-original-postsend.json` records the raw bytes, real entries and imported flush names. Removing a call to FlushFileBuffers is not the same operation as purging output; queued bytes must not be discarded.

Windows documents that FlushFileBuffers on a communications device flushes the transmit buffer. The synchronous serial flushing operation is subject to flow control and is not bounded by COMMTIMEOUTS write timeouts. References: [FlushFileBuffers](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-flushfilebuffers), [PurgeComm remarks](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-purgecomm). These API references describe general Windows semantics; no CH340-driver-specific latency was measured by this worker.

## 2. Exact COM timeout differences

Tuple order: ReadIntervalTimeout, ReadTotalTimeoutMultiplier, ReadTotalTimeoutConstant, WriteTotalTimeoutMultiplier, WriteTotalTimeoutConstant.

| Implementation | Positive timeout T tuple | Effect |
|---|---|---|
| Original `0x415480` | `(0, 0, T, 0, T)` | A requested read waits for its requested count or total T. Each ReadFile call gets T. |
| Rust serialport 4.10.1 | `(MAXDWORD, MAXDWORD, T, 0, T)` | Return queued bytes immediately; when empty, wait for first byte or T, then return. `read_until` must aggregate partial reads. |
| Python pySerial 3.5 | `(0, 0, read_T, 0, write_T)` for the configured positive timeouts/no inter-byte timeout | Wait for requested count or read_T. FD updates the remaining read/write deadlines around calls. |

Original configure `0x415530` uses `requested_ms + floor(1,408,000 / baud)`. Rust/Python open use the same allowance. For 1,000,000 baud and requested 25 ms, T = 26 ms. Original `0x415480` direct timeout setting uses its argument without the baud allowance; both reconstruction `set_timeout` functions similarly set an effective value.

Rust read timeout values are truncated to integer milliseconds by the crate and clamped below MAXDWORD; the FD wrapper enforces a minimum of 1 ms. Each `read_until` iteration sets remaining timeout then restores the configured timeout. With a complete queued SC reply, the wrapper normally makes three reads (FF, FF, rest), hence up to six SetCommTimeouts calls. More partial results can add calls. Original SC read requests FF, FF, three header bytes, payload, checksum separately with static T, so neither call count nor timeout profile alone predicts measured performance.

The special Rust MAXDWORD tuple is valid Win32 behavior, not an obvious bug. It differs from original timing on fragmented/incomplete streams. There is no evidence here that changing it improves COM5 sound or response, so the proposed correction does not change it. See [COMMTIMEOUTS](https://learn.microsoft.com/en-us/windows/win32/api/winbase/ns-winbase-commtimeouts).

## 3. Deadlines and overhead

- Original: each synchronous ReadFile/WriteFile gets the configured COM timeout. Header search `0x415CC0` has no whole-frame deadline; a continuing noise stream can prolong it. This is distinct from observed fast valid replies.
- Rust: `write_raw` checks elapsed time before each write, but each write retains the full port timeout. The final write and final flush have no post-call deadline check. `flush()` can block without an application deadline. Response timeout starts only after write_raw returns, so an overlong flush can still be followed by a successful reply. A single blocking OS call cannot be preempted by the current elapsed-time check.
- Python: each write receives the remaining write timeout, and output-queue polling uses the same deadline. The remaining read deadline applies to the complete response. Positive timeout assignment in pySerial `_reconfigure_port` also repeats SetCommTimeouts, SetCommMask, GetCommState and SetCommState, unlike the Rust timeout-only call. This is a plausible source of Python overhead, not an isolated measured attribution.

Current scripted protocol/worker peers release their reply **inside flush()** (`protocol_tests.rs:53`, worker test Peer implementation). Real peers may reply as soon as a complete frame is sent. These fixtures must be corrected before testing a no-flush implementation, otherwise they artificially make flush mandatory.

## 4. Hardware-free comparison completed

Artifacts:

- `FD_rust/evidence/parameters-check/src/bin/transport_latency_mock.rs`: scripted peer; invokes current product Bus and an evidence-only candidate copy.
- `FD_rust/evidence/parameters-check/src/transport_candidate.rs`: current protocol source with only the terminal flush chain replaced by `Ok(())`; cfg(test) sections omitted so it does not import the product fixture.
- `transport-latency-mock.json`: eight runs, four scenarios × two implementations.

All assertions passed: three-byte partial writes, one Interrupted retry, same eight-byte request and counters, response released upon completion of that request, zero-byte write rejection. The mock never opens a serial port.

Injected case: port timeout 10 ms; flush deliberately sleeps 40 ms; complete reply already queued. Current implementation completed successfully after **40.272 ms** despite the nominal 10 ms timeout. Candidate completed in **13 µs** and never called flush. In the injected flush-error case current returned `Serial flush failed`, while candidate received the already available valid reply. These are simulator results that prove the control-flow issue; they are not CH340 or motor measurements and do not establish a physical improvement of 40 ms.

Reproduce with the existing Rust environment:

```text
cargo run --quiet --manifest-path FD_rust/evidence/parameters-check/Cargo.toml --bin transport_latency_mock -- FD_python/evidence/live-com5-20261116/transport-latency-mock.json
```

## 5. Saved hardware evidence and minimal proposal

`transport-saved-latency-summary.json` was derived from the parent's saved captures, without new I/O:

| Feedback read implementation | n | Average | Median | Range |
|---|---:|---:|---:|---:|
| Original (17 bytes at address 56) | 100 | 1.960 ms | 2.000 ms | 1–3 ms, 1 ms resolution |
| Rust | 100 | 2.005 ms | 1.996 ms | 1.883–2.209 ms |
| Python | 100 | 4.012 ms | 3.943 ms | 3.520–5.028 ms |

The separate communication-test averages are Rust 2.041 ms and Python 3.565 ms (20 attempts each, zero failures). These runs use different timing instrumentation, are sequential captures and do not measure UI slider cadence or acoustic characteristics.

Minimal candidate: remove the unconditional final flush from normal synchronous Windows frame submission, leaving partial-write retry, counters, validation, RX purge, response parsing and response timeout unchanged. This matches the traced original SC serial path. No product edit was applied. Do not replace it with an unbounded drain loop. The evidence-only candidate demonstrates the change without touching live code.

Before applying globally, check caller paths that depend on output completion without an ACK, particularly firmware boot/configure/close and broadcast commands; the mock covered SC acknowledged reads only. Meaningful permanent tests should release a scripted reply on complete-request receipt, make flush panic/fail if invoked, and cover SC/PWM ACK, Modbus reply, broadcast/no-ACK and firmware entry/exchange. Retain zero-write, partial-write and Interrupted coverage. A Windows-only candidate avoids silently altering an untested platform's drain semantics.

The saved hardware capture does not establish flush as a noticeable COM5 delay. The separately confirmed UI 33 ms completion-delivery quantization in `LATENCY_FINDINGS.md` is a stronger current explanation for altered drag command cadence; it still does not prove an acoustic cause. Parent should compare command timestamps and the same motion settings after that UI correction before claiming equal sound or full timing equivalence.

Remaining unknowns: per-call FlushFileBuffers duration on this CH340 driver, physical output drain state at WriteFile return, exact UI-to-wire latency, audible comparison and firmware/broadcast behavior under a no-flush change. No product source, Cargo.toml, release binary, native UI or worker was modified in this task.
