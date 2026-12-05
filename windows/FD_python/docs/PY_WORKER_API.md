# Python worker API

`Worker()` starts one serial owner thread. `.post(name,*args)` enqueues a bounded command without blocking the UI (`queue.Full` if16 queued commands, `RuntimeError` after shutdown). Payloads are copied on submission. `.events` is an unbounded Queue of tuples `(event_name,*payload)`; `.cancel`, `.shutdown`, `.finished` are independent threading.Event objects. `.post('shutdown')` sets persistent shutdown even if the queue is full. Caller clears `.cancel` only when deliberately starting/resuming work; post never clears it. `finished` is set after the Bus close attempt. A close failure is reported through error before finished.

`Connection(port,baud,parity,timeout,protocol,english)` and `Sequence(motion,first,last,step,delay_ms,alternate,mode,ids)` dataclasses mirror Rust. Timeout/delay/interval are milliseconds. Imports use `FD_python.worker`; no Rust process is started or required.

## Commands

| Name | Positional arguments |
|---|---|
| open / close | Connection / none |
| scan / select | start,end / id |
| poll / response_level | on,interval_ms / on |
| move / torque / action | Motion,WriteMode,ids / on,WriteMode,ids / none |
| page / read_parameters | page_index0..2 / none |
| write / backup / restore / calibrate | address,value,allow_defaults / none / none / none |
| export / import | path / ParameterFile |
| upload / online_firmware / online_parameters | FirmwareImage / prefix / none |
| communication / clear_statistics | on / none |
| config_source / import_catalog / update_catalog | Source / folder / english |
| sequence / sequence_update / stop | Sequence / Motion,WriteMode,ids / none |
| language / shutdown | english / none |

Successful `poll`, `page`, `response_level`, `sequence_update` are quiet; errors use `('error',message)`. Other completed commands produce `('done',ok:bool,message:str)`. shutdown exits without done. Persistent shutdown prevents queued work from executing and is included in firmware cancellation even if the transient cancel Event is cleared.

## Events

| Name | Payload |
|---|---|
| opened / closed / device_cleared / sequence_stopped | none |
| notice / error | message |
| device / found | protocol,Device |
| id_changed / connection_settings / scan_progress | old_id,new_id / baud,parity / id |
| feedback | Feedback,elapsed_us,tx_bytes,rx_bytes |
| parameters / parameter_status | list[(address,value)] / int-or-None |
| firmware / parameter_file | image,filename,display / file,filename |
| firmware_message | display text without a candidate image |
| progress / communication_stats | done,total / list[Stats],tx_bytes,rx_bytes |
| done | ok,message |

`parameter_status(None)` means original localized `Timeout` / `通信超时` in1031. Keep the selected device and old table values; continue100ms nominal polling. Integer status uses original fault labels. Modbus status is obtained from the named Hardware Error Status/伺服状态 register; SC/PWM uses packet status. Statistics payloads are copied snapshots, so later samples do not mutate earlier queued events.

## Behavior and evidence

The Python scheduler covers all30 Rust command variants. Original0x40E880 starts100ms periodic parameter timer;0x40E130 all-read failure writes Timeout through0x4098F0 and returns without stopping the timer. Both Python and the narrow Rust correction now preserve this. Scheduling is serial and does not overlap transactions; slow reads can exceed100ms, and next iteration follows completion without exponential backoff.

Sweep/Step follows original timing verified in `FD_rust/docs/DEVICE.md`: Sweep sends immediately and remembers previous sweep_position; default first=0,current=0 sends last first. Step waits for first delay, adds step before sending, reverses after crossing endpoints, and preserves overshoot. Current motion/mode/IDs update while running. Cancellation stops every background source and refuses queued mutation commands; cancelled page changes update visible page state without PWM torque I/O. Entering/leaving parameter page writes PWM configured torque0/1 exactly once.

Parameter writes reidentify/readback and migrate ID maps. Failed mutations clear stale selection and report current serial settings. Imports/restores require fresh identification. Firmware mode is matched to selected protocol unless OPEN; upload progress and metadata remain native Python. Online firmware/parameter download uses backend bounded HTTP; messages carry files for UI review, without auto-applying. Sync writes require known compatible SC targets. Scan puts253 first when range ends253. Group communication uses selected configured range and copied cumulative stats, continues after failed exchanges.

## Partial parameter polling

Periodic reads use `parameters.read_poll(bus, device)`, which returns `PollResult(values, any_success, failures)`. The worker merges successful values into its cache and retains values from failed regions. Every successful region updates the cache even when `any_success` is false. An unsuccessful gate emits only `parameter_status(None)`; it preserves the selected device and displayed table. A successful gate emits the available status followed by the complete merged `parameters` list, sorted by address. Values that have never been read successfully remain absent.

Original evidence: `0x40E130` attempts all configured regions; `0x40B010` and `0x40B4F0` render retained buffers. SC/PWM order is EPROM1, SRAM1, EPROM, SRAM, DEFAULT. DEFAULT alone does not pass the SC/PWM success gate. Modbus order is INFO, EPROM, SRAM, RONLY, DEFAULT; any region can pass its gate. If a current Modbus RONLY read fails, the worker uses the previously cached status register when available. SC packet status changes only after a successfully parsed reply, so a later timeout retains the last valid packet status.

Explicit reads, export, and write verification still use strict `read_all`. Successful explicit reads and write readback replace the cache. Selection, scan, connection close/reopen, catalog/source/language changes, device replacement, and failed mutation clear the cache. Page navigation preserves it. The UI receives the same complete-table event shape and needs no separate merge step.

## Online firmware messages

`online_firmware_text(selected, file, english, test_channel)` produces exactly four CRLF-terminated lines: model, version or test channel, filename, and upload time. It does not append server-model or mode metadata. Both English and Chinese output are tested with full-string equality. Evidence: `FD_rust/evidence/NATIVE_TEXT_EVIDENCE.md`, section 3, original `0x40FA80`.

`firmware_message(text)` / Rust `FirmwareMessage(String)` updates control 1266 without producing a candidate image. A `data=null` response displays the original two lines (Model/舵机型号 and Version/固件版本, including a test request), then returns the localized no-firmware or no-test-firmware error. Empty responses and network failures display and return exactly `Server no returned!` / `服务器无返回!`; detailed causes go to diagnostic logging. Success returns `Online detection successful!` / `在线检测成功!`. Invalid envelope or image data reports its validation error and never emits a firmware image. An ASCII space prefix and an empty prefix both select the default channel. The UI owns popup titles/icons and clears old candidates before a request.

## Verification

On 2026-11-15, `python -m unittest FD_python.tests.test_worker -q` passed **24/24** tests. The suite includes actual Python Bus code with a scripted byte transport for PWM page transitions. Other external services are mocked at their API boundaries. It checks shutdown/cancellation, selection and context resets, ID migration, strict reads, partial-read cache merging and gate behavior, retained Modbus status, firmware messages, sequence timing, 100 ms timeout/recovery, group statistics, and event shapes.

`cargo test --manifest-path FD_rust/Cargo.toml --offline worker::tests -- --nocapture` passed **18/18** tests. The complete native application test target compiled. Existing unused-code warnings remain. This follow-up changed the Rust worker only; the parent owns the native UI and final release build.

No real UART, live server, bootloader transfer, or desktop screenshot validation was performed in this worker task. The cache uses complete successful regions; possible lower-level partial-buffer overwrites inside a failed original region remain unresolved. First-use unread values are not invented. Shutdown cannot preempt a transport operation already inside its finite timeout; it prevents the next scheduled operation, and firmware checks the independent shutdown flag. These source tests do not establish hardware or pixel equivalence, and do not establish that a delivery executable contains these latest changes.
