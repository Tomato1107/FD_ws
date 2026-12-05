// rea decompile_all
// name: sub_4156C0
// address: 0x4156c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__stdcall sub_4156C0(_DWORD *a1, int a2)
{
  int v2; // eax
  unsigned __int16 v3; // ax
  int v4; // eax

  v2 = a2; /*0x4156e8*/
  if ( *(int *)(a2 - 4) > 1 ) /*0x4156f4*/
  {
    sub_401350(&a2, *(_DWORD *)(a2 - 12)); /*0x4156fe*/
    v2 = a2; /*0x415703*/
  }
  v3 = strtoul((const char *)(v2 + 3), 0, 10); /*0x415713*/
  if ( v3 > 9u ) /*0x41571c*/
    sub_403480(&a2, "\\\\.\\COM%d", v3); /*0x415729*/
  *a1 = sub_4020F0((volatile signed __int32 *)(a2 - 16)) + 4; /*0x415745*/
  v4 = a2 - 16; /*0x41574b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a2 - 16 + 12)) <= 0 ) /*0x415766*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v4 + 4))(v4); /*0x415770*/
  return a1; /*0x415774*/
}