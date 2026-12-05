# Search-time selection worker integration — 2026-11-16

## API and ownership

Rust Worker adds `pub scan_selection: Arc<Mutex<Option<u8>>>` and `pub fn request_scan_selection(&self, id: u8)`. Native test Worker literals must initialize the field with `Arc::new(Mutex::new(None))`; parent has done so. The worker and its private Session share this mailbox. Session also receives the persistent shutdown flag.

Python Worker exposes `request_scan_selection(id)`. Its `_ScanSelection` mailbox uses a Lock and one latest-value slot. Worker and Session share that object; Session's existing three-argument constructor remains valid. The method accepts IDs 0..253 and ignores requests after cancellation/shutdown.

Changed in this subtask: `FD_rust/src/worker.rs` (including its test module), `FD_python/worker.py`, and `FD_python/tests/test_worker.py`. No native or protocol files were edited. Parent owns UI integration and final release work.

## Behavior

A scan clears stale mailbox contents, clears old device/result state, and disables all background polling, communication tests, and sequences. Before each next probe, the worker takes the most recent requested ID. Only IDs already present in both found/known maps are accepted. It installs the cached device, matching protocol and already loaded catalog, clears parameter cache/failure state, and emits Device. It does not emit Done, perform another identification, send motion/torque, or read parameters. All probe calls remain synchronous on the sole serial worker. Requests overwrite the one slot; no UI thread owns or accesses the serial bus.

The last scan boundary also consumes requests made during the final probe. A selected protocol is restored after subsequent probes change bus.protocol. At successful end, only the current page's feedback/parameter polling is enabled, with a fresh last-poll timestamp. No click means no automatic selection and no polling. Cancellation/shutdown stop additional probes, discard pending choices, preserve an already applied selection, restore its bus protocol, and leave polling disabled. Close/Open/normal Select also clear stale requests. Search result is the original language-specific Stop/停止; normal Select retains Select ID:n/选中ID:n.

A click arriving after the final boundary is deliberately handled by the parent's native pending_scan_selection fallback after scan Done. That UI path queues normal Select on this same worker only if the requested ID was not already selected and cancellation is not active. There is no competing worker-loop late-selection handler. This subtask tests the final-probe boundary, not the parent's UI fallback. Scan-time cached selection does not call the ordinary PWM page-entry torque helper; it performs no extra I/O during the scan.

## Validation

- `cargo test --manifest-path FD_rust/Cargo.toml --release worker::tests -- --nocapture`: **24 passed, 0 failed, 91 filtered out**; 8 existing unused-code warnings. Log: `FD_rust/evidence/search-selection-tests.txt`.
- `python -m unittest FD_python.tests.test_worker -v`: **30 passed**. Log: `FD_python/evidence/search-selection-tests.txt`.

Rust additions test all three pages and both languages, continued discovery after a selection, latest request at the final boundary, cached protocol/catalog restoration, no implicit choice, stale request clearing, cancellation and persistent shutdown, original bilingual normal-selection results, and the mailbox API. Scripted serial peers observe no selection-triggered I/O. Production scan loop is exercised through an injected identity function; all existing transport tests remain passing.

Python additions cover the same state transitions and explicit no-call assertions for identify, feedback, parameter reads, motion and torque during scan. A real Worker thread with mocked identity calls is paused in its second probe; the UI-side request is applied before the third probe without changing thread ownership. The test confirms all probes use one worker thread, no duplicate identification, and only the ordinary scan completion emits Done. The obsolete cancelled-string expectation was corrected to 停止, with both language results checked in new tests.

No physical port, Frida, original program or external UI was used. These are scheduler/protocol mock tests, not real-device or visual acceptance. No final release build, delivery copy or full-application test suite was run by this subtask; parent owns those steps.
