// rea decompile_all
// name: sub_413040
// address: 0x413040
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_413040(char a1, __int16 a2, __int16 a3, __int16 a4)
{
  _WORD v5[4]; // [esp+0h] [ebp-Ch] BYREF

  if ( !a3 || !a4 ) /*0x413060*/
    return (unsigned __int8)sub_4152D0(a1, 128, a2); /*0x4130c6*/
  v5[3] = a3; /*0x41306a*/
  v5[2] = a4; /*0x413074*/
  v5[0] = a2; /*0x41307d*/
  v5[1] = 1; /*0x41308d*/
  return (unsigned __int8)sub_415320(a1, 128, v5, 4); /*0x41309b*/
}