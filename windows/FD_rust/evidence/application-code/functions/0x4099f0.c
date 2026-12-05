// rea decompile_all
// name: sub_4099F0
// address: 0x4099f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4099F0(CWnd *this, int a2)
{
  HWND *DlgItem; // ebx
  WPARAM v3; // edi
  const char **i; // esi
  int result; // eax

  DlgItem = (HWND *)CWnd::GetDlgItem(this, 1276); /*0x409a01*/
  SendMessageA(DlgItem[8], 0x1009u, 0, 0); /*0x409a0c*/
  v3 = 0; /*0x409a16*/
  for ( i = (const char **)(a2 + 12); ; i += 9 ) /*0x409a18*/
  {
    result = _mbscmp((const unsigned __int8 *)*(i - 3), "NULL"); /*0x409a29*/
    if ( !result ) /*0x409a33*/
      break; /*0x409a33*/
    CListCtrl::InsertItem((CListCtrl *)DlgItem, 1u, v3, *(i - 3), 0, 0, 0, 0); /*0x409a46*/
    CListCtrl::SetItemText((CListCtrl *)DlgItem, v3, 1, *(i - 2)); /*0x409a54*/
    CListCtrl::SetItemText((CListCtrl *)DlgItem, v3, 2, *i); /*0x409a61*/
    CListCtrl::SetItemText((CListCtrl *)DlgItem, v3, 3, i[2]); /*0x409a6f*/
    CListCtrl::SetItemText((CListCtrl *)DlgItem, v3++, 4, i[3]); /*0x409a7d*/
  }
  return result; /*0x409a88*/
}