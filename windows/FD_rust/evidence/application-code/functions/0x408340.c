// rea decompile_all
// name: sub_408340
// address: 0x408340
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408340(_DWORD *this, int a2, volatile signed __int32 **a3)
{
  int result; // eax
  _DWORD *v4; // [esp+0h] [ebp-4h] BYREF

  v4 = this; /*0x408340*/
  result = sub_408170(this, a2, (int *)&v4, (unsigned int *)&a2); /*0x408350*/
  if ( result ) /*0x408357*/
  {
    sub_4033C0(a3, (char **)(result + 4)); /*0x408365*/
    return 1; /*0x40836a*/
  }
  return result; /*0x40835a*/
}