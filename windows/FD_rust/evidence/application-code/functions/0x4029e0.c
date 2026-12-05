// rea decompile_all
// name: sub_4029E0
// address: 0x4029e0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_4029E0(CWnd *this, int a2)
{
  int v3; // eax
  char *v4; // eax
  char *v5; // eax
  int v6; // edi
  int v7; // eax
  char *v8; // eax
  int v9; // eax
  int v10; // ecx
  char *result; // eax
  int v12; // [esp-4h] [ebp-30h]
  char *String; // [esp+14h] [ebp-18h] BYREF
  int v14; // [esp+18h] [ebp-14h]
  struct CWnd *DlgItem; // [esp+1Ch] [ebp-10h]
  int v16; // [esp+28h] [ebp-4h]

  CWnd::GetDlgItem(this, 1258); /*0x402a0e*/
  CWnd::GetDlgItem(this, 1263); /*0x402a1c*/
  DlgItem = CWnd::GetDlgItem(this, 1264); /*0x402a2f*/
  v3 = sub_4200D6(); /*0x402a33*/
  if ( !v3 ) /*0x402a41*/
    sub_4010C0(-2147467259); /*0x402a48*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x402a59*/
  v16 = 0; /*0x402a64*/
  CWnd::GetWindowTextA(&String); /*0x402a6c*/
  v4 = String; /*0x402a71*/
  if ( *((int *)String - 1) > 1 ) /*0x402a7d*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402a87*/
    v4 = String; /*0x402a8c*/
  }
  v14 = atoi(v4); /*0x402a96*/
  CWnd::GetWindowTextA(&String); /*0x402aa4*/
  v5 = String; /*0x402aa9*/
  if ( *((int *)String - 1) > 1 ) /*0x402ab0*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402aba*/
    v5 = String; /*0x402abf*/
  }
  v6 = atoi(v5); /*0x402ac9*/
  v7 = *((_DWORD *)this + 414); /*0x402acb*/
  if ( v7 != 1 && v7 != 2 && v6 < 0 ) /*0x402adf*/
    v6 = -v6 | 0x8000; /*0x402ae3*/
  CWnd::GetWindowTextA(&String); /*0x402af2*/
  v8 = String; /*0x402af7*/
  if ( *((int *)String - 1) > 1 ) /*0x402afe*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402b08*/
    v8 = String; /*0x402b0d*/
  }
  v9 = atoi(v8); /*0x402b12*/
  if ( v9 < 0 ) /*0x402b1c*/
    v9 = -v9 | 0x400; /*0x402b20*/
  if ( a2 == 1 ) /*0x402b2b*/
  {
    v10 = *((_DWORD *)this + 404); /*0x402b2d*/
    if ( *((_DWORD *)this + 406) == v10 ) /*0x402b39*/
      v10 = *((_DWORD *)this + 405); /*0x402b3b*/
    v12 = *((_DWORD *)this + 401); /*0x402b47*/
    *((_DWORD *)this + 406) = v10; /*0x402b48*/
    sub_401BA0(this, *((unsigned __int16 *)this + 812), v6, v9, v14, v12); /*0x402b5d*/
  }
  else if ( a2 == 2 ) /*0x402b62*/
  {
    if ( *((_DWORD *)this + 408) ) /*0x402b64*/
    {
      *((_DWORD *)this + 406) -= *((_DWORD *)this + 407); /*0x402b95*/
      if ( *((_DWORD *)this + 406) <= *((_DWORD *)this + 404) ) /*0x402ba7*/
        *((_DWORD *)this + 408) = 0; /*0x402ba9*/
    }
    else
    {
      *((_DWORD *)this + 406) += *((_DWORD *)this + 407); /*0x402b73*/
      if ( *((_DWORD *)this + 406) >= *((_DWORD *)this + 405) ) /*0x402b85*/
        *((_DWORD *)this + 408) = 1; /*0x402b87*/
    }
    sub_401BA0(this, *((unsigned __int16 *)this + 812), v6, v9, v14, *((_DWORD *)this + 401)); /*0x402bcb*/
  }
  result = String - 16; /*0x402bd4*/
  v16 = -1; /*0x402bd7*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x402bec*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x402bf6*/
  return result; /*0x402bf8*/
}