// rea decompile_all
// name: sub_4020A0
// address: 0x4020a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4020A0(int *this, int a2)
{
  int v3; // eax
  int v4; // ecx
  int v5; // eax
  int v6; // eax
  int v7; // edx
  _DWORD *v8; // eax
  int v9; // esi
  int result; // eax
  int v11; // eax
  int v12; // [esp+0h] [ebp-4h]
  int v13; // [esp+8h] [ebp+4h]

  v7 = a2; /*0x4020a2*/
  v8 = (_DWORD *)(*this - 16); /*0x4020a6*/
  v9 = v8[1]; /*0x4020aa*/
  if ( v9 > a2 ) /*0x4020af*/
    v7 = v8[1]; /*0x4020b1*/
  if ( (int)v8[3] > 1 ) /*0x4020b8*/
    return sub_401350(this, v7); /*0x4020be*/
  result = v8[2]; /*0x4020c3*/
  if ( result < v7 ) /*0x4020c8*/
  {
    if ( result <= 1024 ) /*0x4020cf*/
      v11 = 2 * result; /*0x4020d8*/
    else
      v11 = result + 1024; /*0x4020d1*/
    if ( v11 < v7 ) /*0x4020dc*/
      v11 = v7; /*0x4020de*/
    v13 = v11; /*0x4020e0*/
    v12 = v9; /*0x4013d4*/
    v3 = *this; /*0x4013d7*/
    v4 = *(_DWORD *)(*this - 16); /*0x4013d9*/
    v5 = v3 - 16; /*0x4013dc*/
    if ( *(_DWORD *)(v5 + 8) >= v13 /*0x4013f7*/
      || v13 <= 0
      || (v6 = (*(int (__thiscall **)(int, int, int, int))(*(_DWORD *)v4 + 8))(v4, v5, v13, 1)) == 0 )
    {
      sub_401340(v12); /*0x4013f9*/
    }
    result = v6 + 16; /*0x4013fe*/
    *this = result; /*0x401401*/
  }
  return result; /*0x4020b7*/
}