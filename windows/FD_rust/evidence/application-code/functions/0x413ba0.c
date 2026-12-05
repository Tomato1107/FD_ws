// rea decompile_all
// name: sub_413BA0
// address: 0x413ba0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned __int16 __thiscall sub_413BA0(int this, int a2, HDC *a3, COLORREF color)
{
  unsigned __int16 result; // ax
  HPEN Pen; // eax
  int v7; // eax
  __int16 v8; // bx
  int **i; // edi
  int v10; // [esp+14h] [ebp-1Ch] BYREF
  _DWORD v11[2]; // [esp+1Ch] [ebp-14h] BYREF
  int v12; // [esp+2Ch] [ebp-4h]

  result = *(_WORD *)(this + 104) + *(_WORD *)(this + 584); /*0x413bd0*/
  v10 = result; /*0x413bdd*/
  if ( *(_DWORD *)(a2 + 12) ) /*0x413be1*/
  {
    v11[1] = 0; /*0x413bea*/
    v11[0] = &CPen::`vftable'; /*0x413bee*/
    v12 = 0; /*0x413bfe*/
    Pen = CreatePen(0, 3, color); /*0x413c02*/
    CGdiObject::Attach((CGdiObject *)v11, Pen); /*0x413c0d*/
    color = unknown_libname_91(v11); /*0x413c22*/
    v7 = *(_DWORD *)(a2 + 4); /*0x413c26*/
    if ( !v7 ) /*0x413c32*/
      AfxThrowInvalidArgException(); /*0x413c34*/
    v8 = v10; /*0x413c43*/
    CDC::MoveTo(a3, &v10, (__int16)v10, *(_DWORD *)(this + 580) - *(__int16 *)(v7 + 8) - *(_DWORD *)(this + 96)); /*0x413c59*/
    for ( i = *(int ***)(a2 + 4); i; v8 -= *(_WORD *)(this + 100) ) /*0x413c63*/
    {
      CDC::LineTo( /*0x413ca2*/
        (CDC *)a3,
        v8,
        (__int16)(*(_WORD *)(this + 580)
                - (int)((double)*((__int16 *)i + 4) * *(float *)(this + 588))
                - *(_WORD *)(this + 96)));
      i = (int **)*i; /*0x413ca7*/
    }
    SelectObject(a3[1], &color); /*0x413cba*/
    CGdiObject::DeleteObject((CGdiObject *)v11); /*0x413cc4*/
    v12 = -1; /*0x413ccd*/
    v11[0] = &CPen::`vftable'; /*0x413cd5*/
    return sub_411330((CGdiObject *)v11); /*0x413cdd*/
  }
  return result; /*0x413ce2*/
}