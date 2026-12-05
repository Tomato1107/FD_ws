// rea decompile_all
// name: sub_408950
// address: 0x408950
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_408950(int this, char *Source)
{
  struct CPlex *v3; // eax
  int v4; // ecx
  bool v5; // sf
  int v6; // ecx
  int v7; // eax
  _DWORD *v8; // edi
  int v9; // ecx
  int v10; // ecx

  if ( !*(_DWORD *)(this + 16) ) /*0x408977*/
  {
    v3 = CPlex::Create((struct CPlex **)(this + 20), *(_DWORD *)(this + 24), 0x10u); /*0x408987*/
    v4 = *(_DWORD *)(this + 24); /*0x40898c*/
    v5 = v4 - 1 < 0; /*0x408994*/
    v6 = v4 - 1; /*0x408994*/
    v7 = (int)v3 + 16 * *(_DWORD *)(this + 24) - 12; /*0x408997*/
    if ( !v5 ) /*0x40899b*/
    {
      do /*0x4089af*/
      {
        *(_DWORD *)(v7 + 8) = *(_DWORD *)(this + 16); /*0x4089a3*/
        *(_DWORD *)(this + 16) = v7; /*0x4089a6*/
        --v6; /*0x4089a9*/
        v7 -= 16; /*0x4089aa*/
      }
      while ( v6 >= 0 ); /*0x4089af*/
    }
  }
  v8 = *(_DWORD **)(this + 16); /*0x4089b1*/
  if ( !v8 ) /*0x4089bd*/
    AfxThrowInvalidArgException(); /*0x4089bf*/
  v9 = v8[2]; /*0x4089c4*/
  *v8 = 0; /*0x4089c9*/
  v8[1] = 0; /*0x4089cb*/
  v8[3] = 0; /*0x4089ce*/
  v8[2] = v9; /*0x4089d1*/
  v10 = *(_DWORD *)(*(_DWORD *)(this + 16) + 8); /*0x4089d7*/
  ++*(_DWORD *)(this + 12); /*0x4089da*/
  *(_DWORD *)(this + 16) = v10; /*0x4089e1*/
  sub_4088D0((int)v8, Source); /*0x4089f7*/
  return v8; /*0x4089fe*/
}