// rea decompile_all
// name: sub_416420
// address: 0x416420
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_416420(_WORD *this, unsigned __int8 *a2)
{
  int v2; // edx
  int v3; // eax

  if ( *(this + 8) != *a2 ) /*0x41642d*/
    return 0; /*0x41642d*/
  if ( *(this + 11) != a2[2] ) /*0x416438*/
    return 0; /*0x416438*/
  v2 = (unsigned __int16)*(this + 10); /*0x41643a*/
  v3 = (unsigned __int16)*(this + 9); /*0x41643e*/
  if ( v3 > v2 ) /*0x416444*/
    return 0; /*0x416459*/
  while ( v3 != a2[1] ) /*0x416452*/
  {
    if ( ++v3 > v2 ) /*0x416457*/
      return 0; /*0x416457*/
  }
  return 1; /*0x41645b*/
}