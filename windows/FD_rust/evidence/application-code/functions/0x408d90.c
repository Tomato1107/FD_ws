// rea decompile_all
// name: sub_408D90
// address: 0x408d90
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_408D90(int this, __int16 a2, char a3, _WORD *a4)
{
  int v5; // ebx
  int v6; // ebp

  *a4 = *(_WORD *)(this + 11924); /*0x408da1*/
  v5 = 0; /*0x408db2*/
  v6 = sub_415480(500); /*0x408dcd*/
  if ( !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), 133, 0) /*0x408e2f*/
    || !(unsigned __int8)sub_415320(*(_BYTE *)(this + 11924), a2, a4, a3)
    || (sub_406090(
          *(CWnd **)(this + 200),
          (char *)(a4[1] & 0xF),
          (unsigned __int16)a4[1] >> 4,
          *(_DWORD *)(this + 11944)),
        !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), 133, 1)) )
  {
    v5 = -2; /*0x408e38*/
  }
  sub_415480(v6); /*0x408e47*/
  return v5; /*0x408e4c*/
}