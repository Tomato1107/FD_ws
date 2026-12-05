// rea decompile_all
// name: sub_4080D0
// address: 0x4080d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_4080D0(char *this, char a2)
{
  *(_DWORD *)this = &CCriticalSection::`vftable'; /*0x4080d7*/
  DeleteCriticalSection((LPCRITICAL_SECTION)(this + 8)); /*0x4080dd*/
  sub_424C01(this); /*0x4080e5*/
  if ( (a2 & 1) != 0 ) /*0x4080ef*/
    operator delete(this); /*0x4080f2*/
  return this; /*0x4080fc*/
}