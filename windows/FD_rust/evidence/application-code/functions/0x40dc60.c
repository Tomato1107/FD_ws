// rea decompile_all
// name: sub_40DC60
// address: 0x40dc60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40DC60(CWnd *Str2, struct tagMSG *a2)
{
  CWnd *v2; // esi
  struct tagMSG *v3; // edi
  WPARAM wParam; // eax
  struct CWnd *DlgItem; // edi
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  LRESULT v10; // eax
  WPARAM v11; // esi
  char **ItemText; // eax
  int v13; // eax
  char **v14; // eax
  int v15; // eax
  char **v16; // eax
  int v17; // eax
  char **v18; // eax
  int v19; // eax
  CWnd *v20; // esi
  const char *v21; // esi
  unsigned __int8 *v22; // eax
  char *v23; // eax
  const unsigned __int8 *v24; // eax
  char *v25; // eax
  CWnd *v26; // eax
  HWND v28; // [esp-10h] [ebp-54h]
  unsigned __int8 *Str1; // [esp+14h] [ebp-30h] BYREF
  CWnd *v30; // [esp+18h] [ebp-2Ch]
  CWnd *v31; // [esp+1Ch] [ebp-28h]
  const unsigned __int8 *v32; // [esp+20h] [ebp-24h] BYREF
  char *v33; // [esp+24h] [ebp-20h] BYREF
  char *v34; // [esp+28h] [ebp-1Ch] BYREF
  CWnd *v35; // [esp+2Ch] [ebp-18h]
  int v36; // [esp+30h] [ebp-14h] BYREF
  CWnd *v37; // [esp+34h] [ebp-10h]
  int v38; // [esp+40h] [ebp-4h]

  v2 = Str2; /*0x40dc87*/
  v35 = Str2; /*0x40dc89*/
  v3 = a2; /*0x40dc8d*/
  if ( a2->message == 257 ) /*0x40dc98*/
  {
    wParam = a2->wParam; /*0x40dc9e*/
    if ( wParam == 38 || wParam == 40 ) /*0x40dca9*/
    {
      DlgItem = CWnd::GetDlgItem(Str2, 1276); /*0x40dcc0*/
      v31 = CWnd::GetDlgItem(v2, 1277); /*0x40dcce*/
      v37 = CWnd::GetDlgItem(v2, 1280); /*0x40dcde*/
      v30 = CWnd::GetDlgItem(v2, 1278); /*0x40dce7*/
      v6 = sub_4200D6(); /*0x40dceb*/
      if ( !v6 ) /*0x40dcf9*/
        sub_4010C0(-2147467259); /*0x40dd00*/
      v34 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16); /*0x40dd11*/
      v38 = 0; /*0x40dd15*/
      v7 = sub_4200D6(); /*0x40dd1d*/
      if ( !v7 ) /*0x40dd2b*/
        sub_4010C0(-2147467259); /*0x40dd32*/
      v32 = (const unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16); /*0x40dd43*/
      LOBYTE(v38) = 1; /*0x40dd47*/
      v8 = sub_4200D6(); /*0x40dd4c*/
      if ( !v8 ) /*0x40dd5a*/
        sub_4010C0(-2147467259); /*0x40dd61*/
      v33 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16); /*0x40dd72*/
      LOBYTE(v38) = 2; /*0x40dd76*/
      v9 = sub_4200D6(); /*0x40dd7b*/
      if ( !v9 ) /*0x40dd89*/
        sub_4010C0(-2147467259); /*0x40dd90*/
      Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16); /*0x40dda1*/
      v28 = (HWND)*((_DWORD *)DlgItem + 8); /*0x40ddbc*/
      LOBYTE(v38) = 3; /*0x40ddbd*/
      v10 = SendMessageA(v28, 0x1042u, 0, 0); /*0x40ddc1*/
      v11 = v10; /*0x40ddc3*/
      if ( v10 != -1 && SendMessageA(*((HWND *)DlgItem + 8), 0x102Cu, v10, 2) == 2 ) /*0x40dddf*/
      {
        ItemText = (char **)CListCtrl::GetItemText((int)&v36, v11, 1); /*0x40ddef*/
        LOBYTE(v38) = 4; /*0x40ddf9*/
        sub_4033C0((volatile signed __int32 **)&v33, ItemText); /*0x40ddfe*/
        v13 = v36 - 16; /*0x40de07*/
        LOBYTE(v38) = 3; /*0x40de0a*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v36 - 16 + 12)) <= 0 ) /*0x40de1b*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v13 + 4))(v13); /*0x40de25*/
        v14 = (char **)CListCtrl::GetItemText((int)&v36, v11, 2); /*0x40de31*/
        LOBYTE(v38) = 5; /*0x40de3b*/
        sub_4033C0((volatile signed __int32 **)&v34, v14); /*0x40de40*/
        v15 = v36 - 16; /*0x40de49*/
        LOBYTE(v38) = 3; /*0x40de4c*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v36 - 16 + 12)) <= 0 ) /*0x40de5d*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v15 + 4))(v15); /*0x40de67*/
        v16 = (char **)CListCtrl::GetItemText((int)&v36, v11, 3); /*0x40de72*/
        LOBYTE(v38) = 6; /*0x40de7c*/
        sub_4033C0((volatile signed __int32 **)&Str1, v16); /*0x40de81*/
        v17 = v36 - 16; /*0x40de8a*/
        LOBYTE(v38) = 3; /*0x40de8d*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v36 - 16 + 12)) <= 0 ) /*0x40de9e*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v17 + 4))(v17); /*0x40dea8*/
        v18 = (char **)CListCtrl::GetItemText((int)&v36, v11, 4); /*0x40deb4*/
        LOBYTE(v38) = 7; /*0x40debe*/
        sub_4033C0((volatile signed __int32 **)&v32, v18); /*0x40dec3*/
        v19 = v36 - 16; /*0x40decc*/
        LOBYTE(v38) = 3; /*0x40decf*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v36 - 16 + 12)) <= 0 ) /*0x40dee0*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v19 + 4))(v19); /*0x40deea*/
        v20 = v35; /*0x40deec*/
        if ( sub_409260(&v32, (const unsigned __int8 **)v35 + 3022) ) /*0x40defc*/
        {
          CWnd::EnableWindow(v31, 0); /*0x40df0e*/
          CWnd::EnableWindow(v30, 0); /*0x40df15*/
        }
        else if ( sub_409260(&v32, (const unsigned __int8 **)v20 + 3023) ) /*0x40df23*/
        {
          CWnd::EnableWindow(v31, *((_DWORD *)v20 + 2985)); /*0x40df3a*/
          CWnd::EnableWindow(v30, *((_DWORD *)v20 + 2985)); /*0x40df46*/
        }
        else
        {
          CWnd::EnableWindow(v31, 1); /*0x40df4a*/
          CWnd::EnableWindow(v30, 1); /*0x40df55*/
        }
        if ( !_mbscmp(Str1, "EPROM") /*0x40dfab*/
          || sub_4021A0((const unsigned __int8 **)&Str1, "EPROM1")
          || sub_4021A0((const unsigned __int8 **)&Str1, "DEFAULT")
          || sub_4021A0((const unsigned __int8 **)&Str1, "INFO") )
        {
          v21 = (const char *)*((_DWORD *)v20 + 3013); /*0x40dfbf*/
        }
        else
        {
          v21 = (const char *)*((_DWORD *)v20 + 3014); /*0x40dfb7*/
        }
        CWnd::SetWindowTextA(v30, v21); /*0x40dfca*/
        CWnd::SetWindowTextA(v31, v34); /*0x40dfd8*/
        CWnd::SetWindowTextA(v37, v33); /*0x40dfe6*/
      }
      v22 = Str1 - 16; /*0x40dfef*/
      LOBYTE(v38) = 2; /*0x40dff2*/
      if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40e004*/
        (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v22 + 4))(v22); /*0x40e00e*/
      v23 = v33 - 16; /*0x40e014*/
      LOBYTE(v38) = 1; /*0x40e017*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v33 - 1) <= 0 ) /*0x40e029*/
        (*(void (__stdcall **)(char *))(**(_DWORD **)v23 + 4))(v23); /*0x40e033*/
      v24 = v32 - 16; /*0x40e039*/
      LOBYTE(v38) = 0; /*0x40e03c*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v32 - 1) <= 0 ) /*0x40e04e*/
        (*(void (__stdcall **)(const unsigned __int8 *))(**(_DWORD **)v24 + 4))(v24); /*0x40e058*/
      v25 = v34 - 16; /*0x40e05e*/
      v38 = -1; /*0x40e061*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v34 - 1) <= 0 ) /*0x40e076*/
        (*(void (__stdcall **)(char *))(**(_DWORD **)v25 + 4))(v25); /*0x40e080*/
      v3 = a2; /*0x40e082*/
      v2 = v35; /*0x40e086*/
    }
  }
  if ( v3->message == 256 ) /*0x40e091*/
  {
    if ( v3->wParam == 13 ) /*0x40e099*/
    {
      if ( GetKeyState(16) >= 0 ) /*0x40e0e6*/
      {
        v26 = CWnd::GetDlgItem(v2, 1278); /*0x40e0ef*/
        if ( CWnd::IsWindowEnabled(v26) ) /*0x40e0f6*/
          sub_40BC00((const unsigned __int8 **)v2); /*0x40e101*/
      }
    }
    else if ( v3->wParam == 66 ) /*0x40e09e*/
    {
      if ( GetKeyState(17) < 0 ) /*0x40e0d0*/
        sub_40A3B0(v2); /*0x40e0d4*/
    }
    else if ( v3->wParam == 68 && GetKeyState(17) < 0 ) /*0x40e0b0*/
    {
      *((_DWORD *)v2 + 2985) = *((_DWORD *)v2 + 2985) == 0; /*0x40e0bd*/
    }
  }
  return CDialog::PreTranslateMessage(v2, v3); /*0x40e10e*/
}