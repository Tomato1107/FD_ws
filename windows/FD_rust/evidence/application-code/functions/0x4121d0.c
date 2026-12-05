// rea decompile_all
// name: sub_4121D0
// address: 0x4121d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_4121D0(int *this, _DWORD *a2)
{
  _DWORD *result; // eax
  _DWORD *v4; // ecx

  result = sub_412070((int)this, *(this + 2), 0); /*0x4121d9*/
  result[2] = *a2; /*0x4121e4*/
  result[3] = a2[1]; /*0x4121ea*/
  result[4] = a2[2]; /*0x4121f0*/
  result[5] = a2[3]; /*0x4121f6*/
  result[6] = a2[4]; /*0x4121fc*/
  result[7] = a2[5]; /*0x412202*/
  v4 = (_DWORD *)*(this + 2); /*0x412205*/
  if ( v4 ) /*0x41220a*/
    *v4 = result; /*0x41220c*/
  else
    *(this + 1) = (int)result; /*0x412215*/
  *(this + 2) = (int)result; /*0x41220e*/
  return result; /*0x412211*/
}