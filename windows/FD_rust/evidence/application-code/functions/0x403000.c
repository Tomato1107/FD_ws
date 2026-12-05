// rea decompile_all
// name: sub_403000
// address: 0x403000
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_403000(CDialog *this, struct tagMSG *a2)
{
  WPARAM wParam; // eax
  CWnd *DlgItem; // eax
  CWnd *v5; // eax

  if ( a2->message == 256 ) /*0x40300f*/
  {
    wParam = a2->wParam; /*0x403011*/
    if ( wParam == 13 ) /*0x403017*/
    {
      if ( GetKeyState(16) >= 0 ) /*0x40306d*/
        sub_402560(this); /*0x403071*/
    }
    else if ( wParam == 83 && GetKeyState(17) < 0 ) /*0x403029*/
    {
      DlgItem = CWnd::GetDlgItem(this, 1257); /*0x403032*/
      CWnd::ShowWindow(DlgItem, 1); /*0x40303b*/
      v5 = CWnd::GetDlgItem(this, 1267); /*0x403047*/
      CWnd::ShowWindow(v5, 1); /*0x403050*/
      return CDialog::PreTranslateMessage(this, a2); /*0x40305f*/
    }
  }
  return CDialog::PreTranslateMessage(this, a2); /*0x40305d*/
}