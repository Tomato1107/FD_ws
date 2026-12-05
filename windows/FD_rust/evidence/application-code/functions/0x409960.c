// rea decompile_all
// name: sub_409960
// address: 0x409960
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_409960(const unsigned __int8 **a1, unsigned __int8 *Str2)
{
  int v2; // ebp
  int v3; // edi
  const unsigned __int8 **i; // esi

  v2 = -1; /*0x409968*/
  v3 = 0; /*0x40996b*/
  for ( i = a1; _mbscmp(*i, "NULL"); i += 9 ) /*0x40996d*/
  {
    if ( !Str2 ) /*0x40998a*/
      sub_4010C0(-2147467259); /*0x4099a8*/
    if ( !_mbscmp(i[1], Str2) ) /*0x40999b*/
    {
      v2 = atoi((const char *)a1[9 * v3]); /*0x4099bc*/
      break; /*0x4099bc*/
    }
    ++v3; /*0x40999d*/
  }
  if ( _InterlockedDecrement((volatile signed __int32 *)Str2 - 1) <= 0 ) /*0x4099d2*/
    (*(void (__stdcall **)(unsigned __int8 *))(**((_DWORD **)Str2 - 4) + 4))(Str2 - 16); /*0x4099dc*/
  return v2; /*0x4099de*/
}