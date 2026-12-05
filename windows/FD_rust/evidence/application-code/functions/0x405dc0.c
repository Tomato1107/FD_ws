// rea decompile_all
// name: sub_405DC0
// address: 0x405dc0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_405DC0(_DWORD *this)
{
  int v1; // ecx
  int result; // eax
  int v3; // eax

  v1 = *(_DWORD *)(*this - 16); /*0x405dc2*/
  if ( !v1 || (result = (*(int (__thiscall **)(int))(*(_DWORD *)v1 + 16))(v1)) == 0 ) /*0x405dd2*/
  {
    v3 = sub_4200D6(); /*0x405dd4*/
    return (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 16))(v3); /*0x405de0*/
  }
  return result; /*0x405de2*/
}