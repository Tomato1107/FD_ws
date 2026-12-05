// rea decompile_all
// name: sub_403380
// address: 0x403380
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char __thiscall sub_403380(int *this, int a2)
{
  char result; // al
  HMODULE StringResourceHandle; // eax

  result = 0; /*0x403387*/
  if ( a2 && (a2 & 0xFFFF0000) == 0 ) /*0x403393*/
  {
    StringResourceHandle = AfxFindStringResourceHandle((unsigned __int16)a2); /*0x40339a*/
    if ( StringResourceHandle ) /*0x4033a1*/
      sub_402E30(this, StringResourceHandle, (unsigned __int16)a2); /*0x4033a7*/
    return 1; /*0x4033ac*/
  }
  return result; /*0x4033af*/
}