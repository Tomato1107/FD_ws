// rea decompile_all
// name: sub_40EAF0
// address: 0x40eaf0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40EAF0(int this)
{
  _DWORD *v1; // esi
  int v2; // ebp
  int i; // edi
  int v4; // edx
  int v5; // eax
  char v7; // [esp+Fh] [ebp-1h] BYREF

  v1 = *(_DWORD **)(*(_DWORD *)(this + 516) + 8); /*0x40eb02*/
  if ( *(_DWORD *)(this + 580) == 1 ) /*0x40eb06*/
  {
    v2 = sub_415640(500000, 0); /*0x40eb1a*/
    sub_4154D0(1); /*0x40eb1c*/
    sub_415500(0); /*0x40eb25*/
    Sleep(0x64u); /*0x40eb2c*/
    sub_4154D0(0); /*0x40eb36*/
    sub_415500(1); /*0x40eb3f*/
    sub_415480(50); /*0x40eb48*/
    sub_415450(v1); /*0x40eb4f*/
    for ( i = 0; i < 20; ++i ) /*0x40eb54*/
    {
      (*(void (__thiscall **)(_DWORD *, char *, int))(*v1 + 4))(v1, &v7, 1); /*0x40eb64*/
      if ( v7 == 67 ) /*0x40eb6b*/
        break; /*0x40eb6b*/
    }
  }
  else
  {
    v4 = *(_DWORD *)(this + 588); /*0x40eb86*/
    if ( v4 == 1 ) /*0x40eb95*/
    {
      sub_415D50(254); /*0x40eb9c*/
      v5 = sub_415640(v1[260], 0); /*0x40ebaa*/
    }
    else
    {
      if ( v4 == 2 ) /*0x40ebaf*/
        sub_4152B0(*(_BYTE *)(this + 568)); /*0x40ebbf*/
      else
        sub_415D20(*(unsigned __int8 *)(this + 568)); /*0x40ebce*/
      Sleep(0xFu); /*0x40ebd5*/
      v5 = sub_415640(500000, 0); /*0x40ebe0*/
    }
    v2 = v5; /*0x40ebe7*/
    Sleep(0x64u); /*0x40ebe9*/
  }
  sub_415480(500); /*0x40ebf2*/
  return v2; /*0x40eb7f*/
}