// rea decompile_all
// name: sub_409AB0
// address: 0x409ab0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409AB0(const char **this)
{
  HWND *DlgItem; // edi
  LONG WindowLongA; // eax
  LRESULT v4; // eax
  int v5; // eax
  int v6; // ecx
  volatile signed __int32 *v7; // eax
  _DWORD v9[5]; // [esp-4h] [ebp-14h] BYREF

  CDialog::OnInitDialog((CDialog *)this); /*0x409ab6*/
  DlgItem = (HWND *)CWnd::GetDlgItem((CWnd *)this, 1276); /*0x409ac7*/
  WindowLongA = GetWindowLongA(DlgItem[8], -16); /*0x409acf*/
  SetWindowLongA(DlgItem[8], -16, WindowLongA & 0xFFFFFFFC | 1); /*0x409ae2*/
  v4 = SendMessageA(DlgItem[8], 0x1037u, 0, 0); /*0x409afb*/
  SendMessageA(DlgItem[8], 0x1036u, 0, v4 | 0x21); /*0x409b0c*/
  CListCtrl::InsertColumn((CListCtrl *)DlgItem, 0, *(this + 3009), 0, 60, -1); /*0x409b1f*/
  CListCtrl::InsertColumn((CListCtrl *)DlgItem, 1u, *(this + 3008), 0, 160, -1); /*0x409b38*/
  CListCtrl::InsertColumn((CListCtrl *)DlgItem, 2u, *(this + 3012), 0, 80, -1); /*0x409b4e*/
  CListCtrl::InsertColumn((CListCtrl *)DlgItem, 3u, *(this + 3010), 0, 80, -1); /*0x409b64*/
  CListCtrl::InsertColumn((CListCtrl *)DlgItem, 4u, *(this + 3011), 0, 80, -1); /*0x409b7a*/
  v5 = (int)*(this + 3001); /*0x409b7f*/
  v9[0] = v6; /*0x409b85*/
  v9[4] = v9; /*0x409b89*/
  v7 = sub_4020F0((volatile signed __int32 *)(v5 - 16)); /*0x409b90*/
  sub_4098F0((int)this, (char *)v7 + 16); /*0x409b9f*/
  return 1; /*0x409ba4*/
}