// rea decompile_all
// name: sub_403A70
// address: 0x403a70
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_403A70(int this, int a2, int a3, CWnd *a4)
{
  struct CWnd *v5; // edi
  struct CWnd *v6; // ebx
  int DlgCtrlID; // eax
  LRESULT v8; // eax
  LRESULT v9; // eax
  LRESULT v10; // ebx
  int v11; // eax
  char *v12; // eax
  __int16 v13; // bp
  char *v14; // eax
  int v15; // edi
  int v16; // eax
  char *v17; // eax
  int v18; // eax
  char *v19; // eax
  char *String; // [esp+14h] [ebp-20h] BYREF
  struct CWnd *v22; // [esp+18h] [ebp-1Ch]
  CWnd *v23; // [esp+1Ch] [ebp-18h]
  struct CWnd *DlgItem; // [esp+20h] [ebp-14h]
  struct CWnd *v25; // [esp+24h] [ebp-10h]
  int v26; // [esp+30h] [ebp-4h]

  CWnd::GetDlgItem((CWnd *)this, 1258); /*0x403a9e*/
  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1263); /*0x403ab8*/
  v25 = CWnd::GetDlgItem((CWnd *)this, 1264); /*0x403ac8*/
  v23 = CWnd::GetDlgItem((CWnd *)this, 1259); /*0x403ad8*/
  v22 = CWnd::GetDlgItem((CWnd *)this, 1261); /*0x403ae8*/
  v5 = CWnd::GetDlgItem((CWnd *)this, 1262); /*0x403af8*/
  v6 = CWnd::GetDlgItem((CWnd *)this, 1105); /*0x403b03*/
  DlgCtrlID = CWnd::GetDlgCtrlID(a4); /*0x403b05*/
  switch ( DlgCtrlID ) /*0x403b0f*/
  {
    case 1262: /*0x403b0f*/
      v8 = SendMessageA(*((HWND *)v5 + 8), 0x400u, 0, 0); /*0x403b1e*/
      sub_413230(v8); /*0x403b2b*/
LABEL_3:
      InvalidateRect(*(HWND *)(this + 956), 0, 0); /*0x403b30*/
      return unknown_libname_48((CWnd *)this, a2, a3, a4); /*0x403b41*/
    case 1261: /*0x403b0f*/
      v9 = SendMessageA(*((HWND *)v22 + 8), 0x400u, 0, 0); /*0x403b5e*/
      sub_413220(v9); /*0x403b6b*/
      goto LABEL_3; /*0x403b70*/
    case 1105: /*0x403b0f*/
      v10 = SendMessageA(*((HWND *)v6 + 8), 0x400u, 0, 0); /*0x403b90*/
      v11 = sub_4200D6(); /*0x403b92*/
      if ( !v11 ) /*0x403ba0*/
        sub_4010C0(-2147467259); /*0x403ba7*/
      String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16); /*0x403bb8*/
      v26 = 0; /*0x403bc7*/
      sub_403480((int *)&String, "%d", v10); /*0x403bcf*/
      CWnd::SetWindowTextA(v23, String); /*0x403be0*/
      CWnd::GetWindowTextA(&String); /*0x403bec*/
      v12 = String; /*0x403bf1*/
      if ( *((int *)String - 1) > 1 ) /*0x403bfd*/
      {
        sub_401350(&String, *((_DWORD *)String - 3)); /*0x403c07*/
        v12 = String; /*0x403c0c*/
      }
      v13 = atoi(v12); /*0x403c22*/
      CWnd::GetWindowTextA(&String); /*0x403c24*/
      v14 = String; /*0x403c29*/
      if ( *((int *)String - 1) > 1 ) /*0x403c30*/
      {
        sub_401350(&String, *((_DWORD *)String - 3)); /*0x403c3a*/
        v14 = String; /*0x403c3f*/
      }
      v15 = atoi(v14); /*0x403c49*/
      v16 = *(_DWORD *)(this + 1656); /*0x403c4b*/
      if ( v16 != 2 && v16 != 1 && v15 < 0 ) /*0x403c60*/
        v15 = -v15 | 0x8000; /*0x403c64*/
      CWnd::GetWindowTextA(&String); /*0x403c73*/
      v17 = String; /*0x403c78*/
      if ( *((int *)String - 1) > 1 ) /*0x403c80*/
      {
        sub_401350(&String, *((_DWORD *)String - 3)); /*0x403c8a*/
        v17 = String; /*0x403c8f*/
      }
      v18 = atoi(v17); /*0x403c94*/
      if ( v18 < 0 ) /*0x403c9e*/
        v18 = -v18 | 0x400; /*0x403ca2*/
      sub_401BA0((CWnd *)this, v10, v15, v18, v13, *(_DWORD *)(this + 1604)); /*0x403cb4*/
      v19 = String - 16; /*0x403cbd*/
      v26 = -1; /*0x403cc0*/
      if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x403cd5*/
        (*(void (__stdcall **)(char *))(**(_DWORD **)v19 + 4))(v19); /*0x403cdf*/
      break;
  }
  return unknown_libname_48((CWnd *)this, a2, a3, a4); /*0x403cf7*/
}