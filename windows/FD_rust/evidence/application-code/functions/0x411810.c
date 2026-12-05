// rea decompile_all
// name: sub_411810
// address: 0x411810
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_411810(struct CWnd *this)
{
  int v2; // eax
  bool v3; // zf
  HRGN RectRgn; // eax
  int v5; // edi
  HRGN v6; // eax
  unsigned int v7; // [esp+8h] [ebp-F0h]
  unsigned int v8; // [esp+8h] [ebp-F0h]
  int v9; // [esp+1Ch] [ebp-DCh] BYREF
  _DWORD v10[2]; // [esp+20h] [ebp-D8h] BYREF
  RECT x1; // [esp+28h] [ebp-D0h] BYREF
  RECT rect; // [esp+38h] [ebp-C0h] BYREF
  struct tagRECT Rect; // [esp+48h] [ebp-B0h] BYREF
  double v14; // [esp+58h] [ebp-A0h]
  HDC v15[13]; // [esp+60h] [ebp-98h] BYREF
  struct HDC__ v16[21]; // [esp+94h] [ebp-64h] BYREF
  int v17; // [esp+F4h] [ebp-4h]

  if ( *((_DWORD *)this + 24) < *((_DWORD *)this + 23) ) /*0x411852*/
  {
    GetClientRect(*((HWND *)this + 8), &Rect); /*0x411861*/
    v14 = (double)(*((_DWORD *)this + 21) - *((_DWORD *)this + 24)) /*0x41188e*/
        / (double)(*((_DWORD *)this + 23) - *((_DWORD *)this + 24));
    CPaintDC::CPaintDC((CPaintDC *)v16, this); /*0x411892*/
    v17 = 0; /*0x4118a3*/
    sub_411460(v15, v16); /*0x4118ae*/
    rect = Rect; /*0x4118c3*/
    x1 = Rect; /*0x4118c7*/
    v9 = Rect.right - Rect.left; /*0x4118cd*/
    LOBYTE(v17) = 1; /*0x4118d5*/
    v7 = *((_DWORD *)this + 28); /*0x411901*/
    x1.right = Rect.left + (int)((double)(Rect.right - Rect.left) * v14); /*0x41190d*/
    CDC::FillSolidRect((CDC *)v15, &x1, v7); /*0x411911*/
    v8 = *((_DWORD *)this + 29); /*0x41191d*/
    rect.left = x1.right; /*0x411927*/
    CDC::FillSolidRect((CDC *)v15, &rect, v8); /*0x41192b*/
    if ( *((_DWORD *)this + 26) ) /*0x411930*/
    {
      v2 = sub_4200D6(); /*0x41193a*/
      if ( !v2 ) /*0x411948*/
        sub_4010C0(-2147467259); /*0x41194f*/
      v9 = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x411960*/
      v3 = *(_DWORD *)(*((_DWORD *)this + 25) - 12) == 0; /*0x411967*/
      LOBYTE(v17) = 2; /*0x41196e*/
      if ( v3 ) /*0x411976*/
        sub_403480(&v9, "%d%%", (int)(v14 * 100.0)); /*0x41199e*/
      else
        sub_4033C0((volatile signed __int32 **)&v9, (char **)this + 25); /*0x41197d*/
      CDC::SetBkMode((CDC *)v15, 1); /*0x4119ac*/
      v10[1] = 0; /*0x4119b1*/
      v10[0] = &CRgn::`vftable'; /*0x4119b9*/
      LOBYTE(v17) = 3; /*0x4119db*/
      RectRgn = CreateRectRgn(x1.left, x1.top, x1.right, x1.bottom); /*0x4119e3*/
      CGdiObject::Attach((CGdiObject *)v10, RectRgn); /*0x4119ea*/
      CDC::SelectClipRgn((CDC *)v15, (struct CRgn *)v10); /*0x4119f8*/
      CDC::SetTextColor((CDC *)v15, *((_DWORD *)this + 31)); /*0x411a05*/
      v5 = v9; /*0x411a0a*/
      (*((void (__thiscall **)(HDC *, int, _DWORD, struct tagRECT *, int))v15[0] + 26))( /*0x411a25*/
        v15,
        v9,
        *(_DWORD *)(v9 - 12),
        &Rect,
        37);
      CGdiObject::DeleteObject((CGdiObject *)v10); /*0x411a2b*/
      v6 = CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom); /*0x411a44*/
      CGdiObject::Attach((CGdiObject *)v10, v6); /*0x411a4b*/
      CDC::SelectClipRgn((CDC *)v15, (struct CRgn *)v10); /*0x411a59*/
      CDC::SetTextColor((CDC *)v15, *((_DWORD *)this + 30)); /*0x411a66*/
      (*((void (__thiscall **)(HDC *, int, _DWORD, struct tagRECT *, int))v15[0] + 26))( /*0x411a82*/
        v15,
        v5,
        *(_DWORD *)(v5 - 12),
        &Rect,
        37);
      LOBYTE(v17) = 2; /*0x411a88*/
      v10[0] = &CRgn::`vftable'; /*0x411a90*/
      sub_411330((CGdiObject *)v10); /*0x411a98*/
      LOBYTE(v17) = 1; /*0x411aa0*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v5 - 16 + 12)) <= 0 ) /*0x411ab5*/
        (*(void (__thiscall **)(_DWORD, int))(**(_DWORD **)(v5 - 16) + 4))(*(_DWORD *)(v5 - 16), v5 - 16); /*0x411abf*/
    }
    LOBYTE(v17) = 0; /*0x411ac5*/
    sub_411720((CDC *)v15); /*0x411acd*/
    v17 = -1; /*0x411ad9*/
    CPaintDC::~CPaintDC((CPaintDC *)v16); /*0x411ae4*/
  }
}