// rea decompile_all
// name: sub_410C80
// address: 0x410c80
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_410C80(_DWORD *this, int ArgList, int a3)
{
  int v4; // eax
  int *v5; // ecx
  char *v6; // esi
  char *result; // eax
  char *v8; // [esp-10h] [ebp-30h]
  int v9; // [esp-4h] [ebp-24h]
  char *String; // [esp+10h] [ebp-10h] BYREF
  int v11; // [esp+1Ch] [ebp-4h]

  v4 = sub_4200D6(); /*0x410ca4*/
  if ( !v4 ) /*0x410cb2*/
    sub_4010C0(-2147467259); /*0x410cb9*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x410cca*/
  v9 = ++*(this + ArgList + 173); /*0x410cee*/
  v8 = (char *)*(this + 126); /*0x410cf5*/
  v11 = 0; /*0x410cfb*/
  sub_403480((int *)&String, v8, ArgList, a3, v9, 0.0); /*0x410d03*/
  v5 = this + 172; /*0x410d08*/
  v6 = String; /*0x410d0e*/
  sub_4032A0(v5, String, *((_DWORD *)String - 3)); /*0x410d1a*/
  result = v6 - 16; /*0x410d1f*/
  v11 = -1; /*0x410d22*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v6 - 1) <= 0 ) /*0x410d37*/
    return (char *)(*(int (__thiscall **)(_DWORD, char *))(**(_DWORD **)result + 4))(*(_DWORD *)result, v6 - 16); /*0x410d41*/
  return result; /*0x410d43*/
}