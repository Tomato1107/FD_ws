// rea decompile_all
// name: sub_409000
// address: 0x409000
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409000(int this, int a2, unsigned __int8 a3)
{
  int v6; // ebp
  int v7; // [esp+10h] [ebp+4h]

  if ( a2 == 10 && sub_4054C0(*(int **)(this + 200), a3) ) /*0x40901c*/
    return -1; /*0x409027*/
  v7 = 0; /*0x409035*/
  sub_401200(*(_DWORD *)(this + 212)); /*0x40903d*/
  v6 = sub_415480(500); /*0x40906a*/
  if ( !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), 133, 0) /*0x409089*/
    || !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), a2, a3) )
  {
    goto LABEL_11; /*0x409089*/
  }
  if ( a2 == 10 ) /*0x409095*/
  {
    sub_406AE0(*(_DWORD **)(this + 200), *(_DWORD *)(this + 11924), a3); /*0x4090a8*/
    *(_DWORD *)(this + 11924) = a3; /*0x4090ad*/
  }
  else if ( a2 == 11 ) /*0x4090b8*/
  {
    sub_406090(*(CWnd **)(this + 200), (char *)(a3 & 0xF), a3 >> 4, *(_DWORD *)(this + 11944)); /*0x4090d4*/
    v6 = *(_DWORD *)(*(_DWORD *)(*(_DWORD *)(this + 204) + 8) + 1032); /*0x4090e2*/
  }
  if ( !(unsigned __int8)sub_4152D0(*(_BYTE *)(this + 11924), 133, 1) ) /*0x4090fd*/
LABEL_11:
    v7 = -2; /*0x409106*/
  sub_415480(v6); /*0x409118*/
  (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 212) + 20))(*(_DWORD *)(this + 212)); /*0x409128*/
  return v7; /*0x409025*/
}