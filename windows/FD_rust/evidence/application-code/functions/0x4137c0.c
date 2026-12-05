// rea decompile_all
// name: sub_4137C0
// address: 0x4137c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_4137C0(_DWORD *this, CArchive *a2)
{
  CArchive *v2; // edi
  char *j; // esi
  unsigned int i; // esi

  v2 = a2; /*0x4137c3*/
  if ( (*((_BYTE *)a2 + 24) & 1) != 0 ) /*0x4137d0*/
  {
    for ( i = CArchive::ReadCount(a2); i; --i ) /*0x413803*/
    {
      sub_413510(v2, (char *)&a2, 1u); /*0x413819*/
      sub_4135F0(this, &a2); /*0x413825*/
    }
  }
  else
  {
    CArchive::WriteCount(a2, *(this + 3)); /*0x4137d8*/
    for ( j = (char *)*(this + 1); j; j = *(char **)j ) /*0x4137e2*/
      sub_413510(v2, j + 8, 1u); /*0x4137eb*/
  }
}