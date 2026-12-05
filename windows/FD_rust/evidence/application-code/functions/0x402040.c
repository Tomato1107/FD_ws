// rea decompile_all
// name: sub_402040
// address: 0x402040
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 *__thiscall sub_402040(volatile signed __int32 **this)
{
  volatile signed __int32 *v2; // ecx
  volatile signed __int32 *result; // eax
  int v4; // edi

  v2 = *this; /*0x402043*/
  result = v2 - 4; /*0x402049*/
  v4 = *((_DWORD *)v2 - 4); /*0x40204d*/
  if ( *((_DWORD *)v2 - 3) ) /*0x402045*/
  {
    if ( *((int *)result + 3) >= 0 ) /*0x402058*/
    {
      if ( _InterlockedDecrement(result + 3) <= 0 ) /*0x402083*/
        (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)result + 4))(result); /*0x40208d*/
      result = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x402098*/
      *this = result; /*0x40209b*/
    }
    else
    {
      if ( *((int *)v2 - 2) < 0 ) /*0x40205e*/
        sub_4010C0(-2147024809); /*0x402065*/
      *((_DWORD *)v2 - 3) = 0; /*0x40206a*/
      result = *this; /*0x402071*/
      *(_BYTE *)*this = 0; /*0x402074*/
    }
  }
  return result; /*0x402073*/
}