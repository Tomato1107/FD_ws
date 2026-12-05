// rea decompile_all
// name: sub_414E50
// address: 0x414e50
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_414E50(unsigned __int8 *this, unsigned __int8 a2)
{
  unsigned int v2; // edx
  unsigned __int8 *v3; // esi
  int v4; // edi
  int v5; // ecx
  int v6; // eax

  v2 = 0xFFFF; /*0x414e54*/
  if ( a2 ) /*0x414e5b*/
  {
    v3 = this + 6; /*0x414e5f*/
    v4 = a2; /*0x414e62*/
    do /*0x414e8a*/
    {
      v2 ^= *v3; /*0x414e68*/
      v5 = 8; /*0x414e6a*/
      do /*0x414e84*/
      {
        v6 = v2 & 1; /*0x414e72*/
        v2 >>= 1; /*0x414e75*/
        if ( v6 ) /*0x414e79*/
          v2 ^= 0xA001u; /*0x414e7b*/
        --v5; /*0x414e81*/
      }
      while ( v5 ); /*0x414e84*/
      ++v3; /*0x414e86*/
      --v4; /*0x414e87*/
    }
    while ( v4 ); /*0x414e8a*/
  }
  return (v2 << 8) | (v2 >> 8); /*0x414e98*/
}