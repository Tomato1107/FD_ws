// rea decompile_all
// name: sub_414CF0
// address: 0x414cf0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_414CF0(int this)
{
  int v2; // eax
  int v3; // eax

  v2 = sub_4200D6(); /*0x414d19*/
  if ( !v2 ) /*0x414d27*/
    sub_4010C0(-2147467259); /*0x414d2e*/
  *(_DWORD *)(this + 168) = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x414d3f*/
  v3 = sub_4200D6(); /*0x414d53*/
  if ( !v3 ) /*0x414d61*/
    sub_4010C0(-2147467259); /*0x414d68*/
  *(_DWORD *)(this + 172) = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x414d79*/
  *(_DWORD *)(this + 160) = 0; /*0x414d89*/
  *(_DWORD *)(this + 164) = 0; /*0x414d93*/
  sub_402EF0((volatile signed __int32 **)(this + 172), (char *)&byte_453BDA, 0); /*0x414d9d*/
  return this; /*0x414da4*/
}