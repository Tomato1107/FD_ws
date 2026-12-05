// rea decompile_all
// name: sub_405C40
// address: 0x405c40
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_405C40(int *this, int a2, int a3, int a4)
{
  int v6; // edi
  _DWORD v7[2]; // [esp+4h] [ebp-Ch] BYREF

  if ( !sub_418150(a3) ) /*0x405c5c*/
    return 1; /*0x405c65*/
  v6 = *(_DWORD *)(*(this + 58) + 8); /*0x405c87*/
  if ( sub_405B40(this, a2, v7, a4) && sub_418150(v7) )
    return v6 != *(_DWORD *)(*(this + 58) + 8) ? 2 : 0;
  else
    return 1; /*0x405cb5*/
}