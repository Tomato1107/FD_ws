// rea decompile_all
// name: sub_414F70
// address: 0x414f70
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned __int8 __thiscall sub_414F70(int this)
{
  unsigned __int8 result; // al
  int v2; // esi
  unsigned __int8 v3; // bl

  result = 0; /*0x414f71*/
  v2 = *(_DWORD *)(this + 80); /*0x414f78*/
  v3 = 3; /*0x414f7b*/
  if ( (*(_BYTE *)(this + 8) & 0xFE) != 0 ) /*0x414f7d*/
  {
    do /*0x414faa*/
    {
      *(_WORD *)(v2 + 2 * result++) = _byteswap_ushort(*(_WORD *)(v3 + this + 6)); /*0x414f9a*/
      v3 += 2; /*0x414fa5*/
    }
    while ( result < (unsigned __int8)(*(_BYTE *)(this + 8) >> 1) ); /*0x414faa*/
  }
  return result; /*0x414fad*/
}