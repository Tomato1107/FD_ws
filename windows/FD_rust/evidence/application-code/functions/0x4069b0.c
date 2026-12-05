// rea decompile_all
// name: sub_4069B0
// address: 0x4069b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_4069B0(CWnd *this, int ArgList, int a3)
{
  int v4; // eax
  struct CWnd *DlgItem; // eax
  char *v6; // esi
  HWND *v7; // edi
  LRESULT v8; // ebx
  char *result; // eax
  char *v10; // [esp+10h] [ebp-28h] BYREF
  LPARAM lParam[6]; // [esp+14h] [ebp-24h] BYREF
  int v12; // [esp+34h] [ebp-4h]

  v4 = sub_4200D6(); /*0x4069d8*/
  if ( !v4 ) /*0x4069e6*/
    sub_4010C0(-2147467259); /*0x4069ed*/
  v10 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x4069fe*/
  v12 = 0; /*0x406a11*/
  sub_403480((int *)&v10, "%d", ArgList); /*0x406a19*/
  DlgItem = CWnd::GetDlgItem(this, 1172); /*0x406a28*/
  v6 = v10; /*0x406a2d*/
  lParam[0] = 2; /*0x406a31*/
  v7 = (HWND *)DlgItem; /*0x406a3d*/
  if ( *((int *)v10 - 1) > 1 ) /*0x406a3f*/
  {
    sub_401350(&v10, *((_DWORD *)v10 - 3)); /*0x406a49*/
    v6 = v10; /*0x406a4e*/
  }
  lParam[1] = (LPARAM)v6; /*0x406a59*/
  v8 = SendMessageA(v7[8], 0x100Du, 0xFFFFFFFF, (LPARAM)lParam); /*0x406a6c*/
  if ( v8 != -1 ) /*0x406a71*/
  {
    sub_403480((int *)&v10, "%d", a3); /*0x406a82*/
    v6 = v10; /*0x406a87*/
    CListCtrl::SetItemText((CListCtrl *)v7, v8, 0, v10); /*0x406a94*/
  }
  result = v6 - 16; /*0x406a99*/
  v12 = -1; /*0x406a9c*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v6 - 1) <= 0 ) /*0x406ab1*/
    return (char *)(*(int (__thiscall **)(_DWORD, char *))(**(_DWORD **)result + 4))(*(_DWORD *)result, v6 - 16); /*0x406abb*/
  return result; /*0x406abd*/
}