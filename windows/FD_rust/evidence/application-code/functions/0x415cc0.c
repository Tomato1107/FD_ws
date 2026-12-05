// rea decompile_all
// name: sub_415CC0
// address: 0x415cc0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415CC0(void *this)
{
  char v2; // bl
  char v3; // al
  char v5; // [esp+Bh] [ebp-1h] BYREF

  v2 = 0; /*0x415cd3*/
  if ( !(*(int (__thiscall **)(void *, char *, int))(*(_DWORD *)this + 8))(this, &v5, 1) ) /*0x415cd5*/
    return 0; /*0x415d04*/
  while ( 1 ) /*0x415ce4*/
  {
    v3 = v2; /*0x415ce4*/
    v2 = v5; /*0x415ce6*/
    if ( v3 == -1 && v5 == -1 ) /*0x415cee*/
      break; /*0x415cee*/
    if ( !(*(int (__thiscall **)(void *, char *, int))(*(_DWORD *)this + 8))(this, &v5, 1) ) /*0x415cfe*/
      return 0; /*0x415d02*/
  }
  return 1; /*0x415d04*/
}