// rea decompile_all
// name: sub_408F00
// address: 0x408f00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408F00(int this, int a2, int a3, int a4)
{
  int result; // eax

  *(_DWORD *)(this + 11924) = a2; /*0x408f04*/
  result = a3; /*0x408f0a*/
  *(_DWORD *)(this + 9368) = *(_DWORD *)a3; /*0x408f10*/
  LOBYTE(result) = *(_BYTE *)(a3 + 4); /*0x408f16*/
  *(_BYTE *)(this + 9372) = result; /*0x408f1d*/
  *(_DWORD *)(this + 11932) = 1; /*0x408f23*/
  *(_DWORD *)(this + 11944) = a4; /*0x408f2d*/
  return result; /*0x408f33*/
}