// rea decompile_all
// name: sub_409140
// address: 0x409140
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409140(int this, __int16 a2, char a3)
{
  int v4; // edi
  int v5; // ebx

  v4 = 0; /*0x40914b*/
  sub_401200(*(_DWORD *)(this + 212)); /*0x40914d*/
  v5 = sub_415480(500); /*0x40917d*/
  if ( !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), 133, 128) /*0x4091be*/
    || !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), a2, a3)
    || !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), 133, 1) )
  {
    v4 = -2; /*0x4091c7*/
  }
  sub_415480(v5); /*0x4091d6*/
  (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 212) + 20))(*(_DWORD *)(this + 212)); /*0x4091e6*/
  return v4; /*0x4091ea*/
}