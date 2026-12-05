# Original search/list/status behavior — 2026-11-16

## Evidence and boundaries

This is a read-only investigation of original FD.exe 1.9.8.5. SHA-256 was recomputed from the current file and matches `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`.

Sources are retained REA/IDA pseudocode under `application-code/functions`, direct original disassembly under `firmware-check/ui-handlers.asm.txt`, MFC message-map records and original PE RT_STRING/RT_DIALOG resources. `search-ui-raw-evidence.json` independently validates 22 relevant resource strings using the original UTF-16 length fields and bytes, plus all 58 instruction/padding records retained for search handler 0x407190. No source code, original process, external UI, serial port or Frida session was changed or run. IDA session inventory was empty; no new analysis session was started.

The original resource strings are UTF-16, so GBK guessing is unnecessary for these labels. Malformed-looking `utf16_strings` heuristic entries in the old extraction JSON are not used; the structured RT_STRING entries were checked against original bytes.

## Exact main-window text

The main constructor is 0x4074d0. It loads the following resource IDs into CString members. Offsets below are bytes unless marked as a DWORD index.

|Purpose|Object offset / DWORD index|Resource ID|Chinese 2052|English 1033|Load site|
|---|---|---:|---|---|---|
|Stop label, also used as search-end status|+3576 / 894|156|停止|Stop|0x40782b|
|Search button resting label|+3580 / 895|154|搜索|Search|0x40784a|
|Open label|+3584 / 896|153|打开|Open|0x407869|
|Close label|+3588 / 897|155|关闭|Close|0x407888|
|Search progress format|+3592 / 898|157|`正在查找 ID:%d ...`|`Ping ID:%d Servo...`|0x4078a7|
|List second-column title|+3596 / 899|159|型号|Modle|0x4078c6|
|List first-column title|+3600 / 900|160|ID号|ID|0x4078e5|
|First tab|+3604 / 901|161|调试|Debug|0x407904|
|Second tab|+3608 / 902|162|编程|Programming|0x407923|
|Third tab|+3612 / 903|163|升级|Upgrade|0x407942|
|Selected-ID format|+3616 / 904|166|`选中ID:%d`|`Select ID:%d`|0x407961|

`Modle` is the original English spelling. The second tab is `Programming`, not `Program`. Preserve spaces and punctuation exactly for parity.

Resource payload offsets in the original file:

|ID|English file offset|Chinese file offset|
|---:|---|---|
|154 Search|0x6bcf6|0x6bd76|
|156 Stop|0x6bd10|0x6bd82|
|157 progress|0x6bd1a|0x6bd88|
|166 selected ID|0x6be1a|0x6bed4|

Main status output goes through 0x406200: GetDlgItem(1178) at 0x40622d, SetWindowTextA at 0x406239. The RT_DIALOG 130 status control starts empty in both languages; the main OnInitDialog 0x405570 does not supply a nonempty initial status.

## Search transitions

|Transition|Exact original behavior|Evidence|
|---|---|---|
|Search click while port closed|Return without starting search|0x407193 compares +0xDE8 with zero; jump to return at 0x407234|
|Search starts|Get search button 1176 and device list 1172; stop three background page activities; set search button to resource 156 Stop; clear list once; set +0xDEC search flag to 1; start thread 0x406c60|0x4071a2..0x40721f|
|Search progress|Format resource 157 with iteration count, then write status 1178|0x406d22..0x406d74|
|Device found|Append one row at LVM_GETITEMCOUNT; first column is decimal ID and second is model name|0x406915, 0x406929, 0x406942, 0x406948|
|Stop clicked while searching|Only clear +0xDEC search flag; worker notices it at loop boundary|0x4071ba..0x4071c3 branch to 0x407228; store zero at 0x407229|
|Normal end, explicit stop or connection flag cleared|Set search flag to zero; if found count differs from stored previous count set selected-row index -1; update found count; write **Stop/停止** to status 1178; restore Search/搜索 button|0x4070a2..0x407149|
|After search cleanup|Restart debug 50 ms timer when current tab is 0, or parameter 100 ms timer when tab is 1|0x40714e..0x407171, calls 0x404f50 / 0x40e880|

The three search-start background calls are 0x401840 (kills debug feedback/sequence timers and resets Sweep text), 0x408c10 (kills parameter timer) and 0x40ef00 (resets Test label and testing flag). They do not disable the main list or change the main selection index.

Search start sends LVM_DELETEALLITEMS=0x1009 exactly once at 0x407201. It does not explicitly clear the previous selected-row member (+3556) at that point. Deleting rows removes visible list selection. At search completion, +3556 is reset to -1 only when the new count differs from the old count (+3552). No explicit first-row selection or automatic selected-ID formatting occurs in this start/loop/end path. This distinction matters: do not infer that the application selects the first found servo just because it selects a COM-port combo item at startup.

### Progress counter differs from probed ID

The original loop initializes actual target `v5 = 253` at 0x406cc1 and progress `ArgList = 0` at 0x406cc6. The formatting call at 0x406d45 receives ArgList, while the identity request at 0x406d8e receives v5. After each iteration it increments v5, wraps 254 to 0 at 0x407039..0x40703b, increments ArgList at 0x40706c, and terminates when ArgList reaches 254 at 0x407070.

Therefore the first displayed progress is `正在查找 ID:0 ...` / `Ping ID:0 Servo...`, while the first actual probe is ID 253. Then the displayed count is 1 while probing ID 0, continuing through display 253 while probing ID 252. It is an original display-counter quirk, not evidence that the original probes the wrong address. The current worker's ScanProgress(id) carries the actual ID; matching original display would require an iteration ordinal or an explicitly scoped conversion for the fixed 0..253 scan. Do not change the actual probe order to match the displayed counter.

## List enablement and selected-ID behavior

Original list1172 style is `0x50810809` in both language templates. It does not contain WS_DISABLED. Main dialog style `0x90ca00c4` is also enabled. OnInitDialog 0x405570 switches the list to report style, sets full-row select/grid extended style, and creates two columns of 40 and 110 pixels; it does not disable the list.

The complete bounded search handler 0x407190 has no EnableWindow call. Its three page-stop callees and the retained full search loop/append function also do not disable list1172 or its parent. Thus the inspected original search path leaves the list enabled. This conclusion is scoped to that path, not a claim about every concurrent external thread or operating-system action. The current Rust `enabled(main, 1172, !busy)` greys the list during search, which is a confirmed visual-state difference.

MFC main message-map entry 0x454078 binds WM_NOTIFY, NM_CLICK=-2, control1172 to 0x407240. That handler returns without action for row index -1. Otherwise it reads the clicked row's ID, stores the selected-row index, formats resource166 at 0x407370, and writes it to status1178 at 0x407395. It selects the matching protocol configuration and forwards device information into all three page objects. There is no search-flag guard in the inspected click handler.

Keyboard selection is handled separately in PreTranslateMessage 0x4079b0: on WM_KEYUP for Up/Down, it gets the selection mark (0x1042) and requires LVIS_SELECTED, then formats the same resource166 at 0x407aee and writes status at 0x407b18. The corresponding row/device updates follow.

Search progress can subsequently overwrite selected-ID status while search is still running, and search completion writes Stop. Do not promise selected-ID text remains stable during an active scan merely because clicking is enabled. A rebuild may preserve safe worker serialization while reproducing the visual enablement, but any ignored/deferred click during an active scan must be treated as a behavioral difference until handled and tested.

## Current rebuild differences observed during this read-only pass

At the time of inspection, native.rs ScanProgress wrote `搜索中 ID:n` / `Searching ID:n`, Found events called render_devices (delete/rebuild all rows), and update_enabled disabled list1172 whenever busy. The Done branch first wrote Found/count, then immediately overwrote it with the worker's nonempty result (`搜索完成：n 台 / Search complete` or cancellation text). Worker Select also completed with `设备已选中 / Device selected`, not the original selected-ID format. Changing only the earlier status write would therefore be insufficient; the generic Done status overwrite must be considered by the parent implementation.

The parent owns these source changes. This report only establishes strings, addresses and transitions; it does not assert that the rebuild has already been corrected.

## COM-port selection note

Original 0x415950 enumerates `HKLM\HARDWARE\DEVICEMAP\SERIALCOMM\` through RegEnumValueA. Startup 0x405570 inserts every enumerated string at combo index 0 (0x4059a9), then CB_SETCURSEL(0) at 0x4059ca. Dropdown 0x405d00 clears the combo, repeats index-0 insertion at 0x405d60 and selects index0 at 0x405d83. This reverses enumeration order and selects its last enumerated item. These paths do not probe ports or identify which one contains a servo. A matching real-servo COM selection can result from enumeration order; it is not evidence of auto-detection. Protocol agent owns implementation/review of enumeration behavior.

## Remaining uncertainty

No original runtime interaction was performed. Live timing, races between a click and active search, and the visual result on an attached servo remain unverified. Retained IDA pseudocode has its stated provider limitations; exact strings and search-start machine bytes have additional direct original-PE verification. No broad claim of complete FD.exe equivalence follows from this bounded investigation.
