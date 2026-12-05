// rea decompile_all
// name: sub_406AE0
// address: 0x406ae0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_406AE0(_DWORD *this, int ArgList, int a3)
{
  int v3; // esi
  int v4; // eax
  unsigned __int8 *i; // edx

  v3 = *(this + 888); /*0x406ae1*/
  if ( v3 ) /*0x406ae9*/
  {
    v4 = 0; /*0x406aeb*/
    if ( v3 > 0 ) /*0x406aef*/
    {
      for ( i = (unsigned __int8 *)this + 253; *i != ArgList; i += 9 ) /*0x406af6*/
      {
        if ( ++v4 >= v3 ) /*0x406b0d*/
          return; /*0x406b0d*/
      }
      *((_BYTE *)this + 8 * v4 + v4 + 253) = a3; /*0x406b1e*/
      sub_4069B0((CWnd *)this, ArgList, a3); /*0x406b25*/
    }
  }
}