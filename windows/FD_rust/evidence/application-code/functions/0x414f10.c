// rea decompile_all
// name: sub_414F10
// address: 0x414f10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_414F10(int this)
{
  unsigned __int8 v1; // bl
  int i; // esi
  unsigned int v3; // edx
  __int16 v4; // ax
  __int16 v5; // bp

  v1 = 0; /*0x414f11*/
  for ( i = *(_DWORD *)(this + 80); /*0x414f17*/
        v1 < *(_BYTE *)(this + 8);
        *(_WORD *)(i + 2 * (v3 >> 1)) = v5 & *(_WORD *)(i + 2 * (v3 >> 1)) | v4 )
  {
    v3 = v1; /*0x414f32*/
    v4 = *(unsigned __int8 *)(v1 + this + 9); /*0x414f34*/
    if ( (v1 & 1) != 0 ) /*0x414f3a*/
    {
      v4 <<= 8; /*0x414f3c*/
      v5 = 255; /*0x414f40*/
    }
    else
    {
      v5 = -256; /*0x414f47*/
    }
    ++v1; /*0x414f5b*/
  }
}