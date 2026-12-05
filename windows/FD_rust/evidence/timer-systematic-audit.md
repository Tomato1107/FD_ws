# Rust native refresh audit — 2026-11-16

## Scope and result

The shipped entry point is `src/main.rs`, which calls `native::run()`. `Cargo.toml` builds that entry point and does not depend on eframe. Old eframe implementation files under `evidence/legacy` are excluded from this audit because they are not compiled into this executable.

The active UI uses the original dialog resources. `Native::init` starts a 33 ms fallback timer. Both `WM_TIMER` and `WORKER_READY` call `Native::drain`. This audit covers that call chain, all worker-event text/list/progress updates in `drain`, and all explicit plot/progress invalidation sites in `native.rs`. It does not establish full application equivalence, actual desktop dragging quality, or hardware behavior.

Only `src/native.rs` implementation/tests were changed. Python, worker scheduling, protocol code, resource templates and delivery copies were not changed by this task.

## Confirmed changes

|Path|Previous behavior|Current behavior|
|---|---|---|
|Parameters → update_parameter_values → list_cell|Every reported parameter event rewrote every value cell|Read the actual cell with LVM_GETITEMTEXTW; send LVM_SETITEMTEXTW only when UTF-16 contents differ|
|Progress event|Every event set the two model values and invalidated progress|Only a changed `(done, total)` pair updates the drawing model and invalidates progress|
|Device event for a newly discovered ID|Built device rows inside the insertion branch, then built them again after selection|Build the device list once after setting selection; rebuild parameter rows once|
|SequenceStopped|Wrote `Step`, then the end-of-drain update wrote the original label `Setp`|Set sequence state to None and let the shared end-of-drain update write the final labels once|

The list comparison reads one extra code unit beyond the proposed value. This distinguishes a longer existing string that begins with the same prefix. Tests cover an externally changed value, non-ASCII/surrogate-pair text and empty text. The helper does not maintain a stale value cache or delete rows during parameter refresh.

All six native explicit invalidation sites now call a small `invalidate` helper. In a release build it only calls the same `InvalidateRect(h, null(), 0)`. Test builds additionally count calls by handle. The hidden windows do not provide a useful GetUpdateRect signal: an initial experiment observed no retained update region even after a real invalidation. Therefore the report uses explicit invalidation-call counts, not paint messages, dirty-region measurements or visible repaint claims.

## Complete active refresh-path review

|Path|Assessment|
|---|---|
|Empty drain → update_enabled|Six labels use the existing live-control `text` comparison; enabled flags use IsWindowEnabled before EnableWindow. No unchanged write messages in the tested matrix. These helpers still make Win32 reads.|
|Closing drain|Checks worker completion, detaches wakeup, kills the timer and destroys the window only when the worker finishes. No periodic text/list rewrite.|
|Pending import|Takes the pending item once when idle, asks the existing import confirmation, then queues the operation. No periodic reimport.|
|Pending motion|Takes the latest pending motion once, only when idle on the debug page with a connected selected device. Existing coalescing/wakeup tests remain passing.|
|Opened / Closed / DeviceCleared / Found / Device / IdChanged|Discrete connection/selection events. Necessary list rebuilding and device initialization remain. Removed only the confirmed duplicate build within a single Device event.|
|ConnectionSettings|Discrete combo selection changes after device/connection changes; not called by an empty timer drain.|
|ScanProgress / ParameterStatus / FirmwareMessage / Notice / CommunicationStats|Use the same text helper. Repeated identical events were tested: no repeated write messages. A Notice while catalog checking still accumulates the supplied message as before.|
|Parameters|Replaces the reported value map, compares actual list values, updates changed cells only.|
|Feedback|Numeric/status text skips equal strings. Every newly delivered feedback still appends a sample and invalidates the plot, including repeated numeric values. Recording, limits and failures retain their existing behavior.|
|Firmware / ParameterFile|Discrete loaded-artifact events; firmware state is retained and pending parameter import is consumed once.|
|Progress|Only changed done/total invalidates. Starting a new Upload still explicitly resets progress to 0/100 and invalidates it. That is a new-operation transition.|
|SequenceStopped|Only changes sequence state; final labels/enable state come from update_enabled. Repeated stop events issue no redundant writes.|
|Done / Error|Operation completion/error handling remains. Status uses the shared text helper; existing modal completion/error dialogs and catalog failure title update are discrete actions, not empty-timer refresh.|
|Plot invalidation outside Feedback|User curve changes, clear-history action and plot scrollbar/scale operations still request a plot refresh. No timer-only invalidation was added.|
|Checkbox / trackbar sets|Initialization, selected-device range initialization and user mode/motion actions. Empty timers do not send BM_SETCHECK or trackbar-set messages. Necessary Device/mode messages remain and are tested.|

## SequenceUpdate decision

`drain` continues to read live motion controls and send `SequenceUpdate` while a sequence is active and the UI is not busy. `worker.rs::Session::execute` handles this command by calling `check_sync` and replacing only `r.config.motion`, `r.config.mode` and `r.config.ids`. `check_sync` reads the selected/known-device maps and validates compatibility. Neither function performs a serial exchange. The command is classified as quiet in `worker::run`, so successful updates do not generate Done feedback.

The separate `now >= r.next` worker scheduling branch is what calls `device::motion`. SequenceUpdate does not reset `next`, sequence position, direction or delay. A configuration command can therefore be followed by a scheduled movement when its deadline is due; the configuration command itself does not force one.

No new deduplication cache was added. This preserves edits made while the sequence runs. Tests verify speed changes from 321 to 654 and the Deferred mode are present in the next captured configuration command. For each active sweep/step matrix case, 100 timer calls produce 100 configuration commands and zero control-write messages or explicit plot/progress invalidations. This is not a claim of zero timer work or zero background serial traffic while motion is active.

## Measured before and after

Real hidden Win32 dialogs from the resource templates were created and their child controls subclassed. The worker was replaced by test channels for the new tests; no port was opened. Counters are class-aware to avoid interpreting overlapping WM_USER values as trackbar or list-view messages on other control classes.

Each of the three pages was tested in idle, connected, searching, moving, sweep, step, testing and uploading state. After one stabilizing drain, each case received 100 actual WM_TIMER messages: **24 cases, 2,400 timer messages**. All cases produced zero WM_SETTEXT, WM_ENABLE, BM_SETCHECK, trackbar set, LVM_SETITEMTEXTW and LVM_DELETEALLITEMS messages, and zero explicit plot/progress invalidation calls. Some page/state combinations are deliberate stress combinations; normal page switching stops sequences/testing.

|Regression measurement|Before this audit's fixes|After|
|---|---:|---:|
|First parameter report with one changed cell in the 57-row fixture|57 cell writes|1|
|100 identical parameter reports|5,700 cell writes|0|
|One subsequent changed value|57 cell writes|1|
|100 identical progress pairs|100 explicit invalidations|0|
|New Device event list clears, both lists combined|3|2|
|New Device event list-cell writes in the fixture|230|229|

The first failing test run also established that GetUpdateRect was unsuitable for hidden-window measurement. The retained `timer-systematic-before-tests.txt` was rerun with the call counter and intentionally fails on the redundant-write assertions; it reports 103 passed and 2 failed before the production fixes. It is reproduction evidence, not the final test result.

Additional passing checks establish: changed progress total repaints even with the same numerator; repeated feedback adds a history sample and requests exactly one plot invalidation while writing no repeated text; repeated status/statistics messages do not rewrite controls; a Device event still sets three checkbox states and two trackbar values; mode changes still set the appropriate radio buttons; SequenceStopped writes the final step label once and repeated stop events write nothing.

## Original comparison boundary

Retained REA/IDA pseudocode in `evidence/application-code/functions` establishes these original call sites:

- `0x40e880.c`: parameter timer uses `timeSetEvent(0x64)` at 0x40e89e, or 100 ms.
- `0x40e130.c`: table rendering follows the protocol-specific read-success gate.
- `0x4098f0.c`: status uses SetWindowTextA at 0x409920.
- `0x40b010.c`: list values use SetItemText at 0x40b35c and 0x40b46c.

These are previously retained static observations from the original artifact with SHA-256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`. They do not prove that the original avoids all repeated updates or that it never visibly flickers. This task did not run or instrument the original again.

## Validation and build identity

Completed commands:

```powershell
& './FD_rust/build.ps1' -Test
& './FD_rust/build.ps1'
cargo test --manifest-path FD_rust/Cargo.toml --release native::tests:: -- --nocapture
```

The full release test suite passed: **105 passed, 0 failed**. The native count capture passed: **7 passed, 0 failed, 98 filtered out**. The optimized release build succeeded with existing unused-code warnings. Logs:

- `evidence/timer-systematic-full-tests.txt`
- `evidence/timer-systematic-native-counts.txt`
- `evidence/timer-systematic-release-build.txt`

Artifact: `FD_rust/target/release/FD_rust.exe`, **1,698,816 bytes**.

SHA-256: `d32ca2dc9ac4965002b475ef69b45e8360c593f048f312daed71faaa081638f2`.

`src/native.rs` SHA-256: `cba1f7518f01d6021590a0a06e49be544203ab834e645805cad92d9f365d68ef`.

No delivery executable was copied and no DELIVERY.json was changed. The parent task owns promotion. No hardware, COM5, Frida, original UI or desktop automation was used. Actual user-visible dragging and original-versus-rebuild native acceptance remain outside this test result.
