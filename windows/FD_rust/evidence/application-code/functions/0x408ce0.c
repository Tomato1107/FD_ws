// rea decompile_all
// name: sub_408CE0
// address: 0x408ce0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408CE0(char *this, __int16 a2, int a3, int a4)
{
  int v6; // edi
  int v7; // ebx

  if ( a3 < 4 ) /*0x408ceb*/
    return -2; /*0x408cee*/
  v6 = 0; /*0x408d07*/
  v7 = sub_415480(500); /*0x408d26*/
  if ( !(unsigned __int8)sub_4152D0(*(this + 11924), 133, 128) /*0x408d68*/
    || !(unsigned __int8)sub_415320(*(this + 11924), a2, a4, a3)
    || !(unsigned __int8)sub_4152D0(*(this + 11924), 133, 1) )
  {
    v6 = -2; /*0x408d71*/
  }
  sub_415480(v7); /*0x408d80*/
  return v6; /*0x408ced*/
}