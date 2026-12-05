// rea decompile_all
// name: sub_4074D0
// address: 0x4074d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4074D0(int this, struct CWnd *a2)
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
  struct AFX_MODULE_STATE *ModuleState; // eax
  HMODULE StringResourceHandle; // eax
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

  CDialog::CDialog((CDialog *)this, 0x82u, a2); /*0x407505*/
  *(_DWORD *)this = &CServoMain::`vftable'; /*0x407518*/
  CWnd::CWnd((CWnd *)(this + 136)); /*0x40751e*/
  *(_DWORD *)(this + 136) = &CTabCtrl::`vftable'; /*0x407523*/
  v3 = sub_4200D6(); /*0x40752e*/
  if ( !v3 ) /*0x40753c*/
    sub_4010C0(-2147467259); /*0x407543*/
  *(_DWORD *)(this + 3576) = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x407554*/
  v4 = sub_4200D6(); /*0x40755f*/
  if ( !v4 ) /*0x40756d*/
    sub_4010C0(-2147467259); /*0x407574*/
  *(_DWORD *)(this + 3580) = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x407585*/
  v5 = sub_4200D6(); /*0x407590*/
  if ( !v5 ) /*0x40759e*/
    sub_4010C0(-2147467259); /*0x4075a5*/
  *(_DWORD *)(this + 3584) = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x4075b6*/
  v6 = sub_4200D6(); /*0x4075c1*/
  if ( !v6 ) /*0x4075cf*/
    sub_4010C0(-2147467259); /*0x4075d6*/
  *(_DWORD *)(this + 3588) = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x4075e7*/
  v7 = sub_4200D6(); /*0x4075f2*/
  if ( !v7 ) /*0x407600*/
    sub_4010C0(-2147467259); /*0x407607*/
  *(_DWORD *)(this + 3592) = (*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16; /*0x407618*/
  v8 = sub_4200D6(); /*0x407623*/
  if ( !v8 ) /*0x407631*/
    sub_4010C0(-2147467259); /*0x407638*/
  *(_DWORD *)(this + 3596) = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x407649*/
  v9 = sub_4200D6(); /*0x407654*/
  if ( !v9 ) /*0x407662*/
    sub_4010C0(-2147467259); /*0x407669*/
  *(_DWORD *)(this + 3600) = (*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16; /*0x40767a*/
  v10 = sub_4200D6(); /*0x407685*/
  if ( !v10 ) /*0x407693*/
    sub_4010C0(-2147467259); /*0x40769a*/
  *(_DWORD *)(this + 3604) = (*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16; /*0x4076ab*/
  v11 = sub_4200D6(); /*0x4076b6*/
  if ( !v11 ) /*0x4076c4*/
    sub_4010C0(-2147467259); /*0x4076cb*/
  *(_DWORD *)(this + 3608) = (*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16; /*0x4076dc*/
  v12 = sub_4200D6(); /*0x4076e7*/
  if ( !v12 ) /*0x4076f5*/
    sub_4010C0(-2147467259); /*0x4076fc*/
  *(_DWORD *)(this + 3612) = (*(int (__thiscall **)(int))(*(_DWORD *)v12 + 12))(v12) + 16; /*0x40770d*/
  v13 = sub_4200D6(); /*0x407718*/
  if ( !v13 ) /*0x407726*/
    sub_4010C0(-2147467259); /*0x40772d*/
  *(_DWORD *)(this + 3616) = (*(int (__thiscall **)(int))(*(_DWORD *)v13 + 12))(v13) + 16; /*0x40773e*/
  v14 = sub_4200D6(); /*0x40774f*/
  if ( !v14 ) /*0x40775d*/
    sub_4010C0(-2147467259); /*0x407764*/
  *(_DWORD *)(this + 3620) = (*(int (__thiscall **)(int))(*(_DWORD *)v14 + 12))(v14) + 16; /*0x407775*/
  v15 = sub_4200D6(); /*0x407783*/
  if ( !v15 ) /*0x407791*/
    sub_4010C0(-2147467259); /*0x407798*/
  *(_DWORD *)(this + 3624) = (*(int (__thiscall **)(int))(*(_DWORD *)v15 + 12))(v15) + 16; /*0x4077a9*/
  AfxGetModuleState(); /*0x4077b0*/
  ModuleState = AfxGetModuleState(); /*0x4077b5*/
  *(_DWORD *)(this + 116) = LoadIconA(*((HINSTANCE *)ModuleState + 3), (LPCSTR)0xBB); /*0x4077c9*/
  *(_DWORD *)(this + 3560) = 0; /*0x4077ce*/
  *(_DWORD *)(this + 3564) = 0; /*0x4077d4*/
  *(_DWORD *)(this + 3552) = 0; /*0x4077da*/
  *(_DWORD *)(this + 3556) = -1; /*0x4077e0*/
  *(_DWORD *)(this + 248) = 0; /*0x4077ef*/
  *(_DWORD *)(this + 252) = 0; /*0x4077fc*/
  *(_BYTE *)(this + 256) = 0; /*0x407803*/
  memset((void *)(this + 2536), 0, 0x3F8u); /*0x407809*/
  StringResourceHandle = AfxFindStringResourceHandle(0x9Cu); /*0x407816*/
  if ( StringResourceHandle ) /*0x40781d*/
    sub_402E30((int *)(this + 3576), StringResourceHandle, 0x9Cu); /*0x40782b*/
  v18 = AfxFindStringResourceHandle(0x9Au); /*0x407835*/
  if ( v18 ) /*0x40783c*/
    sub_402E30((int *)(this + 3580), v18, 0x9Au); /*0x40784a*/
  v19 = AfxFindStringResourceHandle(0x99u); /*0x407854*/
  if ( v19 ) /*0x40785b*/
    sub_402E30((int *)(this + 3584), v19, 0x99u); /*0x407869*/
  v20 = AfxFindStringResourceHandle(0x9Bu); /*0x407873*/
  if ( v20 ) /*0x40787a*/
    sub_402E30((int *)(this + 3588), v20, 0x9Bu); /*0x407888*/
  v21 = AfxFindStringResourceHandle(0x9Du); /*0x407892*/
  if ( v21 ) /*0x407899*/
    sub_402E30((int *)(this + 3592), v21, 0x9Du); /*0x4078a7*/
  v22 = AfxFindStringResourceHandle(0x9Fu); /*0x4078b1*/
  if ( v22 ) /*0x4078b8*/
    sub_402E30((int *)(this + 3596), v22, 0x9Fu); /*0x4078c6*/
  v23 = AfxFindStringResourceHandle(0xA0u); /*0x4078d0*/
  if ( v23 ) /*0x4078d7*/
    sub_402E30((int *)(this + 3600), v23, 0xA0u); /*0x4078e5*/
  v24 = AfxFindStringResourceHandle(0xA1u); /*0x4078ef*/
  if ( v24 ) /*0x4078f6*/
    sub_402E30((int *)(this + 3604), v24, 0xA1u); /*0x407904*/
  v25 = AfxFindStringResourceHandle(0xA2u); /*0x40790e*/
  if ( v25 ) /*0x407915*/
    sub_402E30((int *)(this + 3608), v25, 0xA2u); /*0x407923*/
  v26 = AfxFindStringResourceHandle(0xA3u); /*0x40792d*/
  if ( v26 ) /*0x407934*/
    sub_402E30((int *)(this + 3612), v26, 0xA3u); /*0x407942*/
  v27 = AfxFindStringResourceHandle(0xA6u); /*0x40794c*/
  if ( v27 ) /*0x407953*/
    sub_402E30((int *)(this + 3616), v27, 0xA6u); /*0x407961*/
  v28 = AfxFindStringResourceHandle(0xD1u); /*0x40796b*/
  if ( v28 ) /*0x407972*/
    sub_402E30((int *)(this + 3620), v28, 0xD1u); /*0x40797c*/
  sub_402EF0((volatile signed __int32 **)(this + 3624), "FT SCServo Debug V1.9.8.5", 25); /*0x40798a*/
  return this; /*0x407991*/
}