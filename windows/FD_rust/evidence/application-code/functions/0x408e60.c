// rea decompile_all
// name: sub_408E60
// address: 0x408e60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408E60(char *this, __int16 a2, char a3, int a4)
{
  int v5; // ebx
  unsigned __int8 v6; // al
  int v7; // edi
  unsigned __int8 v8; // al

  v5 = sub_415480(500); /*0x408e90*/
  v6 = sub_4152D0(*(this + 11924), 133, 128); /*0x408e92*/
  v7 = v6; /*0x408e97*/
  if ( v6 ) /*0x408e9c*/
  {
    v8 = sub_415320(*(this + 11924), a2, a4, a3); /*0x408ebb*/
    v7 = v8; /*0x408ec0*/
    if ( v8 ) /*0x408ec5*/
      v7 = (unsigned __int8)sub_4152D0(*(this + 11924), 133, 1); /*0x408ee1*/
  }
  sub_415480(v5); /*0x408eee*/
  return v7; /*0x408ef5*/
}