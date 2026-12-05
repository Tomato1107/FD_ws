// rea decompile_all
// name: sub_4054C0
// address: 0x4054c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4054C0(int *this, int a2)
{
  int v2; // esi
  int result; // eax
  unsigned __int8 *i; // edx

  v2 = *(this + 888); /*0x4054c1*/
  result = 0; /*0x4054c7*/
  if ( v2 ) /*0x4054cb*/
  {
    if ( v2 <= 0 ) /*0x4054cf*/
    {
      return 0; /*0x4054f7*/
    }
    else
    {
      for ( i = (unsigned __int8 *)this + 253; *i != a2 || result == *(this + 889); i += 9 ) /*0x4054d5*/
      {
        if ( ++result >= v2 ) /*0x4054f5*/
          return 0; /*0x4054f5*/
      }
      return 1; /*0x405501*/
    }
  }
  return result; /*0x4054fb*/
}