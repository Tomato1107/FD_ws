// rea decompile_all
// name: sub_40E930
// address: 0x40e930
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40E930(_DWORD *this, _BYTE *a2, unsigned __int16 a3, char a4, char a5, char a6, int a7)
{
  int v7; // eax
  int v8; // edx
  __int16 v9; // ax

  *a2 = a4; /*0x40e93e*/
  a2[1] = ~a4; /*0x40e942*/
  a2[2] = a6; /*0x40e94a*/
  v7 = 0; /*0x40e94d*/
  v8 = a3 << 6; /*0x40e951*/
  do /*0x40e9ae*/
  {
    a2[v7 + 3] = *(_BYTE *)(v8 + v7 + *(this + 131) - 62); /*0x40e96e*/
    a2[v7 + 4] = *(_BYTE *)(v8 + v7 + *(this + 131) - 61); /*0x40e980*/
    a2[v7 + 5] = *(_BYTE *)(v8 + v7 + *(this + 131) - 60); /*0x40e992*/
    a2[v7 + 6] = *(_BYTE *)(v8 + v7 + *(this + 131) - 59); /*0x40e9a4*/
    v7 += 4; /*0x40e9a8*/
  }
  while ( v7 < 64 ); /*0x40e9ae*/
  if ( a7 == 1 ) /*0x40e9be*/
    v9 = sub_411C50(a2 + 3, 64); /*0x40e9c4*/
  else
    v9 = sub_411C50(a2, 64); /*0x40e9c7*/
  a2[68] = v9; /*0x40e9d8*/
  a2[67] = HIBYTE(v9); /*0x40e9dc*/
  a2[69] = a5; /*0x40e9df*/
  return 1; /*0x40e9db*/
}