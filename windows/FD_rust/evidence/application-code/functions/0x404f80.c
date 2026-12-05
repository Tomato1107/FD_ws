// rea decompile_all
// name: sub_404F80
// address: 0x404f80
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_404F80(DWORD_PTR dwUser)
{
  HWND *DlgItem; // edi
  struct CWnd *v3; // eax
  CWnd *v4; // eax
  HWND *v5; // ebx
  HWND *v6; // ebp
  HWND *v7; // ebp
  HWND *v8; // ebx
  int v9; // eax
  struct CWnd *v10; // eax
  struct CWnd *v11; // eax
  struct CWnd *v12; // eax
  struct CWnd *v13; // eax
  struct CWnd *v14; // eax
  struct CWnd *v15; // ebp
  HWND *v16; // ebx
  CWnd *v17; // eax
  HWND v18; // edx
  HWND *v19; // ebx
  HWND *v20; // ebp
  HWND *v21; // ebx
  CWnd *v22; // ebp
  CWnd *v23; // eax
  int v24; // eax
  int v25; // ecx
  int v26; // eax
  CWnd *v27; // edi
  volatile signed __int32 *v29; // [esp-8h] [ebp-38h] BYREF
  int v30[6]; // [esp-4h] [ebp-34h] BYREF
  CWnd *v31; // [esp+14h] [ebp-1Ch] BYREF
  CWnd *v32; // [esp+18h] [ebp-18h]
  CWnd *v33; // [esp+1Ch] [ebp-14h]
  CWnd *v34; // [esp+20h] [ebp-10h]
  int v35; // [esp+2Ch] [ebp-4h]

  CDialog::OnInitDialog((CDialog *)dwUser); /*0x404fa9*/
  DlgItem = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1105); /*0x404fbc*/
  CSliderCtrl::SetRange((CSliderCtrl *)DlgItem, 0, 4095, 0); /*0x404fc7*/
  SendMessageA(DlgItem[8], 0x405u, 1u, 2047); /*0x404fe2*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 536), "0"); /*0x404fef*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 452), "0"); /*0x404fff*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 368), "0"); /*0x40500f*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 284), "0.0 V"); /*0x40501f*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 200), "0"); /*0x40502f*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 116), "0"); /*0x40503c*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 620), "0"); /*0x40504c*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 704), "0"); /*0x40505c*/
  CWnd::SetWindowTextA((CWnd *)(dwUser + 788), *(const char **)(dwUser + 876)); /*0x40506e*/
  v3 = CWnd::GetDlgItem((CWnd *)dwUser, 1224); /*0x40507a*/
  SendMessageA(*((HWND *)v3 + 8), 0xF1u, 1u, 0); /*0x40508c*/
  v4 = CWnd::GetDlgItem((CWnd *)dwUser, 1225); /*0x405095*/
  CWnd::EnableWindow(v4, 0); /*0x40509e*/
  v5 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1261); /*0x4050b6*/
  v6 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1262); /*0x4050c5*/
  CSliderCtrl::SetRange((CSliderCtrl *)v5, 8, 64, 0); /*0x4050c7*/
  SendMessageA(v5[8], 0x405u, 1u, 8); /*0x4050d9*/
  CSliderCtrl::SetRange((CSliderCtrl *)v6, 0, 2000, 0); /*0x4050e6*/
  SendMessageA(v6[8], 0x405u, 1u, 0); /*0x4050f8*/
  v7 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1258); /*0x40510d*/
  v31 = CWnd::GetDlgItem((CWnd *)dwUser, 1263); /*0x40511b*/
  v32 = CWnd::GetDlgItem((CWnd *)dwUser, 1264); /*0x40512b*/
  v8 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1259); /*0x405141*/
  SendMessageA(v7[8], 0xC5u, 5u, 0); /*0x405143*/
  SendMessageA(*((HWND *)v31 + 8), 0xC5u, 5u, 0); /*0x405156*/
  SendMessageA(*((HWND *)v32 + 8), 0xC5u, 5u, 0); /*0x405169*/
  CWnd::SetWindowTextA((CWnd *)v7, "0"); /*0x405172*/
  CWnd::SetWindowTextA(v31, "0"); /*0x405180*/
  CWnd::SetWindowTextA(v32, "0"); /*0x40518e*/
  SendMessageA(v8[8], 0xC5u, 6u, 0); /*0x4051a0*/
  v9 = sub_4200D6(); /*0x4051a2*/
  if ( !v9 ) /*0x4051b0*/
    sub_4010C0(-2147467259); /*0x4051b7*/
  v31 = (CWnd *)((*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16); /*0x4051c8*/
  v35 = 0; /*0x4051db*/
  sub_403480((int *)&v31, "%d", 2047); /*0x4051e3*/
  CWnd::SetWindowTextA((CWnd *)v8, (const char *)v31); /*0x4051f2*/
  v10 = CWnd::GetDlgItem((CWnd *)dwUser, 1239); /*0x4051fe*/
  SendMessageA(*((HWND *)v10 + 8), 0xF1u, 1u, 0); /*0x405210*/
  v11 = CWnd::GetDlgItem((CWnd *)dwUser, 1240); /*0x405219*/
  SendMessageA(*((HWND *)v11 + 8), 0xF1u, 1u, 0); /*0x40522b*/
  v12 = CWnd::GetDlgItem((CWnd *)dwUser, 1241); /*0x405234*/
  SendMessageA(*((HWND *)v12 + 8), 0xF1u, 1u, 0); /*0x405246*/
  v13 = CWnd::GetDlgItem((CWnd *)dwUser, 1257); /*0x40524f*/
  SendMessageA(*((HWND *)v13 + 8), 0xF1u, 0, 0); /*0x405261*/
  v14 = CWnd::GetDlgItem((CWnd *)dwUser, 1267); /*0x40526a*/
  SendMessageA(*((HWND *)v14 + 8), 0xF1u, 0, 0); /*0x40527c*/
  v15 = CWnd::GetDlgItem((CWnd *)dwUser, 1282); /*0x405291*/
  v16 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1283); /*0x40529f*/
  v32 = CWnd::GetDlgItem((CWnd *)dwUser, 1284); /*0x4052ad*/
  v33 = CWnd::GetDlgItem((CWnd *)dwUser, 1286); /*0x4052b6*/
  v17 = CWnd::GetDlgItem((CWnd *)dwUser, 1294); /*0x4052c1*/
  v18 = (HWND)*((_DWORD *)v15 + 8); /*0x4052c6*/
  v34 = v17; /*0x4052d3*/
  SendMessageA(v18, 0xC5u, 5u, 0); /*0x4052d7*/
  SendMessageA(v16[8], 0xC5u, 5u, 0); /*0x4052e6*/
  SendMessageA(*((HWND *)v32 + 8), 0xC5u, 5u, 0); /*0x4052f9*/
  SendMessageA(*((HWND *)v34 + 8), 0xC5u, 4u, 0); /*0x40530c*/
  SendMessageA(*((HWND *)v33 + 8), 0xC5u, 4u, 0); /*0x40531f*/
  CWnd::SetWindowTextA(v15, "0"); /*0x405328*/
  CWnd::SetWindowTextA((CWnd *)v16, "1023"); /*0x405334*/
  CWnd::SetWindowTextA(v32, "2500"); /*0x405342*/
  CWnd::SetWindowTextA(v33, "4"); /*0x405350*/
  CWnd::SetWindowTextA(v34, "20"); /*0x40535e*/
  v30[0] = 1288; /*0x405363*/
  *(_DWORD *)(dwUser + 1624) = 0; /*0x40536a*/
  v19 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, v30[0]); /*0x405380*/
  v20 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1289); /*0x405394*/
  SendMessageA(v19[8], 0xC5u, 5u, 0); /*0x405396*/
  SendMessageA(v20[8], 0xC5u, 5u, 0); /*0x4053a5*/
  CWnd::SetWindowTextA((CWnd *)v19, "0"); /*0x4053ae*/
  CWnd::SetWindowTextA((CWnd *)v20, "0"); /*0x4053ba*/
  v21 = (HWND *)CWnd::GetDlgItem((CWnd *)dwUser, 1290); /*0x4053cb*/
  v22 = CWnd::GetDlgItem((CWnd *)dwUser, 1295); /*0x4053dd*/
  SendMessageA(v21[8], 0xC5u, 5u, 0); /*0x4053e8*/
  CWnd::SetWindowTextA((CWnd *)v21, "0"); /*0x4053f1*/
  v23 = CWnd::GetDlgItem((CWnd *)dwUser, 1292); /*0x4053fd*/
  CWnd::SetWindowTextA(v23, "record.txt"); /*0x405409*/
  v24 = *(_DWORD *)(dwUser + 920); /*0x40540e*/
  v30[0] = v25; /*0x405414*/
  v34 = (CWnd *)v30; /*0x405418*/
  v30[0] = (int)(sub_4020F0((volatile signed __int32 *)(v24 - 16)) + 4); /*0x405427*/
  v33 = (CWnd *)&v29; /*0x40542b*/
  LOBYTE(v35) = 1; /*0x405434*/
  sub_404510(&v29, "record.txt"); /*0x405439*/
  LOBYTE(v35) = 0; /*0x40543e*/
  v26 = sub_4148C0(v29, v30[0]); /*0x405449*/
  sub_403480((int *)&v31, "%d", v26); /*0x405459*/
  v27 = v31; /*0x40545e*/
  CWnd::SetWindowTextA(v22, (const char *)v31); /*0x405468*/
  sub_4132A0(v30[1], v30[2]); /*0x405473*/
  sub_404F50((_DWORD *)dwUser); /*0x40547a*/
  v35 = -1; /*0x405482*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v27 - 1) <= 0 ) /*0x405497*/
    (*(void (__thiscall **)(_DWORD, int))(**((_DWORD **)v27 - 4) + 4))(*((_DWORD *)v27 - 4), (int)v27 - 16); /*0x4054a1*/
  return 1; /*0x4054a8*/
}