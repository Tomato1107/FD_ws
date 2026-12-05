// rea decompile_all
// name: sub_4163D0
// address: 0x4163d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4163D0(_BYTE *this, _BYTE *a2)
{
  char v2; // al
  int v4; // edx
  int v5; // eax

  v2 = a2[2]; /*0x4163d5*/
  if ( v2 == -1 ) /*0x4163da*/
  {
    if ( *(this + 12) == a2[3] ) /*0x4163e2*/
    {
      a2[2] = *(this + 15); /*0x4163e7*/
      return 1; /*0x4163f0*/
    }
  }
  else if ( *(this + 12) == a2[3] && *(this + 15) == v2 ) /*0x4163fe*/
  {
    v4 = (unsigned __int8)*(this + 14); /*0x416400*/
    v5 = (unsigned __int8)*(this + 13); /*0x416404*/
    if ( v5 <= v4 ) /*0x41640a*/
    {
      while ( v5 != (unsigned __int8)a2[4] ) /*0x416412*/
      {
        if ( ++v5 > v4 ) /*0x416417*/
          return 0; /*0x416417*/
      }
      return 1; /*0x416412*/
    }
  }
  return 0; /*0x4163ef*/
}