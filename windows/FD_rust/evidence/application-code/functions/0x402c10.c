// rea decompile_all
// name: sub_402C10
// address: 0x402c10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_402C10(HWND *this)
{
  int v2; // eax
  char *v3; // eax
  __int16 v4; // si
  char *result; // eax
  char *String; // [esp+10h] [ebp-10h] BYREF
  int v7; // [esp+1Ch] [ebp-4h]

  CWnd::GetDlgItem((CWnd *)this, 1288); /*0x402c3b*/
  v2 = sub_4200D6(); /*0x402c42*/
  if ( !v2 ) /*0x402c50*/
    sub_4010C0(-2147467259); /*0x402c57*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16); /*0x402c68*/
  v7 = 0; /*0x402c73*/
  CWnd::GetWindowTextA(&String); /*0x402c7b*/
  v3 = String; /*0x402c80*/
  if ( *((int *)String - 1) > 1 ) /*0x402c88*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x402c92*/
    v3 = String; /*0x402c97*/
  }
  v4 = atoi(v3); /*0x402ca4*/
  sub_4131A0(v4); /*0x402caf*/
  sub_4131E0(-v4); /*0x402cb9*/
  InvalidateRect(*(this + 239), 0, 0); /*0x402cc9*/
  result = String - 16; /*0x402cd3*/
  v7 = -1; /*0x402cd6*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x402ceb*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x402cf5*/
  return result; /*0x402cf7*/
}