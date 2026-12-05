// rea decompile_all
// name: sub_411720
// address: 0x411720
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_411720(CDC *this)
{
  int v2; // eax

  *(_DWORD *)this = &CMemDC::`vftable'; /*0x41174b*/
  if ( *((_DWORD *)this + 12) ) /*0x41175b*/
  {
    BitBlt( /*0x411786*/
      *(HDC *)(*((_DWORD *)this + 7) + 4),
      *((_DWORD *)this + 8),
      *((_DWORD *)this + 9),
      *((_DWORD *)this + 10) - *((_DWORD *)this + 8),
      *((_DWORD *)this + 11) - *((_DWORD *)this + 9),
      *((HDC *)this + 1),
      *((_DWORD *)this + 8),
      *((_DWORD *)this + 9),
      0xCC0020u);
    v2 = *((_DWORD *)this + 6); /*0x41178c*/
    if ( v2 ) /*0x411793*/
      CDC::SelectGdiObject(*((HDC *)this + 1), *(HGDIOBJ *)(v2 + 4)); /*0x4117ab*/
    else
      CDC::SelectGdiObject(*((HDC *)this + 1), 0); /*0x41179c*/
  }
  else
  {
    *((_DWORD *)this + 2) = 0; /*0x4117b2*/
    *((_DWORD *)this + 1) = 0; /*0x4117b5*/
  }
  *((_DWORD *)this + 4) = &CBitmap::`vftable'; /*0x4117bf*/
  sub_411330((CDC *)((char *)this + 16)); /*0x4117c5*/
  CDC::~CDC(this); /*0x4117d4*/
}