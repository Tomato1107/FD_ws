// rea decompile_all
// name: sub_4030B0
// address: 0x4030b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_4030B0(HWND *this)
{
  CWnd *DlgItem; // ebx
  CWnd *v3; // ebp
  int v4; // eax
  const char *v5; // eax
  const char *v6; // eax
  const char *v7; // eax
  int v8; // eax
  bool v9; // zf
  char *result; // eax
  const char *v11; // [esp-4h] [ebp-34h]
  const char *v12; // [esp-4h] [ebp-34h]
  char *String[3]; // [esp+14h] [ebp-1Ch] BYREF
  UINT uElapse; // [esp+20h] [ebp-10h]
  int v15; // [esp+2Ch] [ebp-4h]

  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1287); /*0x4030ea*/
  v3 = CWnd::GetDlgItem((CWnd *)this, 1285); /*0x4030f8*/
  String[1] = (char *)CWnd::GetDlgItem((CWnd *)this, 1282); /*0x403106*/
  String[2] = (char *)CWnd::GetDlgItem((CWnd *)this, 1283); /*0x403116*/
  CWnd::GetDlgItem((CWnd *)this, 1284); /*0x40311a*/
  v4 = sub_4200D6(); /*0x403121*/
  if ( !v4 ) /*0x40312f*/
    sub_4010C0(-2147467259); /*0x403136*/
  String[0] = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x403147*/
  v15 = 0; /*0x403152*/
  CWnd::GetWindowTextA(String); /*0x40315a*/
  v5 = String[0]; /*0x40315f*/
  if ( *((int *)String[0] - 1) > 1 ) /*0x40316b*/
  {
    sub_401350(String, *((_DWORD *)String[0] - 3)); /*0x403175*/
    v5 = String[0]; /*0x40317a*/
  }
  uElapse = atoi(v5); /*0x403188*/
  CWnd::GetWindowTextA(String); /*0x403194*/
  v6 = String[0]; /*0x403199*/
  if ( *((int *)String[0] - 1) > 1 ) /*0x4031a0*/
  {
    sub_401350(String, *((_DWORD *)String[0] - 3)); /*0x4031aa*/
    v6 = String[0]; /*0x4031af*/
  }
  *(this + 404) = (HWND)atoi(v6); /*0x4031c5*/
  CWnd::GetWindowTextA(String); /*0x4031cb*/
  v7 = String[0]; /*0x4031d0*/
  if ( *((int *)String[0] - 1) > 1 ) /*0x4031d7*/
  {
    sub_401350(String, *((_DWORD *)String[0] - 3)); /*0x4031e1*/
    v7 = String[0]; /*0x4031e6*/
  }
  v8 = atoi(v7); /*0x4031eb*/
  v9 = *(this + 409) == 0; /*0x4031f3*/
  *(this + 405) = (HWND)v8; /*0x4031fa*/
  if ( v9 ) /*0x403202*/
  {
    v11 = (const char *)*(this + 227); /*0x40320a*/
    *(this + 409) = (HWND)1; /*0x40320b*/
    CWnd::SetWindowTextA(v3, v11); /*0x403211*/
    SetTimer(*(this + 8), 1u, uElapse, 0); /*0x403222*/
    CWnd::EnableWindow(DlgItem, 0); /*0x40322c*/
    sub_4029E0((CWnd *)this, 1); /*0x403234*/
  }
  else
  {
    v12 = (const char *)*(this + 225); /*0x403241*/
    *(this + 409) = 0; /*0x403242*/
    CWnd::SetWindowTextA(v3, v12); /*0x40324c*/
    KillTimer(*(this + 8), 1u); /*0x403256*/
    CWnd::EnableWindow(DlgItem, 1); /*0x40325f*/
  }
  result = String[0] - 16; /*0x403268*/
  v15 = -1; /*0x40326b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String[0] - 1) <= 0 ) /*0x403280*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x40328a*/
  return result; /*0x40328c*/
}