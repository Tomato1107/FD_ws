// rea decompile_all
// name: sub_411C20
// address: 0x411c20
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_411C20(unsigned __int16 a1)
{
  int result; // eax
  int v3; // edx

  result = 0; /*0x411c25*/
  v3 = 16; /*0x411c27*/
  do /*0x411c3e*/
  {
    result *= 2; /*0x411c30*/
    if ( (a1 & 1) != 0 ) /*0x411c35*/
      ++result; /*0x411c37*/
    a1 >>= 1; /*0x411c38*/
    --v3; /*0x411c3b*/
  }
  while ( v3 ); /*0x411c3e*/
  return result; /*0x411c40*/
}