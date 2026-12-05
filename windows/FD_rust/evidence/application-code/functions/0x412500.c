// rea decompile_all
// name: sub_412500
// address: 0x412500
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_412500(char *a1, int a2, int a3)
{
  int v3; // esi
  int v4; // ebp
  char v6; // al
  int v7; // ecx
  __int16 v8; // cx
  char v9; // al

  v3 = 0; /*0x412507*/
  v4 = 0; /*0x412509*/
  while ( v4 < a2 ) /*0x41250d*/
  {
    v6 = *a1; /*0x412518*/
    if ( *a1 == 13 || v6 == 10 ) /*0x412520*/
    {
      ++a1; /*0x412585*/
      ++v4; /*0x412586*/
    }
    else
    {
      v7 = (byte_455710[a1[1]] << 12) + (byte_455710[v6] << 18); /*0x41253e*/
      a1 += 2; /*0x412545*/
      *(_BYTE *)(v3 + a3) = BYTE2(v7); /*0x412546*/
      ++v3; /*0x41254b*/
      if ( *a1 != 61 ) /*0x41254e*/
      {
        v8 = (byte_455710[*a1++] << 6) + v7; /*0x41255d*/
        *(_BYTE *)(v3 + a3) = HIBYTE(v8); /*0x412565*/
        ++v3; /*0x41256a*/
        if ( *a1 != 61 ) /*0x41256d*/
        {
          v9 = byte_455710[*a1++]; /*0x412572*/
          *(_BYTE *)(v3 + a3) = v9 + v8; /*0x41257c*/
          ++v3; /*0x41257f*/
        }
      }
      v4 += 4; /*0x412580*/
    }
  }
  return v3; /*0x41258e*/
}