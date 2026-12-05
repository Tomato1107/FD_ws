// rea decompile_all
// name: sub_4079B0
// address: 0x4079b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4079B0(CDialog *this, struct tagMSG *a2)
{
  WPARAM wParam; // eax
  struct CWnd *DlgItem; // ebx
  LRESULT v5; // eax
  WPARAM v6; // ebp
  char *v7; // eax
  char v8; // dl
  int v9; // ecx
  char **ItemText; // eax
  int v11; // eax
  char *v12; // eax
  HWND v13; // edi
  char *v14; // eax
  volatile signed __int32 *v15; // eax
  WPARAM v16; // edx
  char *v17; // ecx
  char *v18; // eax
  bool v19; // zf
  int v20; // eax
  volatile signed __int32 *v21; // eax
  volatile signed __int32 *v22; // eax
  int v23; // eax
  volatile signed __int32 *v24; // eax
  volatile signed __int32 *v25; // eax
  int v26; // eax
  volatile signed __int32 *v27; // eax
  volatile signed __int32 *v28; // eax
  WPARAM v30; // [esp-8h] [ebp-38h] BYREF
  char *v31[6]; // [esp-4h] [ebp-34h] BYREF
  char *String; // [esp+14h] [ebp-1Ch] BYREF
  int v33; // [esp+18h] [ebp-18h] BYREF
  char *v34; // [esp+1Ch] [ebp-14h]
  char **v35; // [esp+20h] [ebp-10h]
  int v36; // [esp+2Ch] [ebp-4h]

  if ( a2->message == 257 ) /*0x4079e4*/
  {
    wParam = a2->wParam; /*0x4079ea*/
    if ( wParam == 38 || wParam == 40 ) /*0x4079f5*/
    {
      DlgItem = CWnd::GetDlgItem(this, 1172); /*0x407a0f*/
      v5 = SendMessageA(*((HWND *)DlgItem + 8), 0x1042u, 0, 0); /*0x407a1a*/
      v6 = v5; /*0x407a1c*/
      if ( v5 != -1 && SendMessageA(*((HWND *)DlgItem + 8), 0x102Cu, v5, 2) == 2 ) /*0x407a38*/
      {
        sub_402200(&String); /*0x407a42*/
        v7 = (char *)this + 8 * v6 + v6; /*0x407a50*/
        *(_BYTE *)(*((_DWORD *)this + 59) + 5) = v7[250]; /*0x407a5a*/
        v8 = v7[256]; /*0x407a5d*/
        v9 = *((_DWORD *)this + 59); /*0x407a64*/
        v31[0] = 0; /*0x407a6a*/
        v30 = v6; /*0x407a6c*/
        *(_BYTE *)(v9 + 4) = v8; /*0x407a71*/
        v36 = 0; /*0x407a77*/
        ItemText = (char **)CListCtrl::GetItemText((int)&v33, v30, (int)v31[0]); /*0x407a7f*/
        LOBYTE(v36) = 1; /*0x407a89*/
        sub_4033C0((volatile signed __int32 **)&String, ItemText); /*0x407a8e*/
        v11 = v33 - 16; /*0x407a97*/
        LOBYTE(v36) = 0; /*0x407a9a*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v33 - 16 + 12)) <= 0 ) /*0x407aac*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v11 + 4))(v11); /*0x407ab6*/
        v12 = String; /*0x407ab8*/
        if ( *((int *)String - 1) > 1 ) /*0x407ac0*/
        {
          sub_401350(&String, *((_DWORD *)String - 3)); /*0x407aca*/
          v12 = String; /*0x407acf*/
        }
        v13 = (HWND)atoi(v12); /*0x407ad9*/
        v14 = (char *)*((_DWORD *)this + 904); /*0x407adb*/
        v30 = (WPARAM)v13; /*0x407ae1*/
        *((_DWORD *)this + 889) = v6; /*0x407ae8*/
        sub_403480((int *)&String, v14, v30); /*0x407aee*/
        v34 = String - 16; /*0x407b04*/
        v15 = sub_4020F0((volatile signed __int32 *)String - 4); /*0x407b08*/
        sub_406200(this, (char *)v15 + 16); /*0x407b18*/
        sub_403D10( /*0x407b41*/
          *((HWND **)this + 57),
          v13,
          (HWND)this + 62,
          *((HWND *)this + 889),
          *((HWND *)this + 888),
          *((HWND *)this + *((_DWORD *)this + 889) + 634));
        sub_408F00( /*0x407b66*/
          v13,
          (char *)this + 8 * *((_DWORD *)this + 889) + *((_DWORD *)this + 889) + 248,
          *((_DWORD *)this + *((_DWORD *)this + 889) + 634));
        v16 = *((_DWORD *)this + 889); /*0x407b6b*/
        v31[0] = v17; /*0x407b71*/
        v35 = v31; /*0x407b74*/
        CListCtrl::GetItemText((int)v31, v16, 1); /*0x407b7e*/
        sub_40F4D0( /*0x407ba1*/
          v13,
          (char *)this + 248,
          *((_DWORD *)this + 889),
          *((_DWORD *)this + 888),
          *((_DWORD *)this + *((_DWORD *)this + 889) + 634),
          v31[0]);
        if ( *((_DWORD *)this + 892) == 1 ) /*0x407bad*/
          sub_408F60(0); /*0x407bb7*/
        v18 = v34; /*0x407bbc*/
        v36 = -1; /*0x407bc0*/
        if ( _InterlockedDecrement((volatile signed __int32 *)v34 + 3) <= 0 ) /*0x407bd5*/
          (*(void (__stdcall **)(char *))(**(_DWORD **)v18 + 4))(v18); /*0x407bdf*/
      }
    }
  }
  if ( a2->message == 256 ) /*0x407bec*/
  {
    if ( a2->wParam == 77 ) /*0x407bf8*/
    {
      if ( GetKeyState(17) < 0 ) /*0x407c83*/
      {
        sub_4033C0((volatile signed __int32 **)(*((_DWORD *)this + 58) + 76), (char **)(*((_DWORD *)this + 58) + 100)); /*0x407c96*/
        sub_4033C0((volatile signed __int32 **)(*((_DWORD *)this + 58) + 84), (char **)(*((_DWORD *)this + 58) + 100)); /*0x407ca8*/
        sub_4033C0((volatile signed __int32 **)(*((_DWORD *)this + 58) + 80), (char **)(*((_DWORD *)this + 58) + 100)); /*0x407cba*/
        v20 = *((_DWORD *)this + 58); /*0x407cbf*/
        v31[0] = (char *)(v20 + 88); /*0x407cc8*/
        v35 = v31; /*0x407ccb*/
        sub_406B30((int *)v31, (void **)(v20 + 76), (void **)(v20 + 88)); /*0x407cd5*/
        v21 = (volatile signed __int32 *)(*(_DWORD *)(*((_DWORD *)this + 58) + 88) - 16); /*0x407ce8*/
        v34 = (char *)&v30; /*0x407ceb*/
        v36 = 2; /*0x407cf2*/
        v22 = sub_4020F0(v21); /*0x407cfa*/
        v36 = -1; /*0x407d0c*/
        sub_406280((char *)v22 + 16, v31[0]); /*0x407d10*/
        v23 = *((_DWORD *)this + 58); /*0x407d15*/
        v31[0] = (char *)(v23 + 96); /*0x407d1e*/
        v35 = v31; /*0x407d21*/
        sub_406B30((int *)v31, (void **)(v23 + 84), (void **)(v23 + 96)); /*0x407d2b*/
        v24 = (volatile signed __int32 *)(*(_DWORD *)(*((_DWORD *)this + 58) + 96) - 16); /*0x407d3e*/
        v34 = (char *)&v30; /*0x407d41*/
        v36 = 3; /*0x407d48*/
        v25 = sub_4020F0(v24); /*0x407d50*/
        v36 = -1; /*0x407d5f*/
        sub_406280((char *)v25 + 16, v31[0]); /*0x407d63*/
        v26 = *((_DWORD *)this + 58); /*0x407d68*/
        v31[0] = (char *)(v26 + 92); /*0x407d71*/
        v35 = v31; /*0x407d74*/
        sub_406B30((int *)v31, (void **)(v26 + 80), (void **)(v26 + 92)); /*0x407d7e*/
        v27 = (volatile signed __int32 *)(*(_DWORD *)(*((_DWORD *)this + 58) + 92) - 16); /*0x407d91*/
        v34 = (char *)&v30; /*0x407d94*/
        v36 = 4; /*0x407d9b*/
        v28 = sub_4020F0(v27); /*0x407da3*/
        v36 = -1; /*0x407db2*/
        sub_406280((char *)v28 + 16, v31[0]); /*0x407db6*/
        v19 = *((_DWORD *)this + 893) == 0; /*0x407dbb*/
        v31[0] = (char *)48; /*0x407dc2*/
        if ( v19 ) /*0x407dc6*/
          CWnd::MessageBoxA(this, "Import offline setup file!", "setup file", (unsigned int)v31[0]); /*0x407dde*/
        else
          CWnd::MessageBoxA(this, byte_453FA8, byte_453FF8, (unsigned int)v31[0]); /*0x407dd2*/
      }
    }
    else if ( a2->wParam == 78 && GetKeyState(17) < 0 ) /*0x407c0e*/
    {
      sub_404460((volatile signed __int32 **)(*((_DWORD *)this + 58) + 76), (char *)&byte_453BDA); /*0x407c22*/
      sub_404460((volatile signed __int32 **)(*((_DWORD *)this + 58) + 84), (char *)&byte_453BDA); /*0x407c35*/
      sub_404460((volatile signed __int32 **)(*((_DWORD *)this + 58) + 80), (char *)&byte_453BDA); /*0x407c48*/
      v19 = *((_DWORD *)this + 893) == 0; /*0x407c4d*/
      v31[0] = (char *)48; /*0x407c54*/
      if ( v19 ) /*0x407c58*/
        CWnd::MessageBoxA(this, "Import local setup file!", "setup file", (unsigned int)v31[0]); /*0x407c73*/
      else
        CWnd::MessageBoxA(this, byte_453FE4, byte_453FF8, (unsigned int)v31[0]); /*0x407c64*/
    }
  }
  return CDialog::PreTranslateMessage(this, a2); /*0x407def*/
}