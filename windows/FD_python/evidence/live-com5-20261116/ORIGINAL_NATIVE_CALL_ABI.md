# Original FD native serial ABI — read-only static investigation

Target: `FD1985-250729/FD.exe`, SHA-256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`, PE32 x86, preferred image base `0x400000`. Verified again on 2026-11-16. This worker used PE bytes and retained REA pseudocode only. It did not open COM5, run FD.exe, use Frida, send motion, or execute original functions. Parent owns session `079efa69-77af-467c-8684-bb3f56ec1e10` and all live I/O.

Use runtime address `FD_base + (VA - 0x400000)` for every code/vtable VA below. A call to original machine code with the original serial wrappers establishes protocol execution; it does not establish original UI event behavior.

## Essential object layouts and exact vtables

`SCServo` is **0x10 bytes**, allocated at original 0x4084A5 and constructed by `0x416110`. Its constructor calls base `0x415AA0`, then installs its real vtable, clears its serial pointer, and sets byte 13=0. Constructor return type is pointer; x86 ECX is `this`, no stack arguments.

| SCServo offset | Width | Meaning / initialization |
|---|---|---|
| +0x00 | pointer32 | Real vtable **VA 0x455A14** |
| +0x04 | byte | Response level/gate, base constructor sets **1**. Zero skips write ACK parsing; READ still requires reply. Original selection updates this from scanned response-level data (0x4072E6). |
| +0x05 | byte | Byte order: 0 little-endian, nonzero big-endian; constructor sets 0. **SCS215 identity [0,5,1,5,35] requires 1**. Original selection sets this at0x4072CF. |
| +0x06 | byte | Last successfully validated status packet error byte. Constructor does not initialize it; initialize to0 for a fresh manually created object. |
| +0x07 | byte | Padding/unused by bounded READ/motion path. |
| +0x08 | pointer32 | Pointer to separate `CSCComm` object. Must be set after construction. Original startup binds this at0x408531. |
| +0x0C | byte | Motion control-start address. Constructor does not initialize it. **SCS215=41 (0x29)** from embedded DEBUG row; original UI sets it at0x403DD7. |
| +0x0D | byte | Constructor initializes0; original UI sets from DEBUG target-position field at0x403DE6. SCS215 DEBUG field is0. Not read by0x4161A0. |
| +0x0E..0x0F | bytes | Padding/unused by bounded path. |

Exact SCServo vtable, read directly from original PE at file offset `VA - base` mapped through sections (raw bytes in `serial-abi-bytes.json`):

| Slot / offset | Function VA | Signature and behavior |
|---|---|---|
| 0 / +0 | **0x416170** | `int thiscall(SCServo*, uint32 byte)`; forwards one stack byte to CSCComm slot0 WRITE. |
| 1 / +4 | **0x416150** | `int thiscall(SCServo*, const void*, uint32 count)`; if buffer NULL returns0, otherwise forwards to CSCComm slot0 WRITE. |
| 2 / +8 | **0x416130** | `int thiscall(SCServo*, void*, uint32 count)`; if buffer NULL returns0, otherwise forwards to CSCComm slot1 READ. |
| 3 / +12 | **0x416190** | `int thiscall(SCServo*)`; loads this+8 and tail-jumps0x415450; calls PurgeComm(handle, **8 = PURGE_RXCLEAR**). |
| 4 / +16 | **0x401000** | Empty **RET** (`c3`). Send-post hook is a **no-op**, not FlushFileBuffers and not another purge. Return value is unspecified and ignored. |

Do not use base vtable0x4559FC: all five slots point to0x43BC04 (pure virtual stub). Use constructor0x416110 or real derived vtable0x455A14.

`CSCComm` is **0x41C bytes**, allocated at0x408506 and constructed by **0x415660**. Its real vtable is **VA0x4559C4**, two entries: slot0 **0x415410 WriteFile wrapper**, slot1 **0x4153D0 ReadFile wrapper**. Both are `uint32 thiscall(CSCComm*, void* buffer, uint32 count)`, stack cleanup8, returning actual DWORD byte count; invalid handle (-1) returns0. They pass lpOverlapped=NULL and do not translate GetLastError.

| CSCComm offset | Width | Constructor / meaning |
|---|---|---|
| +0x000 | pointer32 | 0x4559C4 |
| +0x004..0x403 | 256 x pointer32 | MFC CString objects initialized by constructor; used by serial enumeration/open helpers, not bounded READ/motion path. Do not call full destructor on a fabricated object without these constructors. |
| +0x404 | int32 | Port enumeration count, initialized -1. |
| +0x408 | uint32 | Effective timeout, initialized62 ms;0x415480 replaces it. |
| +0x40C | uint32 | Requested base timeout, initialized50 ms;0x415530 stores supplied timeout here. |
| +0x410 | uint32 | Stored baud, initialized115200;0x415530 stores requested baud. |
| +0x414 | uint32 | Previous DCB parity, initialized0.0x415530 saves the old DCB parity here, not necessarily requested parity. |
| +0x418 | HANDLE32 | **Actual serial handle**, initialized INVALID_HANDLE_VALUE (-1). |

For parent-owned fresh objects, calling both real constructors is the closest match. Zero the allocated SCServo16 bytes first because its constructor leaves +6/+12 untouched. Set SCServo+8 to CSCComm, then set known device byte order/control start. Attach the valid parent-owned synchronous handle at CSCComm+0x418. A handle value from a different process is not usable unless duplicated into FD.exe. The original open helper0x415790 accepts an MFC CString with ownership/refcount semantics, **not a raw char pointer**; do not use it with an ordinary JS string buffer. Original CreateFileA flags are GENERIC_READ|GENERIC_WRITE, share0, OPEN_EXISTING, flags0 (non-overlapped).

## Read, motion, timeout call signatures

All listed methods use x86 Microsoft `thiscall`: ECX=this; explicit arguments are32-bit stack slots, callee stack cleanup. For Frida the explicit `this` pointer is the first declared argument with ABI `thiscall`. Passing uint32 slots for narrow C parameters is compatible with the observed stack reads; low byte/word is consumed. Motion position should stay within signed16 limits. Frida adapter behavior itself was not exercised by this worker.

```javascript
// Documentation only; parent supplies base, objects, handle, and authorized values.
const at = va => fdBase.add(va - 0x400000);
const scCtor = new NativeFunction(at(0x416110), 'pointer', ['pointer'], 'thiscall');
const commCtor = new NativeFunction(at(0x415660), 'pointer', ['pointer'], 'thiscall');
const configure = new NativeFunction(at(0x415530), 'uint32',
  ['pointer', 'uint32', 'uint32', 'uint32'], 'thiscall');
const read = new NativeFunction(at(0x415DB0), 'int',
  ['pointer', 'uint32', 'uint32', 'pointer', 'uint32'], 'thiscall');
const motion = new NativeFunction(at(0x4161A0), 'int',
  ['pointer', 'uint32', 'int32', 'uint32', 'uint32', 'uint32'], 'thiscall');
// read(sc, id, address, out, byteCount)
// motion(sc, id, signedPosition, accelerationByte, encodedSpeed16, encodedTimeOrTorque16)
// configure(comm, baud, parityEnum, requestedTimeoutMs)
```

**READ0x415DB0**: returns requested byte count on full validated response,0 on failure. It calls virtual RX purge; builds instruction2 through0x415B00; calls no-op send-post; scans for FF FF through0x415CC0; reads ID,length,status (3 bytes), exact payload count, checksum (1 byte). It validates ID, length=count+2, and one's-complement sum. On success it stores status at SCServo+6. Nonzero status is retained but does not by itself cause READ to return0. Use a fresh output buffer or ignore it when return0 because reads may partially overwrite it. Count is uint8 and valid protocol payload should stay at most253. For ID9,address0,count5, expected request is **FF FF 09 04 02 00 05 EB**. Expected supplied-identity reply with status0 is **FF FF 09 07 00 00 05 01 05 23 C1**. These bytes are calculated from the code, not captured in this worker.

**Motion0x4161A0**: explicit args after this are ID, signed16 position, acceleration byte, encoded16 speed, encoded16 time/torque. Negative position becomes sign-magnitude bit15; `0x415AC0` encodes all16-bit words using SCServo+5. The seven-byte payload is `[accel, position(2), timeOrTorque(2), speed(2)]`, then write0x415FF0 at address SCServo+12 with instruction3. It does not apply the UI position_scale or speed_scale. SCS215 DEBUG row is `0,0,39,1,56,72,41,4,2,0,40,0,0`; target range is0..1023, big endian, control start41. The third payload word corresponds to SCS215 running-time bytes44..45, not a proven independent torque command. Preserve existing time/speed/acceleration settings for authorized small movement; do not infer new values from its generic field name. Return0 means failure; return1 means parsed ACK or response-level bypass/broadcast. With ack gate1 and ID9 it validates FF FF ID 02 status checksum; saves status. Like READ, nonzero valid status does not change return1. No automatic torque-enable command occurs in0x4161A0.

**Timeout/configure0x415530**: `(comm, baud, parity, requestedTimeoutMs)` returns previous baud, **not a success boolean**. If handle=-1 it immediately returns requested baud. It calls SetupComm(handle,1024,1024), then0x415480 with `requestedTimeout + floor(0x157C00 / baud)`;0x157C00=1,408,000. For1,000,000 baud and25 ms, effective timeout is **26 ms**. ReadInterval=0, read/write total multipliers=0, read/write total constants=26. It reads current DCB, sets baud,8 data bits, parity0/1/2 (NONE/ODD/EVEN),1 stop bit, modifies DCB flags with `(oldFlags & 0xFFFFCFCF) | 0x1010`, calls SetCommState, PurgeComm(handle,12=RXCLEAR|TXCLEAR), stores baud/requested timeout, then `EscapeCommFunction(handle,5=SETDTR)` and `EscapeCommFunction(handle,4=CLRRTS)`. It does not check individual Win32 success results. Parent should inspect actual DCB/timeouts if confirming successful configuration. Avoid baud0 (integer division).

`0x415480(comm,effectiveMs)` is direct timeout-only setup and returns previous effective timeout; it does not add baud compensation. `0x415640(comm,baud,parity)` reuses requested timeout at+0x40C. `0x415450(comm)` purges RX only. `0x415460(comm)` closes the handle and sets+0x418=-1; never call it on a borrowed shared handle.0x4154D0 maps argument0 to SETDTR and nonzero to CLRDTR;0x415500 maps0 to SETRTS and nonzero to CLRRTS.

## Evidence and limits

Retained REA files:0x4083B0 allocation/binding;0x415660 CSCComm constructor;0x415AA0 base constructor;0x416110 SCServo constructor;0x416130/150/170/190 forwarding;0x401000 no-op;0x4153D0/410 read/write;0x415450/460 purge/close;0x415480/530 timeout/DCB;0x415B00 frame;0x415CC0 header;0x415DB0 read;0x415EC0 ACK;0x415FF0 write;0x4161A0 motion;0x415AC0 endian;0x403D10 control layout;0x407240 byte order/response level. All under `FD_rust/evidence/application-code/functions/`.

Direct PE byte checks in `serial-abi-bytes.json` confirm constructor vtable immediates and vtable entries. ReadFile IAT0x4532F8 and WriteFile IAT0x4532F4 match wrapper indirect calls. Machine code confirms READ `ret 0x10`, motion `ret0x14` at0x416236, config `ret0x0C`; narrow argument stack slots are four bytes. UI DEBUG rows are in `FD_python/assets/setup.log` line18 and English line4; SCS215 model row identifies5.35 endian1. Retained pseudocode is provider output with incomplete body/indirect-call metadata; raw bytes cover this bounded ABI claim. No live execution/ABI success, response capture, actual COM5 timeout behavior, motion, or UI equivalence is claimed here.
