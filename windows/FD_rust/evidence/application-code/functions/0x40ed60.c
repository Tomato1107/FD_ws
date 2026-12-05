// rea decompile_all
// name: sub_40ED60
// address: 0x40ed60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __cdecl sub_40ED60(CWnd *a1)
{
  bool v1; // zf
  _BYTE v3[8]; // [esp+0h] [ebp-14h] BYREF
  _BYTE v4[8]; // [esp+8h] [ebp-Ch] BYREF

  v1 = *((_DWORD *)a1 + 145) == 1; /*0x40ed72*/
  qmemcpy(v4, "1fBVA", 5); /*0x40ed7d*/
  qmemcpy(v3, "ABV1f", 5); /*0x40ed94*/
  if ( v1 ) /*0x40edac*/
    sub_40EC00(a1, (int)v3, 5u); /*0x40edb3*/
  else
    sub_40EC00(a1, (int)v4, 5u); /*0x40edba*/
  return 0; /*0x40edbf*/
}