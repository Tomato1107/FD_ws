# Parameter editor GUI checks — 2026-12-06

The checks used a real eframe window, X11 mouse/keyboard input, the production worker, and `../../../releases/0.1.3-native-candidate/evidence/serial_peer.py`. Only a Linux PTY was opened. No hardware compatibility or physical torque claim is implied.

`evidence/result.json` identifies the installed final binary and scope. Screenshots 16–20 are from the final installed release. Screenshot 02 is the original 0.1.3 reproduction. Screenshots 10, 11 and 14 are from the preceding candidate, before adding submission validation to preserve the selected device on an invalid value. These earlier checks cover permission controls and duplicate-ID rejection, not the final invalid-value recovery behavior.

## Environment and reproduction

- Ubuntu 22.04.5, private Xvfb `:98`, screen 1280×900, application client 1180×820, Chinese and English.
- The original independent peer creates `/dev/pts/...` and simulated IDs 1/STS3215 and 2/STS3040 (plus other protocol fixtures).
- A separate XDG config directory contains that PTY, 1000000 baud, timeout 100, scan range 1–2, poll interval 50 ms. All parent directories must not be group/world writable.
- `pty_modem.c` is compiled with `cc -shared -fPIC -Wall -Wextra -Werror pty_modem.c -ldl -o pty_modem.so`. It supplies only missing modem-pin ioctl responses on PTYs. It is preloaded only into the test process, never installed into the launcher.
- `ui_driver.py` is an internal mouse/keyboard/screenshot helper. `FD_TEST_DISPLAY` and `FD_TEST_OUTPUT` select the isolated test display and evidence directory. GDK uses X11. Focus the FD test window using `xdotool windowfocus` before typing; bare Xvfb has no window manager to supply focus automatically.
- Always close the app's serial connection before terminating a test process; abrupt termination can retain PTY exclusive mode until the peer is restarted.

## Executed cases

1. Original: click address 5's value. No row selection; Save remains disabled (02).
2. Fixed Chinese: click the value for address 9, double-click, type 123, wait through polling. No write before Enter. Enter sends address 9 = `7b00`; device re-identification and parameter reads follow.
3. Fixed Chinese: click address 21's name, type 45 in the right editor, Save. Peer memory and displayed value both become 45.
4. English: read-only and default-only values cannot send writes with restricted editing disabled. Enabling Edit defaults enables that editor (10/11).
5. English: attempting ID 2 when ID 2 was found sends no writes and displays the duplicate-ID error (14).
6. Final installed release, English: type 255 into address 21 (range 0–254). No writes; row, device and draft remain (16). Correct to 47, wait through polling (17), Enter. Peer memory and table show 47 (18), without reselecting the device.
7. Final installed release, Chinese: select address 21 by its name, type 48 in the side editor, wait through polling (19); assert no writes before Save. Save, then verify peer memory and displayed readback = 48 (20).

EPROM writes intentionally include the existing torque-disable/unlock/write/relock sequence. The excerpts retain actual adjacent request/reply frames; they are not fabricated command traces. The full session log remains under `/home/tomato/.cache/fd-ubuntu-build/validation-20261206/peer/` on this machine.

`ubuntu-check.log` records fmt, Clippy and 106 tests. `windows-python-portable.log` records 103 Python tests; the Windows-only GetTempPathW test and native UI suites were not run here. This run used the local Xvfb display, not an independent Ubuntu desktop guest.
