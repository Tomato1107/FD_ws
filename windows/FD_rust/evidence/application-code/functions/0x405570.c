// rea decompile_all
// name: sub_405570
// address: 0x405570
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_405570(CWnd *this)
{
  int v2; // ecx
  int v3; // edx
  struct CWnd *DlgItem; // ebx
  struct CWnd *v5; // ebx
  HWND *v6; // ebx
  HWND *v7; // ebx
  LONG WindowLongA; // eax
  LRESULT v9; // eax
  struct CWnd *v10; // ebp
  int i; // ebx
  struct CWnd *v12; // ebx
  HWND v14; // [esp-8h] [ebp-30h]
  int v15; // [esp+0h] [ebp-28h]
  int v16; // [esp+0h] [ebp-28h]
  int v17; // [esp+0h] [ebp-28h]
  struct tagRECT Rect; // [esp+18h] [ebp-10h] BYREF

  CDialog::OnInitDialog(this); /*0x405579*/
  SendMessageA(*((HWND *)this + 8), 0x80u, 0, *((_DWORD *)this + 29)); /*0x405593*/
  CWnd::SetWindowTextA(this, *((const char **)this + 906)); /*0x40559e*/
  CTabCtrl::InsertItem((CWnd *)((char *)this + 136), 1u, 0, *((const char **)this + 901), 0, 0); /*0x4055ba*/
  CTabCtrl::InsertItem((CWnd *)((char *)this + 136), 1u, 1u, *((const char **)this + 902), 0, 0); /*0x4055d0*/
  CTabCtrl::InsertItem((CWnd *)((char *)this + 136), 1u, 2u, *((const char **)this + 903), 0, 0); /*0x4055e6*/
  (*(void (__thiscall **)(_DWORD, int, char *))(**((_DWORD **)this + 55) + 316))( /*0x4055fc*/
    *((_DWORD *)this + 55),
    103,
    (char *)this + 136);
  (*(void (__thiscall **)(_DWORD, int, char *))(**((_DWORD **)this + 56) + 316))( /*0x405612*/
    *((_DWORD *)this + 56),
    129,
    (char *)this + 136);
  (*(void (__thiscall **)(_DWORD, int, char *))(**((_DWORD **)this + 57) + 316))( /*0x405628*/
    *((_DWORD *)this + 57),
    131,
    (char *)this + 136);
  GetClientRect(*(HWND *)(*((_DWORD *)this + 56) + 32), &Rect); /*0x40563f*/
  Rect.bottom += 30; /*0x405653*/
  v15 = Rect.bottom - (Rect.top + 30); /*0x40565b*/
  Rect.top += 30; /*0x405662*/
  CWnd::MoveWindow(*((CWnd **)this + 56), Rect.left, Rect.top, Rect.right - Rect.left, v15, 1); /*0x40566f*/
  GetClientRect(*(HWND *)(*((_DWORD *)this + 55) + 32), &Rect); /*0x405683*/
  Rect.bottom += 30; /*0x405699*/
  v16 = Rect.bottom - (Rect.top + 30); /*0x40569f*/
  Rect.top += 30; /*0x4056a8*/
  CWnd::MoveWindow(*((CWnd **)this + 55), Rect.left, Rect.top, Rect.right - Rect.left, v16, 1); /*0x4056b3*/
  GetClientRect(*(HWND *)(*((_DWORD *)this + 57) + 32), &Rect); /*0x4056c7*/
  Rect.bottom += 30; /*0x4056dd*/
  v17 = Rect.bottom - (Rect.top + 30); /*0x4056e3*/
  Rect.top += 30; /*0x4056ec*/
  CWnd::MoveWindow(*((CWnd **)this + 57), Rect.left, Rect.top, Rect.right - Rect.left, v17, 1); /*0x4056f7*/
  v2 = *((_DWORD *)this + 55); /*0x405702*/
  v3 = *((_DWORD *)this + 56); /*0x405708*/
  *((_DWORD *)this + 30) = *((_DWORD *)this + 57); /*0x405712*/
  v14 = (HWND)*((_DWORD *)this + 42); /*0x405720*/
  *((_DWORD *)this + 31) = v2; /*0x405721*/
  *((_DWORD *)this + 32) = v3; /*0x405724*/
  *((_DWORD *)this + 892) = 0; /*0x40572a*/
  SendMessageA(v14, 0x130Cu, 0, 0); /*0x405734*/
  CWnd::ShowWindow(*((CWnd **)this + *((_DWORD *)this + 892) + 30), 5); /*0x405742*/
  DlgItem = CWnd::GetDlgItem(this, 1173); /*0x40575a*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 0, (LPARAM)"1000000"); /*0x405765*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 1u, (LPARAM)"500000"); /*0x405777*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 2u, (LPARAM)"250000"); /*0x405789*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 3u, (LPARAM)"256000"); /*0x40579b*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 4u, (LPARAM)"128000"); /*0x4057ad*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 5u, (LPARAM)"115200"); /*0x4057bf*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 6u, (LPARAM)"76800"); /*0x4057d1*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 7u, (LPARAM)"57600"); /*0x4057e3*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 8u, (LPARAM)"56000"); /*0x4057f5*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 9u, (LPARAM)"38400"); /*0x405807*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 0xAu, (LPARAM)"19200"); /*0x405819*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 0xBu, (LPARAM)"14400"); /*0x40582b*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 0xCu, (LPARAM)"9600"); /*0x40583d*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Au, 0xDu, (LPARAM)"4800"); /*0x40584f*/
  SendMessageA(*((HWND *)DlgItem + 8), 0x14Eu, 5u, 0); /*0x40585e*/
  v5 = CWnd::GetDlgItem(this, 1177); /*0x405873*/
  SendMessageA(*((HWND *)v5 + 8), 0x14Au, 0, (LPARAM)"NONE"); /*0x40587e*/
  SendMessageA(*((HWND *)v5 + 8), 0x14Au, 1u, (LPARAM)"ODD"); /*0x405890*/
  SendMessageA(*((HWND *)v5 + 8), 0x14Au, 2u, (LPARAM)"EVEN"); /*0x4058a2*/
  SendMessageA(*((HWND *)v5 + 8), 0x14Eu, 0, 0); /*0x4058b1*/
  v6 = (HWND *)CWnd::GetDlgItem(this, 1298); /*0x4058c3*/
  SendMessageA(v6[8], 0xC5u, 3u, 0); /*0x4058ce*/
  CWnd::SetWindowTextA((CWnd *)v6, "25"); /*0x4058d7*/
  v7 = (HWND *)CWnd::GetDlgItem(this, 1172); /*0x4058e8*/
  WindowLongA = GetWindowLongA(v7[8], -16); /*0x4058f0*/
  SetWindowLongA(v7[8], -16, WindowLongA & 0xFFFFFFFC | 1); /*0x405903*/
  v9 = SendMessageA(v7[8], 0x1037u, 0, 0); /*0x405916*/
  SendMessageA(v7[8], 0x1036u, 0, v9 | 0x21); /*0x405927*/
  CListCtrl::InsertColumn((CListCtrl *)v7, 0, *((const char **)this + 900), 0, 40, -1); /*0x40593a*/
  CListCtrl::InsertColumn((CListCtrl *)v7, 1u, *((const char **)this + 899), 0, 110, -1); /*0x405950*/
  sub_415950(); /*0x40595e*/
  v10 = CWnd::GetDlgItem(this, 1174); /*0x405975*/
  for ( i = 0; i < *(_DWORD *)(*(_DWORD *)(*((_DWORD *)this + 59) + 8) + 1028); ++i ) /*0x405982*/
    SendMessageA(*((HWND *)v10 + 8), 0x14Au, 0, *(_DWORD *)(*(_DWORD *)(*((_DWORD *)this + 59) + 8) + 4 * i + 4)); /*0x4059a9*/
  SendMessageA(*((HWND *)v10 + 8), 0x14Eu, 0, 0); /*0x4059ca*/
  v12 = CWnd::GetDlgItem(this, 1180); /*0x4059df*/
  SendMessageA(*((HWND *)v12 + 8), 0x14Au, 0, (LPARAM)&unk_453D6C); /*0x4059ea*/
  SendMessageA(*((HWND *)v12 + 8), 0x14Au, 1u, (LPARAM)"English"); /*0x4059fc*/
  if ( *((_DWORD *)this + 893) ) /*0x4059fe*/
    SendMessageA(*((HWND *)v12 + 8), 0x14Eu, 0, 0); /*0x405a14*/
  else
    SendMessageA(*((HWND *)v12 + 8), 0x14Eu, 1u, 0); /*0x405a2e*/
  return 1; /*0x405a16*/
}