// rea decompile_all
// name: sub_415EC0
// address: 0x415ec0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415EC0(_BYTE *this, int a2)
{
  char v2; // bl

  v2 = a2; /*0x415ec1*/
  if ( (_BYTE)a2 != 0xFE && *(this + 4) ) /*0x415ecd*/
  {
    if ( !sub_415CC0(this) /*0x415f15*/
      || (*(int (__thiscall **)(_BYTE *, int *, int))(*(_DWORD *)this + 8))(this, &a2, 4) != 4
      || (_BYTE)a2 != v2
      || BYTE1(a2) != 2
      || ~((_BYTE)a2 + BYTE2(a2) + 2) != HIBYTE(a2) )
    {
      return 0; /*0x415ee0*/
    }
    *(this + 6) = BYTE2(a2); /*0x415f17*/
  }
  return 1; /*0x415edc*/
}