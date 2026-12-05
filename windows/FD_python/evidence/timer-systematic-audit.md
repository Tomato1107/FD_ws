# Python periodic update audit — 2026-11-16

Scope: shipped native.py -> drain -> UI helpers. Hidden original-template Win32 controls were created in this process; no external desktop automation. The 33 ms timer remains a fallback for events and shutdown. Completion now also posts WM_APP+1 so motion completion does not deliberately wait for that timer.

## Confirmed before/after

- 100 unchanged idle timer messages delivered 600 WM_SETTEXT before the fix; zero after.
- Ten feedback events with the same numerical values delivered 90 WM_SETTEXT before; zero after. All ten samples are still added to the history and invalidate the plot because each is a new point in time.
- 100 unchanged parameter-cell updates delivered 100 LVM_SETITEMTEXTW before; zero after. Changes including a shorter value with the same prefix still update correctly.
- Duplicate progress tuples no longer invalidate the progress control. Changed progress still invalidates once.
- text and enabled compare current actual control values. No remembered cache can mask external edits. Windows already suppressed same-state WM_ENABLE notifications, but the helper now also avoids redundant EnableWindow calls.

## Coverage

The regression covers both languages × all three pages × idle, connected with selected SCS215, searching, moving, active sweep, active step, communication testing and upload states (48 cases / 4,800 timer messages); each state receives 100 real WM_TIMER messages. It counts WM_SETTEXT, WM_ENABLE, BM_SETCHECK, trackbar position/range setters, list text setters, inserts and full deletion. With state unchanged, no counted control mutation and no graph/progress invalidation occurs. State setup is a test fixture, not an executed hardware upload or sequence.

Control changes still update: connection button text, external text replacement, enabled transitions, feedback values, shorter/longer parameter text and progress. Device list rebuild occurs only on discovery, selection, clear/close or ID-change events. Slider range/position changes occur on selection or user motion actions, not empty timer messages. Repeated status labels and communication text use the shared guarded text helper. New recording rows still update their count.

update_enabled still reads actual current controls each drain; this report does not claim zero Win32 calls or zero CPU use. During an active sweep/step, sequence_update still refreshes worker configuration from live edit controls; Session.execute only assigns the motion/mode/IDs and does not send a UART frame or restart the sequence timer. Actual sequence motion uses its configured delay. Preserving this poll avoids losing edits while automatic motion runs.

Validation: three focused native repaint tests pass; complete suite 112 tests + 27 subtests. Test logs: timer-repaint-before.txt (three intended reproduction failures), timer-repaint-after.txt, full-tests-20261116.txt. The initial test instrumentation was corrected before collecting the before data; no product change was needed for those test-hook errors.

## Packaged hardware scan

python-exe-scan-after-reboot.json records the rebuilt EXE using production Open/Search handlers, production worker, actual COM5 at 1000000/NONE/25 and its own hidden native list: ID9 / SCS215, native rows [["9","SCS215"]], 15.609 seconds, no callback errors and port closed after completion. This does not reproduce the user's missing visible ID. The exact cause in that earlier running window remains unresolved. The scan-check diagnostic is explicitly invoked; normal startup and ordinary self-test never automatically open COM5.

## Limits

Desktop service still returns os error 5 after reboot. No visible screenshot, real drag recording, acoustic equivalence or complete hardware/UI parity is claimed. New feedback samples must continue painting the time axis; indiscriminately stopping that redraw would break the graph.
