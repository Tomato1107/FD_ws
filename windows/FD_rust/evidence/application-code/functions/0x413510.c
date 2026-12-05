// rea decompile_all
// name: sub_413510
// address: 0x413510
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __stdcall sub_413510(CArchive *a1, char *Source, unsigned int a3)
{
  char *v3; // ebp
  unsigned int v4; // edi
  int v5; // ebx
  int v6; // ebx

  v3 = Source; /*0x413511*/
  v4 = a3; /*0x413516*/
  if ( a3 && !Source ) /*0x413520*/
    AfxThrowInvalidArgException(); /*0x413522*/
  if ( (*((_BYTE *)a1 + 24) & 1) != 0 ) /*0x413535*/
  {
    if ( a3 ) /*0x41356e*/
    {
      do /*0x413597*/
      {
        v6 = v4; /*0x413570*/
        if ( v4 >= 0x3FFFFFFF ) /*0x413578*/
          v6 = 0x3FFFFFFF; /*0x41357a*/
        if ( CArchive::Read(a1, v3, 2 * v6) != 2 * v6 ) /*0x41358f*/
          sub_429B66(3, 0); /*0x4135a4*/
        v4 -= v6; /*0x413591*/
        v3 += 2 * v6; /*0x413593*/
      }
      while ( v4 ); /*0x413597*/
    }
  }
  else if ( a3 ) /*0x413539*/
  {
    do /*0x413563*/
    {
      v5 = v4; /*0x413540*/
      if ( v4 >= 0x3FFFFFFF ) /*0x413548*/
        v5 = 0x3FFFFFFF; /*0x41354a*/
      CArchive::Write(a1, v3, 2 * v5); /*0x413558*/
      v4 -= v5; /*0x41355d*/
      v3 += 2 * v5; /*0x41355f*/
    }
    while ( v4 ); /*0x413563*/
  }
}