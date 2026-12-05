// rea decompile_all
// name: sub_40BC00
// address: 0x40bc00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40BC00(const unsigned __int8 **Str2)
{
  struct CWnd *DlgItem; // ebp
  int v3; // eax
  LRESULT v4; // esi
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  char **ItemText; // eax
  int v10; // eax
  char **v11; // eax
  int v12; // eax
  char **v13; // eax
  int v14; // eax
  char **v15; // eax
  int v16; // eax
  char *v17; // eax
  unsigned __int8 *v18; // ebx
  char *v19; // eax
  int v20; // ebp
  int v21; // esi
  int v22; // eax
  char *v23; // ebx
  char *v24; // esi
  int v25; // eax
  const char *v26; // eax
  __int16 v27; // ax
  BOOL v28; // eax
  LPCSTR v29; // eax
  int v30; // eax
  char *v31; // eax
  volatile signed __int32 *v32; // eax
  unsigned __int8 *v33; // eax
  char *v34; // eax
  int v35; // [esp-4h] [ebp-4Ch]
  int v36; // [esp-4h] [ebp-4Ch]
  int v37; // [esp+0h] [ebp-48h]
  int v38; // [esp+18h] [ebp-30h] BYREF
  LPCSTR lpText; // [esp+1Ch] [ebp-2Ch] BYREF
  char *String; // [esp+20h] [ebp-28h] BYREF
  char *v41; // [esp+24h] [ebp-24h] BYREF
  volatile signed __int32 *v42; // [esp+28h] [ebp-20h] BYREF
  int v43; // [esp+2Ch] [ebp-1Ch]
  unsigned __int8 *Str1; // [esp+30h] [ebp-18h] BYREF
  int v45; // [esp+34h] [ebp-14h] BYREF
  int v46; // [esp+38h] [ebp-10h]
  int v47; // [esp+44h] [ebp-4h]

  DlgItem = CWnd::GetDlgItem((CWnd *)Str2, 1276); /*0x40bc3a*/
  CWnd::GetDlgItem((CWnd *)Str2, 1277); /*0x40bc3c*/
  CWnd::GetDlgItem((CWnd *)Str2, 1278); /*0x40bc4a*/
  v3 = sub_4200D6(); /*0x40bc4f*/
  if ( !v3 ) /*0x40bc5d*/
    sub_4010C0(-2147467259); /*0x40bc64*/
  v41 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x40bc75*/
  v47 = 0; /*0x40bc80*/
  CWnd::GetWindowTextA(&v41); /*0x40bc88*/
  v4 = SendMessageA(*((HWND *)DlgItem + 8), 0x1042u, 0, 0); /*0x40bca2*/
  if ( v4 == -1 || SendMessageA(*((HWND *)DlgItem + 8), 0x102Cu, v4, 2) != 2 ) /*0x40bcbe*/
    goto LABEL_81; /*0x40bcbe*/
  v5 = sub_4200D6(); /*0x40bcc4*/
  if ( !v5 ) /*0x40bcd2*/
    sub_4010C0(-2147467259); /*0x40bcd9*/
  Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16); /*0x40bcea*/
  LOBYTE(v47) = 1; /*0x40bcee*/
  v6 = sub_4200D6(); /*0x40bcf3*/
  if ( !v6 ) /*0x40bd01*/
    sub_4010C0(-2147467259); /*0x40bd08*/
  v42 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16); /*0x40bd19*/
  LOBYTE(v47) = 2; /*0x40bd1d*/
  v7 = sub_4200D6(); /*0x40bd22*/
  if ( !v7 ) /*0x40bd30*/
    sub_4010C0(-2147467259); /*0x40bd37*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16); /*0x40bd48*/
  LOBYTE(v47) = 3; /*0x40bd4c*/
  v8 = sub_4200D6(); /*0x40bd51*/
  if ( !v8 ) /*0x40bd5f*/
    sub_4010C0(-2147467259); /*0x40bd66*/
  v38 = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x40bd77*/
  LOBYTE(v47) = 4; /*0x40bd85*/
  ItemText = (char **)CListCtrl::GetItemText((int)&v45, v4, 0); /*0x40bd8a*/
  LOBYTE(v47) = 5; /*0x40bd94*/
  sub_4033C0((volatile signed __int32 **)&String, ItemText); /*0x40bd99*/
  v10 = v45 - 16; /*0x40bda2*/
  LOBYTE(v47) = 4; /*0x40bda5*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v45 - 16 + 12)) <= 0 ) /*0x40bdb7*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v10 + 4))(v10); /*0x40bdc1*/
  v11 = (char **)CListCtrl::GetItemText((int)&v45, v4, 1); /*0x40bdcd*/
  LOBYTE(v47) = 6; /*0x40bdd7*/
  sub_4033C0(&v42, v11); /*0x40bddc*/
  v12 = v45 - 16; /*0x40bde5*/
  LOBYTE(v47) = 4; /*0x40bde8*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v45 - 16 + 12)) <= 0 ) /*0x40bdfa*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v12 + 4))(v12); /*0x40be04*/
  v13 = (char **)CListCtrl::GetItemText((int)&v45, v4, 3); /*0x40be10*/
  LOBYTE(v47) = 7; /*0x40be1a*/
  sub_4033C0((volatile signed __int32 **)&v38, v13); /*0x40be1f*/
  v14 = v45 - 16; /*0x40be28*/
  LOBYTE(v47) = 4; /*0x40be2b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v45 - 16 + 12)) <= 0 ) /*0x40be3d*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v14 + 4))(v14); /*0x40be47*/
  v15 = (char **)CListCtrl::GetItemText((int)&v45, v4, 4); /*0x40be53*/
  LOBYTE(v47) = 8; /*0x40be5d*/
  sub_4033C0((volatile signed __int32 **)&Str1, v15); /*0x40be62*/
  v16 = v45 - 16; /*0x40be6b*/
  LOBYTE(v47) = 4; /*0x40be6e*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v45 - 16 + 12)) <= 0 ) /*0x40be80*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v16 + 4))(v16); /*0x40be8a*/
  if ( !*(Str2 + 3022) ) /*0x40be8c*/
    sub_4010C0(-2147467259); /*0x40bea2*/
  if ( _mbscmp(Str1, *(Str2 + 3022)) ) /*0x40bead*/
  {
    v17 = String; /*0x40bec2*/
    if ( *((int *)String - 1) > 1 ) /*0x40beca*/
    {
      sub_401350(&String, *((_DWORD *)String - 3)); /*0x40bed4*/
      v17 = String; /*0x40bed9*/
    }
    v43 = atoi(v17); /*0x40bee3*/
    v18 = (unsigned __int8 *)(Str2 + 9 * v4); /*0x40beea*/
    v46 = atoi(*((const char **)v18 + 58)); /*0x40bef9*/
    v19 = v41; /*0x40befd*/
    if ( *((int *)v41 - 1) > 1 ) /*0x40bf08*/
    {
      sub_401350(&v41, *((_DWORD *)v41 - 3)); /*0x40bf12*/
      v19 = v41; /*0x40bf17*/
    }
    v20 = atoi(v19); /*0x40bf25*/
    v21 = atoi((const char *)*(Str2 + 9 * v4 + 63)); /*0x40bf30*/
    v45 = atoi(*((const char **)v18 + 64)); /*0x40bf41*/
    v22 = sub_4200D6(); /*0x40bf45*/
    if ( !v22 ) /*0x40bf53*/
      sub_4010C0(-2147467259); /*0x40bf5a*/
    lpText = (LPCSTR)((*(int (__thiscall **)(int))(*(_DWORD *)v22 + 12))(v22) + 16); /*0x40bf6b*/
    LOBYTE(v47) = 9; /*0x40bf6f*/
    if ( v21 != -1 && v20 < v21 ) /*0x40bf7f*/
    {
      v23 = (char *)*(Str2 + 3020); /*0x40bf85*/
      v35 = sub_402000(&v42); /*0x40bf95*/
      sub_403480((int *)&lpText, v23, v35, v21); /*0x40bf9c*/
LABEL_33:
      if ( *(Str2 + 55) ) /*0x40bfa4*/
        CWnd::MessageBoxA((CWnd *)Str2, lpText, byte_45478C, 0x10u); /*0x40bfbb*/
      else
        CWnd::MessageBoxA((CWnd *)Str2, lpText, "Parameter error", 0x10u); /*0x40bfc7*/
      sub_402020(&lpText); /*0x40bfd0*/
      sub_402020(&v38); /*0x40bfd9*/
      sub_402020(&String); /*0x40bfe2*/
      sub_402020(&v42); /*0x40bfeb*/
      sub_402020(&Str1); /*0x40bff4*/
      sub_402020(&v41); /*0x40bffd*/
      return; /*0x40c015*/
    }
    if ( v45 != -1 && v20 > v45 ) /*0x40c021*/
    {
      v24 = (char *)*(Str2 + 3019); /*0x40c023*/
      v37 = v45; /*0x40c029*/
      v36 = sub_402000(&v42); /*0x40c033*/
      sub_403480((int *)&lpText, v24, v36, v37); /*0x40c035*/
      goto LABEL_33; /*0x40c035*/
    }
    if ( *(Str2 + 2986) == (const unsigned __int8 *)2 ) /*0x40c041*/
    {
      if ( sub_4021A0((const unsigned __int8 **)&v38, "EPROM") ) /*0x40c051*/
      {
        v25 = sub_409000((int)Str2, v43, v20); /*0x40c065*/
      }
      else if ( sub_4021A0((const unsigned __int8 **)&v38, "SRAM") ) /*0x40c076*/
      {
        v25 = sub_4091F0((int)Str2, v43, v20); /*0x40c08a*/
      }
      else
      {
        if ( !sub_4021A0((const unsigned __int8 **)&v38, "DEFAULT") /*0x40c0c3*/
          && !sub_4021A0((const unsigned __int8 **)&v38, "INFO") )
        {
          goto LABEL_49; /*0x40c0c3*/
        }
        v25 = sub_409140((int)Str2, v43, v20); /*0x40c0cd*/
      }
    }
    else
    {
      if ( v20 < 0 ) /*0x40c152*/
      {
        sub_402E10(&v45, (_DWORD *)v18 + 60); /*0x40c15f*/
        LOBYTE(v47) = 10; /*0x40c16e*/
        if ( sub_4021D0((const unsigned __int8 **)&v45, (unsigned __int8 *)&byte_4546A0) /*0x40c189*/
          && sub_4021D0((const unsigned __int8 **)&v45, (unsigned __int8 *)&byte_4546A4) )
        {
          v26 = (const char *)sub_402000(&v45); /*0x40c199*/
          v27 = atoi(v26); /*0x40c19f*/
          v20 = sub_411DA0(v20, v27); /*0x40c1b4*/
        }
        LOBYTE(v47) = 9; /*0x40c1ba*/
        sub_402020(&v45); /*0x40c1bf*/
      }
      v28 = sub_4021A0((const unsigned __int8 **)&v38, "EPROM") /*0x40c220*/
         || sub_4021A0((const unsigned __int8 **)&v38, "EPROM1")
         || sub_4021A0((const unsigned __int8 **)&v38, "DEFAULT")
         || sub_4021A0((const unsigned __int8 **)&v38, "INFO");
      v25 = sub_40A0D0((unsigned __int8 *)Str2, v43, v46, v20, v28); /*0x40c233*/
    }
    if ( v25 != -2 ) /*0x40c0d5*/
    {
      if ( v25 == -1 ) /*0x40c107*/
      {
        if ( *(Str2 + 55) ) /*0x40c109*/
          CWnd::MessageBoxA((CWnd *)Str2, byte_45471C, byte_454770, 0x10u); /*0x40c11e*/
        else
          CWnd::MessageBoxA((CWnd *)Str2, "The current ID servo already exists in the bus", "Parameter save", 0x10u); /*0x40c12d*/
      }
      else if ( *(Str2 + 55) ) /*0x40c132*/
      {
        CWnd::MessageBoxA((CWnd *)Str2, byte_4546CC, byte_454770, 0x30u); /*0x40c14b*/
      }
      else
      {
        CWnd::MessageBoxA((CWnd *)Str2, "Parameters saved successfully", "Parameter saving", 0x30u); /*0x40c247*/
      }
LABEL_71:
      v29 = lpText - 16; /*0x40c24c*/
      LOBYTE(v47) = 4; /*0x40c253*/
      if ( _InterlockedDecrement((volatile signed __int32 *)lpText - 1) <= 0 ) /*0x40c265*/
        (*(void (__stdcall **)(LPCSTR))(**(_DWORD **)v29 + 4))(v29); /*0x40c26f*/
      goto LABEL_73; /*0x40c26f*/
    }
LABEL_49:
    if ( *(Str2 + 55) ) /*0x40c0d7*/
      CWnd::MessageBoxA((CWnd *)Str2, byte_454760, byte_454770, 0x10u); /*0x40c0ee*/
    else
      CWnd::MessageBoxA((CWnd *)Str2, "Parameter save failed", "Parameter saving", 0x10u); /*0x40c0fd*/
    goto LABEL_71; /*0x40c0ee*/
  }
LABEL_73:
  v30 = v38 - 16; /*0x40c271*/
  LOBYTE(v47) = 3; /*0x40c278*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v38 - 16 + 12)) <= 0 ) /*0x40c28a*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v30 + 4))(v30); /*0x40c294*/
  v31 = String - 16; /*0x40c29a*/
  LOBYTE(v47) = 2; /*0x40c29d*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x40c2af*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v31 + 4))(v31); /*0x40c2b9*/
  v32 = v42 - 4; /*0x40c2bf*/
  LOBYTE(v47) = 1; /*0x40c2c2*/
  if ( _InterlockedDecrement(v42 - 1) <= 0 ) /*0x40c2d4*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v32 + 4))(v32); /*0x40c2de*/
  v33 = Str1 - 16; /*0x40c2e4*/
  LOBYTE(v47) = 0; /*0x40c2e7*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40c2f9*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v33 + 4))(v33); /*0x40c303*/
LABEL_81:
  v34 = v41 - 16; /*0x40c305*/
  v47 = -1; /*0x40c30c*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v41 - 1) <= 0 ) /*0x40c321*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v34 + 4))(v34); /*0x40c32b*/
}