// rea decompile_all
// name: sub_408F60
// address: 0x408f60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408F60(int this, char a2)
{
  int result; // eax

  if ( *(_DWORD *)(this + 11944) == 1 ) /*0x408f6a*/
  {
    result = *(_DWORD *)(this + 204); /*0x408f6c*/
    if ( *(_BYTE *)(result + 13) ) /*0x408f72*/
    {
      sub_401200(*(_DWORD *)(this + 212)); /*0x408f7e*/
      sub_416070(*(unsigned __int8 *)(this + 11924), *(unsigned __int8 *)(*(_DWORD *)(this + 204) + 13), a2); /*0x408f9b*/
      return (*(int (__thiscall **)(_DWORD))(**(_DWORD **)(this + 212) + 20))(*(_DWORD *)(this + 212)); /*0x408fab*/
    }
  }
  return result; /*0x408fad*/
}