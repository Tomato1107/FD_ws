// rea decompile_all
// name: sub_40F4D0
// address: 0x40f4d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40F4D0(int this, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int result; // eax

  if ( sub_4189A0(a4 + a3 + 8 * a4, (void *)(this + 532)) ) /*0x40f518*/
  {
    *(_DWORD *)(this + 528) = a3; /*0x40f529*/
    *(_DWORD *)(this + 564) = a4; /*0x40f52f*/
    *(_DWORD *)(this + 560) = a5; /*0x40f535*/
    *(_DWORD *)(this + 592) = a6; /*0x40f53b*/
  }
  else
  {
    *(_DWORD *)(this + 560) = 0; /*0x40f543*/
  }
  *(_DWORD *)(this + 568) = a2; /*0x40f555*/
  sub_4033C0((volatile signed __int32 **)(this + 596), (char **)&a7); /*0x40f562*/
  result = a7 - 16; /*0x40f56b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a7 - 16 + 12)) <= 0 ) /*0x40f583*/
    return (*(int (__stdcall **)(int))(**(_DWORD **)result + 4))(result); /*0x40f58d*/
  return result; /*0x40f58f*/
}