// rea decompile_all
// name: sub_402560
// address: 0x402560
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_402560(CWnd *this)
{
  int v2; // eax
  char *v3; // eax
  LPARAM v4; // edi
  char *v5; // eax
  char *v6; // eax
  int v7; // ebx
  int v8; // eax
  char *v9; // eax
  int v10; // eax
  char *result; // eax
  char *String; // [esp+14h] [ebp-20h] BYREF
  CWnd *v13; // [esp+18h] [ebp-1Ch]
  struct CWnd *v14; // [esp+1Ch] [ebp-18h]
  struct CWnd *DlgItem; // [esp+20h] [ebp-14h]
  int v16; // [esp+24h] [ebp-10h]
  int v17; // [esp+30h] [ebp-4h]

  CWnd::GetDlgItem(this, 1263); /*0x40258e*/
  DlgItem = CWnd::GetDlgItem(this, 1264); /*0x4025a8*/
  CWnd::GetDlgItem(this, 1258); /*0x4025ac*/
  v13 = CWnd::GetDlgItem(this, 1259); /*0x4025c8*/
  v14 = CWnd::GetDlgItem(this, 1105); /*0x4025d1*/
  v2 = sub_4200D6(); /*0x4025d5*/
  if ( !v2 ) /*0x4025e3*/
    sub_4010C0(-2147467259); /*0x4025ea*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16); /*0x4025fb*/
  v17 = 0; /*0x402606*/
  CWnd::GetWindowTextA(&String); /*0x40260e*/
  v3 = String; /*0x402613*/
  if ( *((int *)String - 1) > 1 ) /*0x40261b*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402625*/
    v3 = String; /*0x40262a*/
  }
  v4 = atoi(v3); /*0x402634*/
  CWnd::GetWindowTextA(&String); /*0x402640*/
  v5 = String; /*0x402645*/
  if ( *((int *)String - 1) > 1 ) /*0x402651*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x40265b*/
    v5 = String; /*0x402660*/
  }
  v16 = atoi(v5); /*0x402674*/
  CWnd::GetWindowTextA(&String); /*0x402678*/
  v6 = String; /*0x40267d*/
  if ( *((int *)String - 1) > 1 ) /*0x402684*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x40268e*/
    v6 = String; /*0x402693*/
  }
  v7 = atoi(v6); /*0x4026b0*/
  SendMessageA(*((HWND *)v14 + 8), 0x405u, 1u, v4); /*0x4026b2*/
  v8 = *((_DWORD *)this + 414); /*0x4026b8*/
  if ( v8 != 2 && v8 != 1 && v7 < 0 ) /*0x4026ca*/
    v7 = -v7 | 0x8000; /*0x4026ce*/
  if ( v4 <= 30719 ) /*0x4026da*/
  {
    if ( v4 < -30719 ) /*0x4026ee*/
    {
      v4 = -30719; /*0x4026f0*/
      CWnd::SetWindowTextA(v13, "-30719"); /*0x4026fe*/
    }
  }
  else
  {
    v4 = 30719; /*0x4026dc*/
    CWnd::SetWindowTextA(v13, "30719"); /*0x4026e6*/
  }
  CWnd::GetWindowTextA(&String); /*0x40270c*/
  v9 = String; /*0x402711*/
  if ( *((int *)String - 1) > 1 ) /*0x402719*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402723*/
    v9 = String; /*0x402728*/
  }
  v10 = atoi(v9); /*0x40272d*/
  if ( v10 < 0 ) /*0x402737*/
    v10 = -v10 | 0x400; /*0x40273b*/
  sub_401BA0(this, v4, v7, v10, v16, *((_DWORD *)this + 401)); /*0x402751*/
  result = String - 16; /*0x40275a*/
  v17 = -1; /*0x40275d*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x402772*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x40277c*/
  return result; /*0x40277e*/
}