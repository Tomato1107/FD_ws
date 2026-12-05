// rea decompile_all
// name: sub_401840
// address: 0x401840
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_401840(CWnd *this)
{
  CWnd *DlgItem; // eax
  HWND v3; // [esp-8h] [ebp-Ch]

  if ( *((_DWORD *)this + 399) != -1 ) /*0x40184c*/
    timeKillEvent(*((_DWORD *)this + 399)); /*0x40184f*/
  v3 = (HWND)*((_DWORD *)this + 8); /*0x40185a*/
  *((_DWORD *)this + 399) = -1; /*0x40185b*/
  KillTimer(v3, 1u); /*0x401865*/
  DlgItem = CWnd::GetDlgItem(this, 1285); /*0x401872*/
  CWnd::SetWindowTextA(DlgItem, *((const char **)this + 225)); /*0x401880*/
  *((_DWORD *)this + 409) = 0; /*0x401885*/
}