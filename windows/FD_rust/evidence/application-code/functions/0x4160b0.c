// rea decompile_all
// name: sub_4160B0
// address: 0x4160b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4160B0(int *this, int a2, char a3, unsigned __int16 a4)
{
  sub_415AC0(this, &a4, (_BYTE *)&a4 + 1, a4); /*0x4160c6*/
  (*(void (__thiscall **)(int *))(*this + 12))(this); /*0x4160d2*/
  sub_415B00(this, a2, a3, &a4, 2u, 3); /*0x4160e9*/
  (*(void (__thiscall **)(int *))(*this + 16))(this); /*0x4160f5*/
  return sub_415EC0(this, a2); /*0x4160ff*/
}