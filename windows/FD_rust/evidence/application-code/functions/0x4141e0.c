// rea decompile_all
// name: sub_4141E0
// address: 0x4141e0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned __int16 __thiscall sub_4141E0(int this, CDC *a2)
{
  unsigned __int16 result; // ax

  sub_413240((int *)this, a2); /*0x4141e9*/
  sub_413EB0(this, (HDC *)a2, 0); /*0x4141f3*/
  sub_413D00(this, *(_WORD *)(this + 596), (HDC *)a2, 0xFF00FFu, *(_DWORD *)(this + 604)); /*0x41420f*/
  sub_413D00(this, *(_WORD *)(this + 598), (HDC *)a2, 0xFF00FFu, *(_DWORD *)(this + 608)); /*0x41422b*/
  sub_413D00(this, *(_WORD *)(this + 600), (HDC *)a2, 0xFF00FFu, *(_DWORD *)(this + 612)); /*0x414247*/
  result = sub_413D00(this, *(_WORD *)(this + 602), (HDC *)a2, 0xFF00FFu, *(_DWORD *)(this + 616)); /*0x414263*/
  if ( (*(_BYTE *)(this + 84) & 1) != 0 ) /*0x41426c*/
  {
    sub_413BA0(this, this + 132, (HDC *)a2, 0); /*0x41427a*/
    result = sub_413BA0(this, this + 356, (HDC *)a2, 0); /*0x41428b*/
  }
  if ( (*(_BYTE *)(this + 84) & 2) != 0 ) /*0x414294*/
  {
    sub_413BA0(this, this + 160, (HDC *)a2, 0xFFu); /*0x4142a5*/
    result = sub_413BA0(this, this + 384, (HDC *)a2, 0xFFu); /*0x4142b9*/
  }
  if ( (*(_BYTE *)(this + 84) & 4) != 0 ) /*0x4142c2*/
  {
    sub_413BA0(this, this + 188, (HDC *)a2, 0xFF00u); /*0x4142d3*/
    result = sub_413BA0(this, this + 412, (HDC *)a2, 0xFF00u); /*0x4142e7*/
  }
  if ( (*(_BYTE *)(this + 84) & 8) != 0 ) /*0x4142f0*/
  {
    sub_413BA0(this, this + 216, (HDC *)a2, 0xFF0000u); /*0x414301*/
    result = sub_413BA0(this, this + 440, (HDC *)a2, 0xFF0000u); /*0x414315*/
  }
  if ( (*(_BYTE *)(this + 84) & 0x10) != 0 ) /*0x41431e*/
  {
    sub_413BA0(this, this + 244, (HDC *)a2, 0xFFFFu); /*0x41432f*/
    result = sub_413BA0(this, this + 468, (HDC *)a2, 0xFFFFu); /*0x414343*/
  }
  if ( (*(_BYTE *)(this + 84) & 0x20) != 0 ) /*0x41434c*/
  {
    sub_413BA0(this, this + 272, (HDC *)a2, 0xFFFF00u); /*0x41435d*/
    result = sub_413BA0(this, this + 496, (HDC *)a2, 0xFFFF00u); /*0x414371*/
  }
  if ( (*(_BYTE *)(this + 84) & 0x40) != 0 ) /*0x41437a*/
  {
    sub_413BA0(this, this + 300, (HDC *)a2, 0x800080u); /*0x41438b*/
    result = sub_413BA0(this, this + 524, (HDC *)a2, 0x800080u); /*0x41439f*/
  }
  if ( *(char *)(this + 84) < 0 ) /*0x4143a8*/
  {
    sub_413BA0(this, this + 328, (HDC *)a2, 0x8080u); /*0x4143b9*/
    return sub_413BA0(this, this + 552, (HDC *)a2, 0x8080u); /*0x4143cd*/
  }
  return result; /*0x4143d2*/
}