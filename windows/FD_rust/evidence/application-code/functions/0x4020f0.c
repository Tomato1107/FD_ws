// rea decompile_all
// name: sub_4020F0
// address: 0x4020f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 *__cdecl sub_4020F0(volatile signed __int32 *a1)
{
  int (__thiscall ***v1)(_DWORD, _DWORD, int); // eax
  int v3; // eax
  int v4; // edi

  v1 = (int (__thiscall ***)(_DWORD, _DWORD, int))(*(int (__thiscall **)(volatile signed __int32))(**(_DWORD **)a1 + 16))(*a1); /*0x4020fd*/
  if ( *((int *)a1 + 3) >= 0 && v1 == *(int (__thiscall ****)(_DWORD, _DWORD, int))a1 ) /*0x40210a*/
  {
    _InterlockedExchangeAdd(a1 + 3, 1u); /*0x402113*/
    return a1; /*0x402117*/
  }
  else
  {
    v3 = (**v1)(v1, *((_DWORD *)a1 + 1), 1); /*0x402128*/
    v4 = v3; /*0x40212a*/
    if ( !v3 ) /*0x40212e*/
      sub_401340(); /*0x402130*/
    *(_DWORD *)(v3 + 4) = *((_DWORD *)a1 + 1); /*0x402138*/
    memcpy_s((void *const)(v3 + 16), *((_DWORD *)a1 + 1) + 1, (const void *const)(a1 + 4), *((_DWORD *)a1 + 1) + 1); /*0x402149*/
    return (volatile signed __int32 *)v4; /*0x402151*/
  }
}