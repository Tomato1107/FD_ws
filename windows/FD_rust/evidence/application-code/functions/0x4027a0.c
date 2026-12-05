// rea decompile_all
// name: sub_4027A0
// address: 0x4027a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_4027A0(HWND *this)
{
  CWnd *DlgItem; // ebp
  int v3; // eax
  char *v4; // eax
  char *v5; // eax
  char *v6; // eax
  int v7; // eax
  char *v8; // eax
  int v9; // eax
  CWnd *v10; // ecx
  char *result; // eax
  const char *v12; // [esp-4h] [ebp-38h]
  const char *v13; // [esp-4h] [ebp-38h]
  char *String; // [esp+14h] [ebp-20h] BYREF
  CWnd *v15; // [esp+18h] [ebp-1Ch]
  struct CWnd *v16; // [esp+1Ch] [ebp-18h]
  struct CWnd *v17; // [esp+20h] [ebp-14h]
  UINT uElapse; // [esp+24h] [ebp-10h]
  int v19; // [esp+30h] [ebp-4h]

  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1285); /*0x4027da*/
  v15 = CWnd::GetDlgItem((CWnd *)this, 1287); /*0x4027e8*/
  CWnd::GetDlgItem((CWnd *)this, 1282); /*0x4027ec*/
  v16 = CWnd::GetDlgItem((CWnd *)this, 1283); /*0x402806*/
  v17 = CWnd::GetDlgItem((CWnd *)this, 1286); /*0x402816*/
  CWnd::GetDlgItem((CWnd *)this, 1294); /*0x40281a*/
  v3 = sub_4200D6(); /*0x402821*/
  if ( !v3 ) /*0x40282f*/
    sub_4010C0(-2147467259); /*0x402836*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x402847*/
  v19 = 0; /*0x402852*/
  CWnd::GetWindowTextA(&String); /*0x40285a*/
  v4 = String; /*0x40285f*/
  if ( *((int *)String - 1) > 1 ) /*0x40286b*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402875*/
    v4 = String; /*0x40287a*/
  }
  uElapse = atoi(v4); /*0x402884*/
  CWnd::GetWindowTextA(&String); /*0x402892*/
  v5 = String; /*0x402897*/
  if ( *((int *)String - 1) > 1 ) /*0x40289e*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x4028a8*/
    v5 = String; /*0x4028ad*/
  }
  *(this + 404) = (HWND)atoi(v5); /*0x4028c3*/
  CWnd::GetWindowTextA(&String); /*0x4028c9*/
  v6 = String; /*0x4028ce*/
  if ( *((int *)String - 1) > 1 ) /*0x4028d5*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x4028df*/
    v6 = String; /*0x4028e4*/
  }
  v7 = atoi(v6); /*0x4028e9*/
  *(this + 406) = *(this + 404); /*0x4028fb*/
  *(this + 405) = (HWND)v7; /*0x402906*/
  CWnd::GetWindowTextA(&String); /*0x40290c*/
  v8 = String; /*0x402911*/
  if ( *((int *)String - 1) > 1 ) /*0x402918*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402922*/
    v8 = String; /*0x402927*/
  }
  v9 = atoi(v8); /*0x40292c*/
  v10 = v15; /*0x402931*/
  *(this + 407) = (HWND)v9; /*0x40293a*/
  *(this + 408) = 0; /*0x402940*/
  if ( *(this + 410) ) /*0x402946*/
  {
    v13 = (const char *)*(this + 226); /*0x402982*/
    *(this + 410) = 0; /*0x402983*/
    CWnd::SetWindowTextA(v10, v13); /*0x402989*/
    KillTimer(*(this + 8), 2u); /*0x402994*/
    CWnd::EnableWindow(DlgItem, 1); /*0x40299d*/
  }
  else
  {
    v12 = (const char *)*(this + 227); /*0x402954*/
    *(this + 410) = (HWND)1; /*0x402955*/
    CWnd::SetWindowTextA(v10, v12); /*0x40295b*/
    CWnd::EnableWindow(DlgItem, 0); /*0x402963*/
    SetTimer(*(this + 8), 2u, uElapse, 0); /*0x402974*/
  }
  result = String - 16; /*0x4029a6*/
  v19 = -1; /*0x4029a9*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x4029be*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x4029c8*/
  return result; /*0x4029ca*/
}