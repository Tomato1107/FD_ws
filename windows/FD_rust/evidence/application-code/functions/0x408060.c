// rea decompile_all
// name: sub_408060
// address: 0x408060
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_408060(int this, int a2, int a3)
{
  void *v4; // eax

  if ( *(_DWORD *)(this + 4) ) /*0x408063*/
  {
    operator delete(*(void **)(this + 4)); /*0x40806c*/
    *(_DWORD *)(this + 4) = 0; /*0x408074*/
  }
  if ( a3 ) /*0x408084*/
  {
    v4 = operator new[](4 * a2); /*0x408099*/
    *(_DWORD *)(this + 4) = v4; /*0x4080a1*/
    if ( !v4 ) /*0x4080a6*/
      AfxThrowInvalidArgException(); /*0x4080a8*/
    memset(v4, 0, 4 * a2); /*0x4080b8*/
  }
  *(_DWORD *)(this + 8) = a2; /*0x4080c0*/
}