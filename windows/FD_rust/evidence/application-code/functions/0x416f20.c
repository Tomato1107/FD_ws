// rea decompile_all
// name: sub_416F20
// address: 0x416f20
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 *__thiscall sub_416F20(int this)
{
  HMODULE StringResourceHandle; // eax
  HMODULE v3; // eax
  HMODULE v4; // eax

  StringResourceHandle = AfxFindStringResourceHandle(0xB4u); /*0x416f28*/
  if ( StringResourceHandle ) /*0x416f2f*/
    sub_402E30((int *)(this + 88), StringResourceHandle, 0xB4u); /*0x416f3a*/
  v3 = AfxFindStringResourceHandle(0xB3u); /*0x416f44*/
  if ( v3 ) /*0x416f4b*/
    sub_402E30((int *)(this + 92), v3, 0xB3u); /*0x416f56*/
  v4 = AfxFindStringResourceHandle(0xD2u); /*0x416f60*/
  if ( v4 ) /*0x416f67*/
    sub_402E30((int *)(this + 96), v4, 0xD2u); /*0x416f72*/
  sub_4033C0((volatile signed __int32 **)this, (char **)(this + 88)); /*0x416f7d*/
  sub_402EF0((volatile signed __int32 **)(this + 76), (char *)&byte_453BDA, 0); /*0x416f8c*/
  sub_402EF0((volatile signed __int32 **)(this + 80), (char *)&byte_453BDA, 0); /*0x416f9b*/
  return sub_402EF0((volatile signed __int32 **)(this + 84), (char *)&byte_453BDA, 0); /*0x416faf*/
}