// rea decompile_all
// name: sub_414EA0
// address: 0x414ea0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char __thiscall sub_414EA0(unsigned __int8 *this)
{
  unsigned __int8 v3; // al
  char v4; // cl
  char v5; // cl
  unsigned __int8 v6; // al

  if ( (unsigned __int16)sub_414E50(this, *(this + 70) - 2) != _byteswap_ushort(*(_WORD *)(this + *(this + 70) + 4)) ) /*0x414ece*/
    return 3; /*0x414ed1*/
  v3 = *(this + 6); /*0x414ed5*/
  v4 = *(this + 72); /*0x414ed8*/
  if ( v3 != v4 && v4 ) /*0x414ee1*/
    return 4; /*0x414ee4*/
  v5 = *(this + 7); /*0x414ee8*/
  *(this + 84) = v3; /*0x414eeb*/
  if ( v5 < 0 ) /*0x414ef0*/
    return 2; /*0x414f05*/
  v6 = 0; /*0x414ef2*/
  while ( byte_4559A0[v6] != v5 ) /*0x414efd*/
  {
    if ( ++v6 >= 9u ) /*0x414f03*/
      return 2; /*0x414f03*/
  }
  return 0; /*0x414ed0*/
}