// rea decompile_all
// name: sub_4034A0
// address: 0x4034a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int *__thiscall sub_4034A0(int *this, struct CWnd *a2)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  HMODULE StringResourceHandle; // eax
  HMODULE v17; // eax
  HMODULE v18; // eax
  HMODULE v19; // eax
  HMODULE v20; // eax
  HMODULE v21; // eax
  HMODULE v22; // eax
  HMODULE v23; // eax
  HMODULE v24; // eax
  HMODULE v25; // eax
  HMODULE v26; // eax
  HMODULE v27; // eax
  HMODULE v28; // eax
  int v29; // eax

  CDialog::CDialog((CDialog *)this, 0x83u, a2); /*0x4034d5*/
  *this = (int)&CRobotDlg::`vftable'; /*0x4034e5*/
  CWnd::CWnd((CWnd *)(this + 29)); /*0x4034eb*/
  *(this + 29) = (int)&CStatic::`vftable'; /*0x4034f0*/
  CWnd::CWnd((CWnd *)(this + 50)); /*0x403503*/
  *(this + 50) = (int)&CStatic::`vftable'; /*0x403508*/
  CWnd::CWnd((CWnd *)(this + 71)); /*0x40351b*/
  *(this + 71) = (int)&CStatic::`vftable'; /*0x403520*/
  CWnd::CWnd((CWnd *)(this + 92)); /*0x403533*/
  *(this + 92) = (int)&CStatic::`vftable'; /*0x403538*/
  CWnd::CWnd((CWnd *)(this + 113)); /*0x40354b*/
  *(this + 113) = (int)&CStatic::`vftable'; /*0x403550*/
  CWnd::CWnd((CWnd *)(this + 134)); /*0x403563*/
  *(this + 134) = (int)&CStatic::`vftable'; /*0x403568*/
  CWnd::CWnd((CWnd *)(this + 155)); /*0x40357b*/
  *(this + 155) = (int)&CStatic::`vftable'; /*0x403580*/
  CWnd::CWnd((CWnd *)(this + 176)); /*0x403593*/
  *(this + 176) = (int)&CStatic::`vftable'; /*0x403598*/
  CWnd::CWnd((CWnd *)(this + 197)); /*0x4035ab*/
  *(this + 197) = (int)&CStatic::`vftable'; /*0x4035b0*/
  v3 = sub_4200D6(); /*0x4035bb*/
  if ( !v3 ) /*0x4035c9*/
    sub_4010C0(-2147467259); /*0x4035d0*/
  *(this + 218) = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x4035e1*/
  v4 = sub_4200D6(); /*0x4035ec*/
  if ( !v4 ) /*0x4035fa*/
    sub_4010C0(-2147467259); /*0x403601*/
  *(this + 219) = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x403612*/
  v5 = sub_4200D6(); /*0x40361d*/
  if ( !v5 ) /*0x40362b*/
    sub_4010C0(-2147467259); /*0x403632*/
  *(this + 220) = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x403643*/
  v6 = sub_4200D6(); /*0x40364e*/
  if ( !v6 ) /*0x40365c*/
    sub_4010C0(-2147467259); /*0x403663*/
  *(this + 221) = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x403674*/
  v7 = sub_4200D6(); /*0x40367f*/
  if ( !v7 ) /*0x40368d*/
    sub_4010C0(-2147467259); /*0x403694*/
  *(this + 222) = (*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16; /*0x4036a5*/
  v8 = sub_4200D6(); /*0x4036b0*/
  if ( !v8 ) /*0x4036be*/
    sub_4010C0(-2147467259); /*0x4036c5*/
  *(this + 223) = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x4036d6*/
  v9 = sub_4200D6(); /*0x4036e1*/
  if ( !v9 ) /*0x4036ef*/
    sub_4010C0(-2147467259); /*0x4036f6*/
  *(this + 224) = (*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16; /*0x403707*/
  v10 = sub_4200D6(); /*0x403712*/
  if ( !v10 ) /*0x403720*/
    sub_4010C0(-2147467259); /*0x403727*/
  *(this + 225) = (*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16; /*0x403738*/
  v11 = sub_4200D6(); /*0x403743*/
  if ( !v11 ) /*0x403751*/
    sub_4010C0(-2147467259); /*0x403758*/
  *(this + 226) = (*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16; /*0x403769*/
  v12 = sub_4200D6(); /*0x403774*/
  if ( !v12 ) /*0x403782*/
    sub_4010C0(-2147467259); /*0x403789*/
  *(this + 227) = (*(int (__thiscall **)(int))(*(_DWORD *)v12 + 12))(v12) + 16; /*0x40379a*/
  v13 = sub_4200D6(); /*0x4037a5*/
  if ( !v13 ) /*0x4037b3*/
    sub_4010C0(-2147467259); /*0x4037ba*/
  *(this + 228) = (*(int (__thiscall **)(int))(*(_DWORD *)v13 + 12))(v13) + 16; /*0x4037cb*/
  v14 = sub_4200D6(); /*0x4037dc*/
  if ( !v14 ) /*0x4037ea*/
    sub_4010C0(-2147467259); /*0x4037f1*/
  *(this + 229) = (*(int (__thiscall **)(int))(*(_DWORD *)v14 + 12))(v14) + 16; /*0x403802*/
  v15 = sub_4200D6(); /*0x403810*/
  if ( !v15 ) /*0x40381e*/
    sub_4010C0(-2147467259); /*0x403825*/
  *(this + 230) = (*(int (__thiscall **)(int))(*(_DWORD *)v15 + 12))(v15) + 16; /*0x403836*/
  sub_413860(); /*0x403843*/
  *(this + 399) = -1; /*0x403855*/
  *(this + 401) = 0; /*0x40385b*/
  *(this + 400) = -1; /*0x403861*/
  StringResourceHandle = AfxFindStringResourceHandle(0x9Eu); /*0x403867*/
  if ( StringResourceHandle ) /*0x40386e*/
    sub_402E30(this + 218, StringResourceHandle, 0x9Eu); /*0x40387c*/
  v17 = AfxFindStringResourceHandle(0xA4u); /*0x403886*/
  if ( v17 ) /*0x40388d*/
    sub_402E30(this + 219, v17, 0xA4u); /*0x40389b*/
  v18 = AfxFindStringResourceHandle(0xA7u); /*0x4038a5*/
  if ( v18 ) /*0x4038ac*/
    sub_402E30(this + 220, v18, 0xA7u); /*0x4038ba*/
  v19 = AfxFindStringResourceHandle(0xA8u); /*0x4038c4*/
  if ( v19 ) /*0x4038cb*/
    sub_402E30(this + 221, v19, 0xA8u); /*0x4038d9*/
  v20 = AfxFindStringResourceHandle(0xA9u); /*0x4038e3*/
  if ( v20 ) /*0x4038ea*/
    sub_402E30(this + 222, v20, 0xA9u); /*0x4038f8*/
  v21 = AfxFindStringResourceHandle(0xAAu); /*0x403902*/
  if ( v21 ) /*0x403909*/
    sub_402E30(this + 223, v21, 0xAAu); /*0x403917*/
  v22 = AfxFindStringResourceHandle(0xABu); /*0x403921*/
  if ( v22 ) /*0x403928*/
    sub_402E30(this + 224, v22, 0xABu); /*0x403936*/
  v23 = AfxFindStringResourceHandle(0xBCu); /*0x403940*/
  if ( v23 ) /*0x403947*/
    sub_402E30(this + 225, v23, 0xBCu); /*0x403955*/
  v24 = AfxFindStringResourceHandle(0xC5u); /*0x40395f*/
  if ( v24 ) /*0x403966*/
    sub_402E30(this + 226, v24, 0xC5u); /*0x403974*/
  v25 = AfxFindStringResourceHandle(0x9Cu); /*0x40397e*/
  if ( v25 ) /*0x403985*/
    sub_402E30(this + 227, v25, 0x9Cu); /*0x403993*/
  v26 = AfxFindStringResourceHandle(0xCBu); /*0x40399d*/
  if ( v26 ) /*0x4039a4*/
    sub_402E30(this + 228, v26, 0xCBu); /*0x4039b2*/
  v27 = AfxFindStringResourceHandle(0xCCu); /*0x4039bc*/
  if ( v27 ) /*0x4039c3*/
    sub_402E30(this + 229, v27, 0xCCu); /*0x4039cd*/
  v28 = AfxFindStringResourceHandle(0xCFu); /*0x4039d7*/
  if ( v28 ) /*0x4039de*/
    sub_402E30(this + 230, v28, 0xCFu); /*0x4039e8*/
  *(this + 404) = 0; /*0x4039f2*/
  *(this + 405) = 1023; /*0x4039f8*/
  *(this + 409) = 0; /*0x403a02*/
  *(this + 410) = 0; /*0x403a08*/
  *(this + 402) = 0; /*0x403a0e*/
  if ( operator new(0xB0u) ) /*0x403a14*/
    v29 = sub_414CF0(); /*0x403a2b*/
  else
    v29 = 0; /*0x403a32*/
  *(this + 390) = v29; /*0x403a34*/
  *(this + 411) = 0; /*0x403a3a*/
  *(this + 413) = 0; /*0x403a40*/
  *(this + 412) = 0; /*0x403a46*/
  return this; /*0x403a4e*/
}