// rea decompile_all
// name: sub_410B90
// address: 0x410b90
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_410B90(char **this, int ArgList, int a3, int a4)
{
  int v5; // eax
  int v6; // edi
  int *v7; // ecx
  char *v8; // esi
  char *result; // eax
  char *String; // [esp+14h] [ebp-10h] BYREF
  int v11; // [esp+20h] [ebp-4h]

  v5 = sub_4200D6(); /*0x410bb5*/
  if ( !v5 ) /*0x410bc3*/
    sub_4010C0(-2147467259); /*0x410bca*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16); /*0x410bdb*/
  v6 = (int)*(this + ArgList + 173); /*0x410bf4*/
  v11 = 0; /*0x410bfe*/
  sub_403480((int *)&String, *(this + 126), ArgList, a3, v6, (double)(8000000 * a4 / a3) / 1000.0); /*0x410c26*/
  v7 = (int *)(this + 172); /*0x410c2b*/
  v8 = String; /*0x410c31*/
  sub_4032A0(v7, String, *((_DWORD *)String - 3)); /*0x410c3d*/
  result = v8 - 16; /*0x410c42*/
  v11 = -1; /*0x410c45*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v8 - 1) <= 0 ) /*0x410c5a*/
    return (char *)(*(int (__thiscall **)(_DWORD, char *))(**(_DWORD **)result + 4))(*(_DWORD *)result, v8 - 16); /*0x410c64*/
  return result; /*0x410c66*/
}