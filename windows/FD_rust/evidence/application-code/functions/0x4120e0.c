// rea decompile_all
// name: sub_4120E0
// address: 0x4120e0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __stdcall sub_4120E0(CArchive *a1, char *Source, unsigned int a3)
{
  unsigned int v3; // ebx
  char *v4; // ebp
  int v5; // edi
  int v6; // edi

  v3 = a3; /*0x4120e1*/
  v4 = Source; /*0x4120e6*/
  if ( a3 && !Source ) /*0x4120f0*/
    AfxThrowInvalidArgException(); /*0x4120f2*/
  if ( (*((_BYTE *)a1 + 24) & 1) != 0 ) /*0x412105*/
  {
    if ( a3 ) /*0x412144*/
    {
      do /*0x412173*/
      {
        v6 = v3; /*0x412146*/
        if ( v3 >= 0x5555555 ) /*0x41214e*/
          v6 = 89478485; /*0x412150*/
        if ( CArchive::Read(a1, v4, 24 * v6) != 24 * v6 ) /*0x41216b*/
          sub_429B66(3, 0); /*0x412180*/
        v3 -= v6; /*0x41216d*/
        v4 += 24 * v6; /*0x41216f*/
      }
      while ( v3 ); /*0x412173*/
    }
  }
  else if ( a3 ) /*0x412109*/
  {
    do /*0x412139*/
    {
      v5 = v3; /*0x412110*/
      if ( v3 >= 0x5555555 ) /*0x412118*/
        v5 = 89478485; /*0x41211a*/
      CArchive::Write(a1, v4, 24 * v5); /*0x41212e*/
      v3 -= v5; /*0x412133*/
      v4 += 24 * v5; /*0x412135*/
    }
    while ( v3 ); /*0x412139*/
  }
}