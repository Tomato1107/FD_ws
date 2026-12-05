// rea decompile_all
// name: sub_415370
// address: 0x415370
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char __thiscall sub_415370(int this, char a2, __int16 a3, int a4, unsigned __int8 a5)
{
  *(_BYTE *)(this + 72) = a2; /*0x415385*/
  *(_WORD *)(this + 74) = a3; /*0x41538c*/
  *(_BYTE *)(this + 73) = 3; /*0x415392*/
  *(_WORD *)(this + 76) = a5; /*0x415396*/
  *(_DWORD *)(this + 80) = a4; /*0x41539a*/
  sub_414FB0((_DWORD **)this); /*0x41539d*/
  while ( *(_BYTE *)(this + 4) ) /*0x4153a2*/
    sub_415220((unsigned __int8 *)this); /*0x4153aa*/
  return *(_BYTE *)(this + 5) != 0 ? 0 : a5;
}