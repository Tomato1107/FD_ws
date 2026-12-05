# Rust native control repaint fix — 2026-11-16

## Confirmed mechanism and change

`native.rs` starts its33 ms fallback timer at line473. `WM_TIMER` and the worker wakeup message call `drain` (line1677); `drain` calls `update_enabled` even with no new worker event (line1407). That method rewrites six button labels on each pass. The previous `text` helper sent SetDlgItemTextW unconditionally, causing WM_SETTEXT even when text was identical.

Changed only `FD_rust/src/native.rs` implementation and its focused hidden-control regression:

- `text` (line36) reads current control text and sends SetDlgItemTextW only when the requested text differs.
- `enabled` (line67) reads current IsWindowEnabled state and calls EnableWindow only when it must change. Missing handles are skipped.
- There is no remembered cache. External control changes are observed on the next update. Resource templates, layout, fonts, tab handling,33 ms timer, WORKER_READY wakeup, queue handling, pending motion, protocol and device code are unchanged.

## Measured before and after

The regression creates the real original-template main window and pages hidden, subclasses their child controls to count WM_SETTEXT/WM_ENABLE, then sends100 actual WM_TIMER messages with unchanged idle state. It never opens a serial port or file dialog.

|100 unchanged timer drains|Before|After|
|---|---:|---:|
|WM_SETTEXT delivered to child controls|600|0|
|WM_ENABLE delivered to child controls|0|0|

Windows already suppressed same-state WM_ENABLE notifications in the before measurement; the helper now avoids the redundant EnableWindow calls themselves. Do not describe this as600 fewer enable messages.

The same regression verifies a changed connected-state label becomes Close, direct external text edits are corrected, repeated identical text is skipped, and true enabled-state transitions still deliver their notifications. Logs: `flicker-before-test.txt` (intentional failing reproduction) and `flicker-after-test.txt` (passing correction). Test name: `native::tests::unchanged_timer_state_does_not_rewrite_controls_but_changes_still_apply` at native.rs:1930.

## Other paint paths and original comparison

Feedback numeric/status fields use the shared text helper and now skip identical strings as well. Plot invalidation remains attached to new feedback samples, user scrollbar/curve operations and related state changes; a new sample still advances the time history even when its numerical value repeats. Progress invalidation remains attached to progress events. Parameter list-cell writes occur on Parameters events, not an empty timer drain; they remain unchanged in this minimal fix. This review did not establish their contribution to the reported drag flicker.

Retained REA/IDA evidence shows original `0x40e880` uses a100 ms parameter timer (`timeSetEvent(0x64)` at0x40e89e); `0x40e130` calls table rendering after the protocol-specific success gate. Original `0x4098f0` uses SetWindowTextA for status at0x409920, and `0x40b010` writes list cells at0x40b35c/0x40b46c. The original evidence therefore does not justify claiming the original never repeats text paints or is visually flicker-free. The measured defect above is the rebuild's unconditional six-label rewrite during empty timer drains.

## Verification and artifact

Commands completed:

```powershell
cargo test --offline --manifest-path FD_rust/Cargo.toml native::tests::unchanged_timer_state -- --nocapture
& './FD_rust/build.ps1' -Test
& './FD_rust/build.ps1'
```

Focused regression:1 passed after the fix. Complete release test suite: **102 passed,0 failed**. Release build succeeded with existing unused-code warnings. Logs: `flicker-full-tests.txt`, `flicker-release-build.txt`. Full suite retains original resource/control assertions, worker completion wakeup checks, pending-motion behavior, protocol and file tests.

Built artifact: `F:HT_workspaceida_ws/FD_rust/target/release/FD_rust.exe`

- Size:1699328 bytes
- SHA-256:`578474beb7ed43653fa895c42681e6d0ed0e9a56caa1880cf24cd3889d7b9725`
- native.rs SHA-256:`8bade73e80cb8128ace381582a3363ab52705b2e7ecd9d9549f1243d3bdde289`

No delivery executable was copied and DELIVERY.json was not changed. Parent owns promotion of this build.

## Limits

No COM5, other hardware, Frida, original FD runtime, or desktop automation was used. Hidden native control messages establish removal of redundant updates; they do not establish actual user-visible dragging quality. The known desktop service failure (`os error5`, access denied) prevents screenshot/drag acceptance here. Impeccable optimize/craft-floor guidance was applied as a narrow Operate-surface refinement; parent had already loaded project context. No visual redesign was made.
