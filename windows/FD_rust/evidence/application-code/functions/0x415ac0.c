// rea decompile_all
// name: sub_415AC0
// address: 0x415ac0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415AC0(_BYTE *this, _BYTE *a2, _BYTE *a3, int a4)
{
  int result; // eax

  result = a4; /*0x415ac4*/
  if ( *(this + 5) ) /*0x415ac0*/
  {
    *a2 = BYTE1(a4); /*0x415ad3*/
    *a3 = a4; /*0x415ad9*/
  }
  else
  {
    *a3 = BYTE1(a4); /*0x415ae7*/
    *a2 = a4; /*0x415aed*/
  }
  return result; /*0x415adb*/
}