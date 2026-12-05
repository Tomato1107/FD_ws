// rea decompile_all
// name: sub_411D10
// address: 0x411d10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned __int16 __thiscall sub_411D10(_WORD *this, __int16 a2, __int16 a3, unsigned __int16 a4, char a5)
{
  unsigned __int16 result; // ax

  *this = a2; /*0x411d1d*/
  *(this + 1) = a3; /*0x411d24*/
  *((_BYTE *)this + 6) = a5; /*0x411d28*/
  if ( a5 ) /*0x411d2d*/
  {
    result = sub_411C20(a4); /*0x411d36*/
    *(this + 2) = result; /*0x411d3b*/
  }
  else
  {
    *(this + 2) = a4; /*0x411d48*/
    return a4; /*0x411d43*/
  }
  return result; /*0x411d3f*/
}