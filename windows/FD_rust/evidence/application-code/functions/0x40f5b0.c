// rea decompile_all
// name: sub_40F5B0
// address: 0x40f5b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40F5B0(int this, struct CWnd *a2)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  void *v9; // eax
  int v10; // eax
  void *v11; // eax
  int v12; // eax
  HMODULE StringResourceHandle; // eax
  HMODULE v14; // eax
  HMODULE v15; // eax

  CDialog::CDialog((CDialog *)this, 0x81u, a2); /*0x40f5e4*/
  *(_DWORD *)this = &CServoTest::`vftable'; /*0x40f5f4*/
  CWnd::CWnd((CWnd *)(this + 116)); /*0x40f5fa*/
  *(_DWORD *)(this + 116) = &off_454AE4; /*0x40f5ff*/
  sub_411250(this + 200); /*0x40f610*/
  CWnd::CWnd((CWnd *)(this + 328)); /*0x40f622*/
  *(_DWORD *)(this + 328) = &off_45424C; /*0x40f627*/
  CWnd::CWnd((CWnd *)(this + 412)); /*0x40f63a*/
  *(_DWORD *)(this + 412) = &off_45424C; /*0x40f63f*/
  v3 = sub_4200D6(); /*0x40f64a*/
  if ( !v3 ) /*0x40f658*/
    sub_4010C0(-2147467259); /*0x40f65f*/
  *(_DWORD *)(this + 496) = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x40f670*/
  v4 = sub_4200D6(); /*0x40f67b*/
  if ( !v4 ) /*0x40f689*/
    sub_4010C0(-2147467259); /*0x40f690*/
  *(_DWORD *)(this + 500) = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x40f6a1*/
  v5 = sub_4200D6(); /*0x40f6ac*/
  if ( !v5 ) /*0x40f6ba*/
    sub_4010C0(-2147467259); /*0x40f6c1*/
  *(_DWORD *)(this + 504) = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x40f6d2*/
  v6 = sub_4200D6(); /*0x40f6dd*/
  if ( !v6 ) /*0x40f6eb*/
    sub_4010C0(-2147467259); /*0x40f6f2*/
  *(_DWORD *)(this + 508) = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x40f703*/
  v7 = sub_4200D6(); /*0x40f70e*/
  if ( !v7 ) /*0x40f71c*/
    sub_4010C0(-2147467259); /*0x40f723*/
  *(_DWORD *)(this + 596) = (*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16; /*0x40f734*/
  CWnd::CWnd((CWnd *)(this + 604)); /*0x40f747*/
  *(_DWORD *)(this + 604) = &off_454AE4; /*0x40f74c*/
  v8 = sub_4200D6(); /*0x40f75d*/
  if ( !v8 ) /*0x40f76b*/
    sub_4010C0(-2147467259); /*0x40f772*/
  *(_DWORD *)(this + 688) = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x40f783*/
  v9 = operator new(0x20020u); /*0x40f78f*/
  if ( v9 ) /*0x40f7a2*/
    v10 = sub_412190(v9); /*0x40f7a6*/
  else
    v10 = 0; /*0x40f7ad*/
  *(_DWORD *)(this + 524) = v10; /*0x40f7b6*/
  v11 = operator new(8u); /*0x40f7bc*/
  if ( v11 ) /*0x40f7cf*/
    v12 = sub_411D50(v11); /*0x40f7d3*/
  else
    v12 = 0; /*0x40f7da*/
  *(_DWORD *)(this + 1712) = v12; /*0x40f7e9*/
  *(_DWORD *)(this + 572) = 0; /*0x40f7ef*/
  sub_402EF0((volatile signed __int32 **)(this + 688), (char *)&byte_453BDA, 0); /*0x40f7f5*/
  *(_DWORD *)(this + 1708) = 0; /*0x40f807*/
  memset((void *)(this + 692), 0, 0x3F8u); /*0x40f80d*/
  *(_DWORD *)(this + 560) = 0; /*0x40f81a*/
  *(_DWORD *)(this + 568) = -1; /*0x40f820*/
  StringResourceHandle = AfxFindStringResourceHandle(0x9Cu); /*0x40f82a*/
  if ( StringResourceHandle ) /*0x40f831*/
    sub_402E30((int *)(this + 496), StringResourceHandle, 0x9Cu); /*0x40f83f*/
  v14 = AfxFindStringResourceHandle(0xC8u); /*0x40f849*/
  if ( v14 ) /*0x40f850*/
    sub_402E30((int *)(this + 500), v14, 0xC8u); /*0x40f85e*/
  v15 = AfxFindStringResourceHandle(0xC9u); /*0x40f868*/
  if ( v15 ) /*0x40f86f*/
    sub_402E30((int *)(this + 504), v15, 0xC9u); /*0x40f87d*/
  sub_402EF0( /*0x40f88f*/
    (volatile signed __int32 **)(this + 508),
    "bus device (*.bin)|*.bin|pwm device (*.fbin)|*.fbin|modbus device (*.mbin)|*.mbin|open device (*.xbin)|*.xbin||",
    111);
  return this; /*0x40f896*/
}