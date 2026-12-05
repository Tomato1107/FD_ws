// rea decompile_all
// name: sub_408170
// address: 0x408170
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408170(_DWORD *this, int a2, int *a3, unsigned int *a4)
{
  unsigned int v5; // eax
  unsigned int *v6; // edi
  int v7; // edx
  int v8; // esi
  int v9; // esi

  v5 = HashKey<char const *>(a2); /*0x408179*/
  v6 = a4; /*0x40817e*/
  *a4 = v5; /*0x408182*/
  v7 = v5 % *(this + 2); /*0x408186*/
  *a3 = v7; /*0x40818d*/
  v8 = *(this + 1); /*0x40818f*/
  if ( !v8 ) /*0x408194*/
    return 0; /*0x408194*/
  v9 = *(_DWORD *)(v8 + 4 * v7); /*0x408196*/
  if ( !v9 ) /*0x40819b*/
    return 0; /*0x4081bd*/
  while ( *(_DWORD *)(v9 + 12) != *v6 || !sub_408130((const unsigned __int8 **)v9, (const unsigned __int8 **)&a2) ) /*0x4081b4*/
  {
    v9 = *(_DWORD *)(v9 + 8); /*0x4081b6*/
    if ( !v9 ) /*0x4081bb*/
      return 0; /*0x4081bb*/
  }
  return v9; /*0x4081bd*/
}