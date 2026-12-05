// rea decompile_all
// name: sub_405D00
// address: 0x405d00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

LRESULT __thiscall sub_405D00(CWnd *this)
{
  struct CWnd *DlgItem; // ebx
  int v3; // eax
  int i; // esi

  sub_415950(); /*0x405d0f*/
  DlgItem = CWnd::GetDlgItem(this, 1174); /*0x405d2a*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Bu, 0, 0); /*0x405d35*/
  v3 = *(_DWORD *)(*((_DWORD *)this + 59) + 8); /*0x405d3d*/
  for ( i = 0; i < *(_DWORD *)(v3 + 1028); ++i ) /*0x405d48*/
  {
    SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 0, *(_DWORD *)(v3 + 4 * i + 4)); /*0x405d60*/
    v3 = *(_DWORD *)(*((_DWORD *)this + 59) + 8); /*0x405d68*/
  }
  return SendMessageA(*((HWND *)DlgItem + 8), 0x14Eu, 0, 0); /*0x405d83*/
}