// rea decompile_all
// name: sub_411330
// address: 0x411330
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

// bad sp value at call has been detected, the output may be wrong!
int __thiscall sub_411330(CGdiObject *this)
{
  int v2; // [esp+0h] [ebp-28h] BYREF
  int *v3; // [esp+18h] [ebp-10h]
  int v4; // [esp+24h] [ebp-4h]

  v3 = &v2; /*0x411369*/
  *(_DWORD *)this = &off_455284; /*0x41136c*/
  v4 = 0; /*0x411372*/
  return CGdiObject::DeleteObject(this); /*0x41137e*/
}