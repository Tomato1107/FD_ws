// rea decompile_all
// name: sub_4134A0
// address: 0x4134a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_4134A0(int this, int a2, int a3)
{
  struct CPlex *v4; // eax
  int v5; // ecx
  int v6; // edx
  bool v7; // sf
  int v8; // ecx
  _DWORD *v9; // eax
  _DWORD *result; // eax

  if ( !*(_DWORD *)(this + 16) ) /*0x4134a3*/
  {
    v4 = CPlex::Create((struct CPlex **)(this + 20), *(_DWORD *)(this + 24), 0xCu); /*0x4134b3*/
    v5 = *(_DWORD *)(this + 24); /*0x4134b8*/
    v6 = 3 * v5; /*0x4134be*/
    v7 = v5 - 1 < 0; /*0x4134c1*/
    v8 = v5 - 1; /*0x4134c1*/
    v9 = (_DWORD *)((char *)v4 + 4 * v6 - 8); /*0x4134c4*/
    if ( !v7 ) /*0x4134c8*/
    {
      do /*0x4134de*/
      {
        *v9 = *(_DWORD *)(this + 16); /*0x4134d3*/
        *(_DWORD *)(this + 16) = v9; /*0x4134d5*/
        --v8; /*0x4134d8*/
        v9 -= 3; /*0x4134d9*/
      }
      while ( v8 >= 0 ); /*0x4134de*/
    }
  }
  result = *(_DWORD **)(this + 16); /*0x4134e0*/
  if ( !result ) /*0x4134e5*/
    AfxThrowInvalidArgException(); /*0x4134e7*/
  *(_DWORD *)(this + 16) = *result; /*0x4134f2*/
  result[1] = a2; /*0x4134f9*/
  *result = a3; /*0x4134fc*/
  ++*(_DWORD *)(this + 12); /*0x4134fe*/
  return result; /*0x413501*/
}