// rea decompile_all
// name: sub_401410
// address: 0x401410
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_401410(CWnd *this)
{
  int v2; // eax
  int v3; // ecx
  CWnd *DlgItem; // edi
  CWnd *v6; // ebx

  if ( *((_DWORD *)this + 411) ) /*0x401413*/
  {
    v2 = *((_DWORD *)this + 413); /*0x40141c*/
    if ( !v2 ) /*0x401424*/
      return 1; /*0x40143d*/
    v3 = *((_DWORD *)this + 412); /*0x401426*/
    if ( v3 < v2 ) /*0x40142e*/
    {
      *((_DWORD *)this + 412) = v3 + 1; /*0x401431*/
      return 1; /*0x401431*/
    }
    *((_DWORD *)this + 411) = 0; /*0x401447*/
    DlgItem = CWnd::GetDlgItem(this, 1291); /*0x40145d*/
    v6 = CWnd::GetDlgItem(this, 1293); /*0x401464*/
    CWnd::SetWindowTextA(DlgItem, *((const char **)this + 228)); /*0x40146f*/
    CWnd::EnableWindow(v6, 1); /*0x401478*/
  }
  return 0; /*0x40143c*/
}