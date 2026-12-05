// rea decompile_all
// name: fptc
// address: 0x404df0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __stdcall fptc(UINT uTimerID, UINT uMsg, CWnd *dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
{
  CWnd *v5; // esi
  int v6; // ebx
  CWnd *DlgItem; // edi
  int v8; // eax
  DWORD_PTR v9; // esi
  unsigned __int16 v10[10]; // [esp+10h] [ebp-34h] BYREF
  _BYTE v11[20]; // [esp+24h] [ebp-20h] BYREF
  int v12; // [esp+40h] [ebp-4h]

  v5 = dwUser; /*0x404e16*/
  v6 = -1; /*0x404e1a*/
  if ( *((_DWORD *)dwUser + 414) == 2 ) /*0x404e26*/
  {
    if ( !sub_4016F0((int)dwUser, (int)v11) ) /*0x404e71*/
      return; /*0x404e71*/
    if ( sub_401410(v5) ) /*0x404e79*/
      v6 = sub_414C30(v11); /*0x404e92*/
    sub_4049F0((int)v5, (int)v11); /*0x404e9b*/
  }
  else
  {
    if ( !sub_401490((int)dwUser, v10) ) /*0x404e34*/
      return; /*0x404e34*/
    if ( sub_401410(v5) ) /*0x404e3c*/
      v6 = sub_414B60(v10); /*0x404e55*/
    sub_4045D0((int)v5, (__int16 *)v10); /*0x404e5e*/
  }
  if ( v6 != -1 ) /*0x404ea3*/
  {
    DlgItem = CWnd::GetDlgItem(v5, 1295); /*0x404eb5*/
    v8 = sub_4200D6(); /*0x404eb7*/
    if ( !v8 ) /*0x404ec5*/
      sub_4010C0(-2147467259); /*0x404ecc*/
    dwUser = (CWnd *)((*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16); /*0x404edd*/
    v12 = 0; /*0x404eec*/
    sub_403480((int *)&dwUser, "%d", v6); /*0x404ef4*/
    v9 = (DWORD_PTR)dwUser; /*0x404ef9*/
    CWnd::SetWindowTextA(DlgItem, (const char *)dwUser); /*0x404f03*/
    v12 = -1; /*0x404f0b*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v9 - 16 + 12)) <= 0 ) /*0x404f20*/
      (*(void (__thiscall **)(_DWORD, DWORD_PTR))(**(_DWORD **)(v9 - 16) + 4))(*(_DWORD *)(v9 - 16), v9 - 16); /*0x404f2a*/
  }
}