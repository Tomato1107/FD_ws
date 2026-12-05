// rea decompile_all
// name: sub_416380
// address: 0x416380
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_416380(_BYTE *this, _BYTE *a2)
{
  char v2; // al
  int v4; // edx
  int v5; // eax

  v2 = *(this + 11); /*0x416380*/
  if ( v2 == -1 ) /*0x41638a*/
  {
    if ( *(this + 8) != *a2 ) /*0x416391*/
      return 0; /*0x416396*/
  }
  else if ( *(this + 8) != *a2 || v2 != a2[2] ) /*0x4163a3*/
  {
    return 0; /*0x4163a3*/
  }
  v4 = (unsigned __int8)*(this + 10); /*0x4163a5*/
  v5 = (unsigned __int8)*(this + 9); /*0x4163a9*/
  if ( v5 > v4 ) /*0x4163af*/
    return 0; /*0x4163af*/
  while ( v5 != (unsigned __int8)a2[1] ) /*0x4163b7*/
  {
    if ( ++v5 > v4 ) /*0x4163bc*/
      return 0; /*0x4163c1*/
  }
  return 1; /*0x416395*/
}