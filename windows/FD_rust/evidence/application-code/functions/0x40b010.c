// rea decompile_all
// name: sub_40B010
// address: 0x40b010
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

WPARAM __thiscall sub_40B010(CWnd *this, int a2, int a3)
{
  CWnd *v3; // ebp
  int v4; // eax
  int v5; // edi
  const unsigned __int8 **v6; // esi
  const char **v7; // ebx
  int v8; // eax
  int v9; // ebp
  int v10; // eax
  const char *v11; // ebx
  const char **v12; // edi
  int v13; // eax
  int v14; // eax
  int v15; // edi
  int v16; // ebx
  const unsigned __int8 *v17; // edi
  __int16 v18; // ax
  volatile signed __int32 *v19; // edi
  __int16 v20; // cx
  __int16 v21; // dx
  int v22; // ebx
  const char *v23; // edi
  __int16 v24; // ax
  volatile signed __int32 *v25; // edi
  char *v26; // eax
  const unsigned __int8 *v28; // [esp-8h] [ebp-4Ch]
  int v29; // [esp+14h] [ebp-30h]
  const char *v30; // [esp+18h] [ebp-2Ch] BYREF
  char *v31; // [esp+1Ch] [ebp-28h]
  char *v32; // [esp+20h] [ebp-24h] BYREF
  WPARAM wParam; // [esp+24h] [ebp-20h]
  CWnd *v34; // [esp+28h] [ebp-1Ch]
  int v35; // [esp+2Ch] [ebp-18h]
  CListCtrl *DlgItem; // [esp+30h] [ebp-14h]
  int v37; // [esp+34h] [ebp-10h]
  int v38; // [esp+40h] [ebp-4h]

  v3 = this; /*0x40b037*/
  v34 = this; /*0x40b039*/
  DlgItem = CWnd::GetDlgItem(this, 1276); /*0x40b049*/
  wParam = 0; /*0x40b04d*/
  v29 = -1; /*0x40b051*/
  v4 = sub_4200D6(); /*0x40b059*/
  if ( !v4 ) /*0x40b067*/
    sub_4010C0(-2147467259); /*0x40b06e*/
  v32 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x40b07f*/
  v5 = -20 - a2; /*0x40b08c*/
  v38 = 0; /*0x40b08e*/
  v31 = 0; /*0x40b092*/
  v6 = (const unsigned __int8 **)(a2 + 20); /*0x40b096*/
  v35 = -20 - a2; /*0x40b099*/
  while ( 1 ) /*0x40b0a3*/
  {
    v7 = (const char **)(v6 - 5); /*0x40b0a3*/
    if ( !_mbscmp(*(v6 - 5), "NULL") ) /*0x40b0ac*/
      break; /*0x40b0ac*/
    v28 = *v6; /*0x40b0c8*/
    v30 = 0; /*0x40b0c9*/
    if ( !_mbscmp(v28, "EPROM1") ) /*0x40b0d1*/
    {
      if ( v29 ) /*0x40b0e7*/
      {
        v29 = 0; /*0x40b0ec*/
        v31 = (char *)v6 + v5; /*0x40b0f4*/
      }
      v30 = (char *)v3 + 9373; /*0x40b0fe*/
    }
    if ( !_mbscmp(*v6, "EPROM") ) /*0x40b10a*/
    {
      if ( v29 != 1 ) /*0x40b124*/
      {
        v29 = 1; /*0x40b126*/
        v31 = (char *)v6 + v5; /*0x40b12d*/
      }
      v30 = (char *)v3 + 9881; /*0x40b137*/
    }
    if ( !_mbscmp(*v6, "SRAM1") ) /*0x40b143*/
    {
      if ( v29 != 2 ) /*0x40b15d*/
      {
        v29 = 2; /*0x40b162*/
        v31 = (char *)v6 + v5; /*0x40b166*/
      }
      v30 = (char *)v3 + 9627; /*0x40b170*/
    }
    if ( !_mbscmp(*v6, "SRAM") ) /*0x40b17c*/
    {
      if ( v29 != 3 ) /*0x40b196*/
      {
        v29 = 3; /*0x40b19b*/
        v31 = (char *)v6 + v5; /*0x40b19f*/
      }
      v30 = (char *)v3 + 10135; /*0x40b1a9*/
    }
    if ( !_mbscmp(*v6, "DEFAULT") ) /*0x40b1b5*/
    {
      if ( v29 != 4 ) /*0x40b1cf*/
      {
        v29 = 4; /*0x40b1d1*/
        v31 = (char *)v6 + v5; /*0x40b1d8*/
      }
      v30 = (char *)v3 + 10389; /*0x40b1e2*/
    }
    if ( v30 ) /*0x40b1eb*/
    {
      v8 = (int)(*(v6 - 3) - 16); /*0x40b1f7*/
      if ( *(int *)(v8 + 12) > 1 ) /*0x40b1fe*/
        sub_401350(v6 - 3, *(_DWORD *)(v8 + 4)); /*0x40b206*/
      v9 = atoi((const char *)*(v6 - 3)); /*0x40b213*/
      v10 = (int)(*v7 - 16); /*0x40b217*/
      if ( *(int *)(v10 + 12) > 1 ) /*0x40b221*/
        sub_401350(v6 - 5, *(_DWORD *)(v10 + 4)); /*0x40b229*/
      v11 = *v7; /*0x40b239*/
      v12 = (const char **)&v31[a2]; /*0x40b23b*/
      v13 = *(_DWORD *)&v31[a2] - 16; /*0x40b23e*/
      if ( *(int *)(v13 + 12) > 1 ) /*0x40b245*/
        sub_401350(&v31[a2], *(_DWORD *)(v13 + 4)); /*0x40b24d*/
      v37 = atoi(*v12); /*0x40b25b*/
      v14 = atoi(v11); /*0x40b25f*/
      v15 = v14 - v37; /*0x40b26d*/
      if ( v9 != 1 ) /*0x40b272*/
      {
        if ( v9 == 2 && _mbscmp(*(v6 - 4), &byte_4546A8) ) /*0x40b3ac*/
        {
          v20 = (unsigned __int8)v30[v15 + 1]; /*0x40b3ca*/
          v21 = (unsigned __int8)v30[v15]; /*0x40b3d0*/
          if ( a3 ) /*0x40b3d5*/
            v21 <<= 8; /*0x40b3dd*/
          else
            v20 <<= 8; /*0x40b3d7*/
          v22 = (unsigned __int16)(v21 | v20); /*0x40b3eb*/
          v23 = (const char *)(sub_4020F0((volatile signed __int32 *)*(v6 - 1) - 4) + 4); /*0x40b3f3*/
          v30 = v23; /*0x40b3f6*/
          LOBYTE(v38) = 2; /*0x40b400*/
          if ( _mbscmp((const unsigned __int8 *)v23, &byte_4546A0) ) /*0x40b405*/
          {
            if ( *((int *)v23 - 1) > 1 ) /*0x40b41a*/
            {
              sub_401350(&v30, *((_DWORD *)v23 - 3)); /*0x40b424*/
              v23 = v30; /*0x40b429*/
            }
            v24 = atoi(v23); /*0x40b42e*/
            LOWORD(v22) = sub_411D70(v22, v24); /*0x40b443*/
          }
          sub_403480((int *)&v32, "%d", (__int16)v22); /*0x40b454*/
          CListCtrl::SetItemText(DlgItem, wParam, 2, v32); /*0x40b46c*/
          v25 = (volatile signed __int32 *)(v23 - 16); /*0x40b471*/
          LOBYTE(v38) = 0; /*0x40b474*/
          if ( _InterlockedDecrement(v25 + 3) <= 0 ) /*0x40b486*/
            (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v25 + 4))(v25); /*0x40b490*/
        }
LABEL_54:
        v3 = v34; /*0x40b492*/
        v5 = v35; /*0x40b496*/
        goto LABEL_55; /*0x40b496*/
      }
      if ( !_mbscmp(*(v6 - 4), &byte_4546A8) ) /*0x40b281*/
        goto LABEL_54; /*0x40b281*/
      v16 = (unsigned __int8)v30[v15]; /*0x40b2a6*/
      v17 = (const unsigned __int8 *)(sub_4020F0((volatile signed __int32 *)*(v6 - 1) - 4) + 4); /*0x40b2ae*/
      v30 = (const char *)v17; /*0x40b2b1*/
      LOBYTE(v38) = 1; /*0x40b2bb*/
      if ( !_mbscmp(v17, &byte_4546A4) ) /*0x40b2c0*/
        v16 = (unsigned __int16)(char)v16; /*0x40b2d5*/
      if ( _mbscmp(v17, &byte_4546A4) && _mbscmp(v17, &byte_4546A0) ) /*0x40b2f5*/
      {
        if ( *((int *)v17 - 1) > 1 ) /*0x40b30a*/
        {
          sub_401350(&v30, *((_DWORD *)v17 - 3)); /*0x40b314*/
          v17 = (const unsigned __int8 *)v30; /*0x40b319*/
        }
        v18 = atoi((const char *)v17); /*0x40b31e*/
        LOWORD(v16) = sub_411D70(v16, v18); /*0x40b333*/
      }
      sub_403480((int *)&v32, "%d", (__int16)v16); /*0x40b344*/
      CListCtrl::SetItemText(DlgItem, wParam, 2, v32); /*0x40b35c*/
      v19 = (volatile signed __int32 *)(v17 - 16); /*0x40b361*/
      LOBYTE(v38) = 0; /*0x40b364*/
      if ( _InterlockedDecrement(v19 + 3) > 0 ) /*0x40b376*/
        goto LABEL_54; /*0x40b376*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v19 + 4))(v19); /*0x40b384*/
      ++wParam; /*0x40b386*/
      v3 = v34; /*0x40b38a*/
      v5 = v35; /*0x40b38e*/
      v6 += 9; /*0x40b392*/
    }
    else
    {
LABEL_55:
      ++wParam; /*0x40b49a*/
      v6 += 9; /*0x40b49e*/
    }
  }
  v26 = v32 - 16; /*0x40b4aa*/
  v38 = -1; /*0x40b4ad*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v32 - 1) <= 0 ) /*0x40b4c2*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v26 + 4))(v26); /*0x40b4cc*/
  return wParam; /*0x40b4d2*/
}