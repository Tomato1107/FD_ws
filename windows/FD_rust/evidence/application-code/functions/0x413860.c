// rea decompile_all
// name: sub_413860
// address: 0x413860
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_413860(int this)
{
  double v2; // st7
  double v3; // st6
  unsigned int v4; // eax

  CWnd::CWnd((CWnd *)this); /*0x413889*/
  *(_DWORD *)this = &CPIC::`vftable'; /*0x413897*/
  CDC::CDC((CDC *)(this + 108)); /*0x41389d*/
  *(_DWORD *)(this + 128) = 0; /*0x4138aa*/
  *(_DWORD *)(this + 124) = &CBitmap::`vftable'; /*0x4138b0*/
  sub_413400((_DWORD *)(this + 132), 10); /*0x4138b7*/
  sub_413400((_DWORD *)(this + 160), 10); /*0x4138c4*/
  sub_413400((_DWORD *)(this + 188), 10); /*0x4138d1*/
  sub_413400((_DWORD *)(this + 216), 10); /*0x4138de*/
  sub_413400((_DWORD *)(this + 244), 10); /*0x4138eb*/
  sub_413400((_DWORD *)(this + 272), 10); /*0x4138f8*/
  sub_413400((_DWORD *)(this + 300), 10); /*0x413905*/
  sub_413400((_DWORD *)(this + 328), 10); /*0x413912*/
  sub_413400((_DWORD *)(this + 356), 10); /*0x41391f*/
  sub_413400((_DWORD *)(this + 384), 10); /*0x41392c*/
  sub_413400((_DWORD *)(this + 412), 10); /*0x413939*/
  sub_413400((_DWORD *)(this + 440), 10); /*0x413946*/
  sub_413400((_DWORD *)(this + 468), 10); /*0x413953*/
  sub_413400((_DWORD *)(this + 496), 10); /*0x413960*/
  sub_413400((_DWORD *)(this + 524), 10); /*0x41396d*/
  sub_413400((_DWORD *)(this + 552), 10); /*0x41397a*/
  v2 = 2.0; /*0x41397f*/
  v3 = 1.0; /*0x413985*/
  *(_DWORD *)(this + 84) = 7; /*0x413987*/
  v4 = 3; /*0x41398e*/
  while ( 1 ) /*0x413993*/
  {
    if ( (v4 & 1) != 0 ) /*0x413995*/
      v3 = v3 * v2; /*0x413997*/
    v4 >>= 1; /*0x413999*/
    if ( !v4 ) /*0x41399b*/
      break; /*0x41399b*/
    v2 = v2 * v2; /*0x41399f*/
  }
  *(_DWORD *)(this + 100) = (int)v3; /*0x4139aa*/
  *(_WORD *)(this + 596) = 0; /*0x4139b3*/
  *(_WORD *)(this + 602) = 0; /*0x4139ba*/
  *(_DWORD *)(this + 104) = 0; /*0x4139c1*/
  *(_DWORD *)(this + 88) = 1; /*0x4139c4*/
  *(_DWORD *)(this + 92) = 2; /*0x4139cb*/
  *(_DWORD *)(this + 96) = 25; /*0x4139d2*/
  *(_WORD *)(this + 598) = 0; /*0x4139d9*/
  *(_WORD *)(this + 600) = 0; /*0x4139e0*/
  *(_DWORD *)(this + 604) = 0; /*0x4139e7*/
  *(_DWORD *)(this + 608) = 0; /*0x4139ed*/
  *(_DWORD *)(this + 612) = 0; /*0x4139f3*/
  *(_DWORD *)(this + 616) = 0; /*0x4139f9*/
  return this; /*0x413a01*/
}