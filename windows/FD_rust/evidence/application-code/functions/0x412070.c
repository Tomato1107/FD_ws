// rea decompile_all
// name: sub_412070
// address: 0x412070
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_412070(int this, int a2, int a3)
{
  struct CPlex *v4; // eax
  int v5; // ecx
  bool v6; // sf
  int v7; // ecx
  _DWORD *v8; // eax
  _DWORD *result; // eax

  if ( !*(_DWORD *)(this + 16) ) /*0x412073*/
  {
    v4 = CPlex::Create((struct CPlex **)(this + 20), *(_DWORD *)(this + 24), 0x20u); /*0x412083*/
    v5 = *(_DWORD *)(this + 24); /*0x412088*/
    v6 = v5 - 1 < 0; /*0x412093*/
    v7 = v5 - 1; /*0x412093*/
    v8 = (_DWORD *)((char *)v4 + 32 * *(_DWORD *)(this + 24) - 28); /*0x412096*/
    if ( !v6 ) /*0x41209a*/
    {
      do /*0x4120ae*/
      {
        *v8 = *(_DWORD *)(this + 16); /*0x4120a3*/
        *(_DWORD *)(this + 16) = v8; /*0x4120a5*/
        --v7; /*0x4120a8*/
        v8 -= 8; /*0x4120a9*/
      }
      while ( v7 >= 0 ); /*0x4120ae*/
    }
  }
  result = *(_DWORD **)(this + 16); /*0x4120b0*/
  if ( !result ) /*0x4120b5*/
    AfxThrowInvalidArgException(); /*0x4120b7*/
  *(_DWORD *)(this + 16) = *result; /*0x4120c2*/
  result[1] = a2; /*0x4120c9*/
  *result = a3; /*0x4120cc*/
  ++*(_DWORD *)(this + 12); /*0x4120ce*/
  return result; /*0x4120d1*/
}