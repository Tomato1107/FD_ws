# File dialog and action message review — 2026-11-16

Review only. No implementation files edited. Source snapshot inspected: file_dialog.py, action_messages.py, native.py, validation.py, tests/test_file_dialog.py, tests/test_action_messages.py; connected catalog.py/worker.py/parameters.py and packaging build.ps1/FD_python.spec. Ponytail full principles applied. Original evidence: ORIGINAL_ACTION_MESSAGES.md and original-action-messages.json.

## Findings

1. **[P1] Unlimited or one-sided parameter bounds prevent saving valid values.** `FD_python/native.py:234` eagerly constructs `value < register.min` and `value > register.max` before the `limit != -1` check. Real `Catalog.parse` maps `-1` and empty bounds to `None` (`catalog.py:192..195`). Therefore Save raises `TypeError` whenever either bound is absent. Reproduced through `Native.command` using original SC major 3 profile, register 9 最小角度限制, min=None, max=None, value=0: `'<‘ not supported between instances of 'int' and 'NoneType'`; zero worker commands were posted. Original Chinese assets contain affected writable registers across all protocols: SC 10 profile/register entries, PWM 1, Modbus 53. Fix by checking `limit is not None` before evaluating the comparison; retain correct original -1 sentinel handling at catalog parsing. Add tests from real tables for both missing bounds and each one-sided bound, plus finite bounds. Current test uses only ID with finite 0..253 bounds.

2. **[P2] Import incompatibility never reaches its recovered original message.** `FD_python/action_messages.py:19` maps every failed import to `parameter_import_failure`; `parameter_import_mismatch` is loaded and tested only as a literal. `parameters.validate_identity` raises the compatibility error at `parameters.py:195`, which worker forwards as a generic failed result, so a wrong-model XDAT/MDAT shows 参数载入失败 plus an English diagnostic rather than the evidenced `参数不适配当前舵机请更换参数文件` / original English equivalent. ORIGINAL_ACTION_MESSAGES.md distinguishes helper return 2 (mismatch) from return 1 (failure). Fix by propagating an explicit mismatch category from the relevant compatibility checks, then map that category in outcome; do not classify transport or partial-write failures as mismatch. Coordinate with the agent editing parameters.py/rs.

## Checks completed

- `python -m pytest FD_python/tests/test_file_dialog.py FD_python/tests/test_action_messages.py -q -p no:cacheprovider`: **5 passed**. PYTHONDONTWRITEBYTECODE=1. Real COM configuration occurred without Show. Cancellation/success/error paths use stubs. No file dialog or MessageBox was shown.
- COM ABI review: CLSID/IID bytes_le, HRESULT width on this Windows Python, IFileDialog vtable indexes (Show3, SetFileTypes4, SetFileTypeIndex5, GetFileTypeIndex6, SetOptions9, GetOptions10, GetResult20, SetDefaultExtension22), IShellItem GetDisplayName5 and SIGDN_FILESYSPATH match the interfaces. Successful/S_FALSE COM init is balanced, failed incompatible initialization is not uninitialized, dialog/shell references and returned string memory are released in finally paths.
- FileDialog owners are the correct parameter/firmware pages. Cancellation returns None and every exit restores cwd. Real GetOptions verifies 0x4a; filter index is 1. No modal navigation/default-extension behavior was exercised, so this is not dialog acceptance.
- `pending_action` follows the sole nonquiet queued command. UI queue rejects busy/closing; direct post call sites use quiet worker commands (page, poll, sequence_update) or shutdown. The worker emits done only for nonquiet commands. No additional result misrouting bug was established in the reviewed call chain. Failure diagnostics remain appended intentionally; upload success and export success suppress original-style custom popups.
- Packaging build.ps1 and FD_python.spec include the complete assets directory, including action_messages.json; imports are direct. validation.smoke checks COM configuration and asset loading. The new packaged binary itself was not built or run during this review.

## Boundaries

No live network, UART, bootloader transfers, registry writes, or desktop automation. Hidden native controls were instantiated for the TypeError reproduction and the existing focused test. No claim of complete modal appearance, original runtime behavior, or full hardware parity.

## Parent fixes after review

Both findings are fixed. Python now checks Optional bounds before comparison; regression uses the original SC profile register 9 and tests absent, one-sided and finite bounds. Complete XDAT/MDAT compatibility failures carry FD_PARAMETER_MISMATCH; UI shows the recovered mismatch message plus preserved details. Other failures remain generic, and malformed identity is not classified as a compatibility mismatch. Cached-ID guard uses the actual list selection index, matching the Rust integration. Final suite counts are recorded in DELIVERY.json and full-tests.txt after packaging.
## Independent fix recheck — 2026-11-16

Re-read current source and reran `python -m pytest FD_python/tests/test_file_dialog.py FD_python/tests/test_action_messages.py -q -p no:cacheprovider`: **8 passed in 0.68 s**. No modal Show was called. The added real-profile and one-sided-bound cases pass; native.py now checks `limit is not None` before comparing. The original P1 is closed for the reviewed path.

Also executed a no-I/O check that constructs complete SC XDAT and Modbus MDAT fixtures, changes each model identity, calls import_plan, and routes the actual exception through action_messages.outcome. Both produce the original incompatibility message, preserve detail, and omit the internal FD_PARAMETER_MISMATCH marker. The original P2 is closed for the reviewed identity mismatch path. No new actionable defect found in this focused recheck. This is source/test verification, not packaged or modal/hardware acceptance. No source edited.
