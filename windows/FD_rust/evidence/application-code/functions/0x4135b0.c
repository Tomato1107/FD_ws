// rea decompile_all
// name: sub_4135B0
// address: 0x4135b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_4135B0(int *this, _WORD *a2)
{
  _DWORD *result; // eax
  int v4; // ecx

  result = sub_4134A0((int)this, 0, *(this + 1)); /*0x4135b9*/
  *((_WORD *)result + 4) = *a2; /*0x4135c5*/
  v4 = *(this + 1); /*0x4135c9*/
  if ( v4 ) /*0x4135ce*/
    *(_DWORD *)(v4 + 4) = result; /*0x4135d0*/
  else
    *(this + 2) = (int)result; /*0x4135da*/
  *(this + 1) = (int)result; /*0x4135d3*/
  return result; /*0x4135d6*/
}