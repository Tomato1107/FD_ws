// rea decompile_all
// name: sub_413D00
// address: 0x413d00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_413D00(int this, __int16 a2, HDC *a3, COLORREF color, int h)
{
  int result; // eax
  HPEN Pen; // eax
  _DWORD v8[2]; // [esp+10h] [ebp-1Ch] BYREF
  _BYTE v9[8]; // [esp+18h] [ebp-14h] BYREF
  int v10; // [esp+28h] [ebp-4h]

  result = 0; /*0x413d28*/
  if ( h ) /*0x413d2e*/
  {
    v8[1] = 0; /*0x413d34*/
    v8[0] = &CPen::`vftable'; /*0x413d38*/
    v10 = 0; /*0x413d48*/
    Pen = CreatePen(0, 5, color); /*0x413d4c*/
    CGdiObject::Attach((CGdiObject *)v8, Pen); /*0x413d57*/
    h = unknown_libname_91(v8); /*0x413d71*/
    CDC::MoveTo( /*0x413da8*/
      a3,
      v9,
      0,
      *(_DWORD *)(this + 580)
    - (int)((double)(a2 * *(_DWORD *)(this + 92) + 2000) * *(float *)(this + 588))
    - *(_DWORD *)(this + 96));
    CDC::LineTo( /*0x413de0*/
      (CDC *)a3,
      *(_DWORD *)(this + 584),
      *(_DWORD *)(this + 580)
    - (int)((double)(a2 * *(_DWORD *)(this + 92) + 2000) * *(float *)(this + 588))
    - *(_DWORD *)(this + 96));
    SelectObject(a3[1], &h); /*0x413dee*/
    CGdiObject::DeleteObject((CGdiObject *)v8); /*0x413df8*/
    v10 = -1; /*0x413e01*/
    v8[0] = &CPen::`vftable'; /*0x413e09*/
    return sub_411330((CGdiObject *)v8); /*0x413e11*/
  }
  return result; /*0x413e16*/
}