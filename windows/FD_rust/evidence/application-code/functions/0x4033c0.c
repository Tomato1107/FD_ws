// rea decompile_all
// name: sub_4033C0
// address: 0x4033c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 **__thiscall sub_4033C0(volatile signed __int32 **this, char **a2)
{
  volatile signed __int32 *v3; // eax
  volatile signed __int32 *v4; // esi
  volatile signed __int32 *v5; // ebp

  v3 = (volatile signed __int32 *)(*a2 - 16); /*0x4033cc*/
  v4 = *this - 4; /*0x4033cf*/
  if ( v3 == v4 ) /*0x4033d4*/
    return this; /*0x40342a*/
  if ( *((int *)v4 + 3) >= 0 && *v3 == *v4 ) /*0x4033e4*/
  {
    v5 = sub_4020F0(v3); /*0x4033ed*/
    if ( _InterlockedDecrement(v4 + 3) <= 0 ) /*0x4033fc*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v4 + 4))(v4); /*0x403406*/
    *this = v5 + 4; /*0x40340b*/
    return this; /*0x40340f*/
  }
  else
  {
    sub_402EF0(this, *a2, *((_DWORD *)*a2 - 3)); /*0x40341d*/
    return this; /*0x403423*/
  }
}