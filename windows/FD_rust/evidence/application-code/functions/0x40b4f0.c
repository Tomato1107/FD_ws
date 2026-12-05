// rea decompile_all
// name: sub_40B4F0
// address: 0x40b4f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

WPARAM __thiscall sub_40B4F0(CWnd *this, int a2, int a3)
{
  int v3; // eax
  int v4; // edi
  const unsigned __int8 **v5; // esi
  const char **v6; // ebx
  char *v7; // ebp
  int v8; // eax
  const char *v9; // ebx
  int v10; // eax
  int v11; // eax
  int v12; // edi
  char *v13; // eax
  int v15; // [esp+14h] [ebp-2Ch]
  char *v16; // [esp+18h] [ebp-28h]
  char *v18; // [esp+20h] [ebp-20h] BYREF
  WPARAM wParam; // [esp+24h] [ebp-1Ch]
  int v20; // [esp+28h] [ebp-18h]
  int v21; // [esp+2Ch] [ebp-14h]
  CListCtrl *DlgItem; // [esp+30h] [ebp-10h]
  int v23; // [esp+3Ch] [ebp-4h]

  DlgItem = CWnd::GetDlgItem(this, 1276); /*0x40b527*/
  wParam = 0; /*0x40b52b*/
  v15 = -1; /*0x40b52f*/
  v3 = sub_4200D6(); /*0x40b537*/
  if ( !v3 ) /*0x40b545*/
    sub_4010C0(-2147467259); /*0x40b54c*/
  v18 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x40b55d*/
  v4 = -20 - a2; /*0x40b56a*/
  v23 = 0; /*0x40b56c*/
  v16 = 0; /*0x40b570*/
  v5 = (const unsigned __int8 **)(a2 + 20); /*0x40b574*/
  v20 = -20 - a2; /*0x40b577*/
  while ( 1 ) /*0x40b583*/
  {
    v6 = (const char **)(v5 - 5); /*0x40b583*/
    if ( !_mbscmp(*(v5 - 5), "NULL") ) /*0x40b58c*/
      break; /*0x40b58c*/
    v7 = 0; /*0x40b5a9*/
    if ( !_mbscmp(*v5, "INFO") ) /*0x40b5ab*/
    {
      if ( v15 ) /*0x40b5bb*/
      {
        v15 = 0; /*0x40b5c0*/
        v16 = (char *)v5 + v4; /*0x40b5c4*/
      }
      v7 = (char *)this + 10644; /*0x40b5cc*/
    }
    if ( !_mbscmp(*v5, "EPROM") ) /*0x40b5da*/
    {
      if ( v15 != 1 ) /*0x40b5ef*/
      {
        v15 = 1; /*0x40b5f4*/
        v16 = (char *)v5 + v4; /*0x40b5f8*/
      }
      v7 = (char *)this + 10900; /*0x40b600*/
    }
    if ( !_mbscmp(*v5, "SRAM") ) /*0x40b60e*/
    {
      if ( v15 != 2 ) /*0x40b623*/
      {
        v15 = 2; /*0x40b625*/
        v16 = (char *)v5 + v4; /*0x40b62c*/
      }
      v7 = (char *)this + 11156; /*0x40b634*/
    }
    if ( !_mbscmp(*v5, "RONLY") ) /*0x40b642*/
    {
      if ( v15 != 3 ) /*0x40b657*/
      {
        v15 = 3; /*0x40b65c*/
        v16 = (char *)v5 + v4; /*0x40b660*/
      }
      v7 = (char *)this + 11412; /*0x40b668*/
    }
    if ( !_mbscmp(*v5, "DEFAULT") ) /*0x40b676*/
    {
      if ( v15 != 4 ) /*0x40b68b*/
      {
        v15 = 4; /*0x40b690*/
        v16 = (char *)v5 + v4; /*0x40b694*/
      }
      v7 = (char *)this + 11668; /*0x40b69c*/
    }
    if ( v7 ) /*0x40b6a4*/
    {
      v8 = (int)(*v6 - 16); /*0x40b6ac*/
      if ( *(int *)(v8 + 12) > 1 ) /*0x40b6b3*/
        sub_401350(v5 - 5, *(_DWORD *)(v8 + 4)); /*0x40b6bb*/
      v9 = *v6; /*0x40b6cb*/
      v10 = *(_DWORD *)&v16[a2] - 16; /*0x40b6d0*/
      if ( *(int *)(v10 + 12) > 1 ) /*0x40b6d7*/
        sub_401350(&v16[a2], *(_DWORD *)(v10 + 4)); /*0x40b6df*/
      v21 = atoi(*(const char **)&v16[a2]); /*0x40b6ed*/
      v11 = atoi(v9); /*0x40b6f1*/
      v12 = v11 - v21; /*0x40b6fc*/
      if ( _mbscmp(*(v5 - 4), &byte_4546A8) ) /*0x40b707*/
      {
        if ( _mbscmp(*(v5 - 1), &byte_4546A4) ) /*0x40b71c*/
          sub_403480((int *)&v18, "%d", *(unsigned __int16 *)&v7[2 * v12]); /*0x40b74a*/
        else
          sub_403480((int *)&v18, "%d", *(__int16 *)&v7[2 * v12]); /*0x40b738*/
        CListCtrl::SetItemText(DlgItem, wParam, 2, v18); /*0x40b762*/
      }
      v4 = v20; /*0x40b767*/
    }
    ++wParam; /*0x40b76b*/
    v5 += 9; /*0x40b76f*/
  }
  v13 = v18 - 16; /*0x40b77b*/
  v23 = -1; /*0x40b77e*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v18 - 1) <= 0 ) /*0x40b793*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v13 + 4))(v13); /*0x40b79d*/
  return wParam; /*0x40b7a3*/
}