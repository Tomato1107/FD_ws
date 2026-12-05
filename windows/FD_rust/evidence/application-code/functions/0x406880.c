// rea decompile_all
// name: sub_406880
// address: 0x406880
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_406880(CWnd *this, int ArgList, char *a3)
{
  int v4; // eax
  HWND *DlgItem; // esi
  LRESULT v6; // eax
  char *v7; // ebp
  LRESULT v8; // eax
  char *result; // eax
  char *v10; // [esp+10h] [ebp-10h] BYREF
  int v11; // [esp+1Ch] [ebp-4h]

  v11 = 0; /*0x4068a6*/
  v4 = sub_4200D6(); /*0x4068ae*/
  if ( !v4 ) /*0x4068bc*/
    sub_4010C0(-2147467259); /*0x4068c3*/
  v10 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x4068d4*/
  LOBYTE(v11) = 1; /*0x4068e7*/
  sub_403480((int *)&v10, "%d", ArgList); /*0x4068ec*/
  DlgItem = (HWND *)CWnd::GetDlgItem(this, 1172); /*0x40690a*/
  v6 = SendMessageA(DlgItem[8], 0x1004u, 0, 0); /*0x406915*/
  v7 = v10; /*0x406917*/
  CListCtrl::InsertItem((CListCtrl *)DlgItem, 1u, v6, v10, 0, 0, 0, 0); /*0x406929*/
  v8 = SendMessageA(DlgItem[8], 0x1004u, 0, 0); /*0x406942*/
  CListCtrl::SetItemText((CListCtrl *)DlgItem, v8 - 1, 1, a3); /*0x406948*/
  LOBYTE(v11) = 0; /*0x406950*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v7 - 1) <= 0 ) /*0x406962*/
    (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v7 - 4) + 4))(*((_DWORD *)v7 - 4), v7 - 16); /*0x40696c*/
  result = a3 - 16; /*0x406972*/
  v11 = -1; /*0x406975*/
  if ( _InterlockedDecrement((volatile signed __int32 *)a3 - 1) <= 0 ) /*0x40698a*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x406994*/
  return result; /*0x406996*/
}