// rea decompile_all
// name: sub_406090
// address: 0x406090
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_406090(CWnd *this, char *String, WPARAM wParam, int a4)
{
  WPARAM v6; // ebp
  int v7; // eax
  struct CWnd *DlgItem; // esi
  struct CWnd *v9; // ebx
  const char *v10; // eax
  int v11; // eax
  int v12; // esi
  char *v13; // eax

  if ( (int)String > 12 ) /*0x4060bd*/
    return *(_DWORD *)(*(_DWORD *)(*((_DWORD *)this + 59) + 8) + 1040); /*0x4060c8*/
  if ( a4 == 2 ) /*0x4060d8*/
    v6 = dword_4660C0[(_DWORD)String]; /*0x4060e3*/
  else
    v6 = ::wParam[(_DWORD)String]; /*0x4060da*/
  if ( v6 == -1 ) /*0x4060ed*/
    return *(_DWORD *)(*(_DWORD *)(*((_DWORD *)this + 59) + 8) + 1040); /*0x4060f8*/
  v7 = sub_4200D6(); /*0x406103*/
  if ( !v7 ) /*0x406111*/
    sub_4010C0(-2147467259); /*0x406118*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16); /*0x406129*/
  DlgItem = CWnd::GetDlgItem(this, 1173); /*0x406148*/
  v9 = CWnd::GetDlgItem(this, 1177); /*0x406161*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Eu, v6, 0); /*0x406163*/
  SendMessageA(*((HWND *)v9 + 8), 0x14Eu, wParam, 0); /*0x406175*/
  CWnd::GetWindowTextA(&String); /*0x40617e*/
  v10 = String; /*0x406183*/
  if ( *((int *)String - 1) > 1 ) /*0x40618b*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x406195*/
    v10 = String; /*0x40619a*/
  }
  v11 = atoi(v10); /*0x40619f*/
  v12 = sub_415640(v11, wParam); /*0x4061bb*/
  v13 = String - 16; /*0x4061c1*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x4061d9*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v13 + 4))(v13); /*0x4061e3*/
  return v12; /*0x4061e7*/
}