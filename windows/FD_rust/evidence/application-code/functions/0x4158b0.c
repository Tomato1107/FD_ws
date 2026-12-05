// rea decompile_all
// name: sub_4158B0
// address: 0x4158b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 **__thiscall sub_4158B0(volatile signed __int32 **this, char *Source)
{
  int v3; // eax
  int v4; // eax

  v3 = sub_4200D6(); /*0x4158d9*/
  if ( !v3 ) /*0x4158e7*/
    sub_4010C0(-2147467259); /*0x4158ee*/
  *this = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x4158ff*/
  if ( Source ) /*0x41590f*/
    v4 = strlen(Source); /*0x415917*/
  else
    v4 = 0; /*0x415911*/
  sub_402EF0(this, Source, v4); /*0x41592d*/
  return this; /*0x415934*/
}