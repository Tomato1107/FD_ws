// rea decompile_all
// name: sub_413430
// address: 0x413430
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

__int16 __thiscall sub_413430(_DWORD *this)
{
  int v1; // edx
  _DWORD *v2; // eax
  __int16 v3; // si

  v1 = *(this + 2); /*0x413430*/
  if ( !v1 ) /*0x413435*/
    AfxThrowInvalidArgException(); /*0x413437*/
  v2 = *(_DWORD **)(v1 + 4); /*0x41343c*/
  v3 = *(_WORD *)(v1 + 8); /*0x413440*/
  *(this + 2) = v2; /*0x413444*/
  if ( v2 ) /*0x413449*/
    *v2 = 0; /*0x41344c*/
  else
    *(this + 1) = 0; /*0x41345d*/
  sub_413270((int)this, (_DWORD *)v1); /*0x413452*/
  return v3; /*0x41345b*/
}