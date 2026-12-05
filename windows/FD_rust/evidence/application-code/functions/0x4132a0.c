// rea decompile_all
// name: sub_4132A0
// address: 0x4132a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4132A0(int this)
{
  double v2; // st7
  int v3; // edx
  HDC CompatibleDC; // eax
  void *v5; // edi
  HBITMAP CompatibleBitmap; // eax
  HWND v8; // [esp-8h] [ebp-54h]
  float v9; // [esp+10h] [ebp-3Ch]
  _BYTE v10[8]; // [esp+14h] [ebp-38h] BYREF
  struct tagRECT Rect; // [esp+1Ch] [ebp-30h] BYREF
  _BYTE v12[4]; // [esp+2Ch] [ebp-20h] BYREF
  HDC v13; // [esp+30h] [ebp-1Ch]
  HDC hdc; // [esp+34h] [ebp-18h]
  int v15; // [esp+48h] [ebp-4h]

  sub_429365(this); /*0x4132cd*/
  v8 = *(HWND *)(this + 32); /*0x4132da*/
  v15 = 0; /*0x4132db*/
  GetClientRect(v8, &Rect); /*0x4132e3*/
  CDC::SelectStockObject((CDC *)v12, 5); /*0x4132ef*/
  CDC::SetMapMode((CDC *)v12, 2); /*0x4132fa*/
  CDC::SetViewportOrg(v12, v10, 0, 0); /*0x41330c*/
  DPtoLP(hdc, (LPPOINT)&Rect, 2); /*0x41331d*/
  v2 = (double)(Rect.top - Rect.bottom); /*0x413333*/
  v3 = Rect.right - Rect.left; /*0x413337*/
  *(_DWORD *)(this + 580) = Rect.top - Rect.bottom; /*0x41333b*/
  *(_DWORD *)(this + 584) = v3; /*0x413341*/
  v9 = v2 / 4400.0; /*0x41334d*/
  *(float *)(this + 588) = v9; /*0x413355*/
  *(_DWORD *)(this + 592) = (int)(v9 * 300.0 * 4.0); /*0x41336e*/
  CompatibleDC = CreateCompatibleDC(0); /*0x413377*/
  CDC::Attach((CDC *)(this + 108), CompatibleDC); /*0x413380*/
  v5 = (void *)(this + 124); /*0x413398*/
  CompatibleBitmap = CreateCompatibleBitmap(v13, *(_DWORD *)(this + 584), *(_DWORD *)(this + 580)); /*0x41339b*/
  CGdiObject::Attach((CGdiObject *)(this + 124), CompatibleBitmap); /*0x4133a4*/
  if ( this != -124 ) /*0x4133ab*/
    v5 = *(void **)(this + 128); /*0x4133ad*/
  CDC::SelectGdiObject(*(HDC *)(this + 112), v5); /*0x4133b5*/
  CDC::FillSolidRect((CDC *)(this + 108), 0, 0, *(_DWORD *)(this + 584), *(_DWORD *)(this + 580), 0xFFFFFFu); /*0x4133d3*/
  v15 = -1; /*0x4133dc*/
  return sub_4293B9(v12); /*0x4133e9*/
}