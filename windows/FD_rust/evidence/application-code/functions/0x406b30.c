// rea decompile_all
// name: sub_406B30
// address: 0x406b30
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int *__cdecl sub_406B30(int *a1, void **a2, void **a3)
{
  int v3; // ecx
  int v4; // eax
  int v5; // eax

  v3 = *((_DWORD *)*a2 - 4); /*0x406b61*/
  if ( !v3 || (v4 = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 16))(v3)) == 0 ) /*0x406b79*/
  {
    v5 = sub_4200D6(); /*0x406b7b*/
    v4 = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 16))(v5); /*0x406b87*/
  }
  if ( !v4 ) /*0x406b92*/
    sub_4010C0(-2147467259); /*0x406b99*/
  *a1 = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x406bae*/
  sub_406800(a1, *a2, *((_DWORD *)*a2 - 3), *a3, *((_DWORD *)*a3 - 3)); /*0x406bd3*/
  return a1; /*0x406bdd*/
}