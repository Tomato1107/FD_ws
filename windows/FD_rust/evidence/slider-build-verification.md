# Slider completion wakeup verification — 2026-11-16

## Result

The complete release-mode Rust suite passed: **101 passed, 0 failed, 0 ignored, 0 measured, 0 filtered out**. The production release build succeeded. Tests took 1.17 seconds after compilation; the release build completed in 2.90 seconds. The test compiler reported 9 existing unused-code warnings; the production compiler reported 12 unused-code warnings. There were no build errors.

Commands:

```powershell
& ./FD_rust/build.ps1 -Test
& ./FD_rust/build.ps1
```

Test log: `slider-full-tests.txt`. Build log: `slider-build.txt`.

## Defect reproduced and fixed

The previous implementation posted `WORKER_READY = WM_APP + 1` and had a later match arm for it, but `dialog_proc` rejected that message in its early whitelist. Therefore the previous Rust implementation still depended on `WM_TIMER` for event draining.

The regression added to `native::tests::both_language_dialogs_create_all_controls_and_accept_native_notifications` uses both real hidden native language dialogs and the real worker. It queues `Command::Close` with no serial bus open, retrieves only posted `WORKER_READY` messages using `PeekMessageW`, delivers the message to the actual window callback, and requires `busy` to clear. It does not deliver `WM_TIMER` during this check.

Before the production fix, the regression failed with `WORKER_READY was filtered before drain`; see `slider-wakeup-before.txt`. The production fix adds `WORKER_READY` to the existing `dialog_proc` whitelist. The regression and all 100 other tests now pass. This verification step changed only that production whitelist and its native regression test; it did not modify protocol or device conversion code.

## Lifecycle review

- The worker queues `Event::Done` before it invokes the notifier. The notifier calls only asynchronous `PostMessageW` and never executes UI state changes on the serial worker.
- The message handler uses the existing `RefCell` reentry guard and accepts completion messages only for the main window. The same drain path dispatches the latest pending motion.
- Worker completion publishes `finished` with release ordering after the session and serial bus have dropped. The UI loads it with acquire ordering before destroying its window.
- Normal shutdown and initialization failure clear the notifier before `DestroyWindow`. The notifier mutex makes detach wait for an active callback to return, so there is no later callback targeting a destroyed window on those paths.
- The existing 33 ms timer remains a fallback if message posting fails or a nested modal/reentry guard skips a notification. No worker-side `SendMessage` is used. The regression uses `SendMessageW` only on its test UI thread to deliver the captured posted notification.

## Built artifact

- Host path: `F:/HT_workspace/ida_ws/FD_rust/target/release/FD_rust.exe`
- Workspace alias path: `/home/uce27b180/workspace/FD_rust/target/release/FD_rust.exe`
- Size: 1701888 bytes
- SHA-256: `2e36e092a26215b89abfc90a9009bd1e77f6cad05716574e300d09efb0af0681`
- File modification time UTC: `2026-11-16T07:31:00.280004+00:00`

Source and artifact hashes are saved in `slider-build-identity.json`. No delivery executable was copied and `DELIVERY.json` was not updated by this verification step. The parent agent owns final delivery promotion.

## Limits

No COM5 or other physical serial port was opened. No Frida session or original FD executable was launched. The native tests create hidden Windows dialogs and use local mocks where applicable; they are not physical-device acceptance tests. This result proves completion-message delivery and suite compatibility, not acoustic improvement, real motion timing, full original-product parity, or all-device firmware compatibility. Existing active serial work can still delay pending movement. Original protocol-only runtime calls bypass the original UI and cannot measure this UI delay.
