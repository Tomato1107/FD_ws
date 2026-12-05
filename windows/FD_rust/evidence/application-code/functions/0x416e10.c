// rea decompile_all
// name: sub_416E10
// address: 0x416e10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_416E10(unsigned __int8 *Str, volatile signed __int32 **a2)
{
  volatile signed __int32 **v2; // edi
  int v3; // ebp
  unsigned __int8 *v4; // eax
  signed int v5; // eax
  signed int v6; // esi
  void **v7; // eax
  int v8; // eax
  unsigned __int8 *v9; // eax
  int v11; // [esp+10h] [ebp-10h] BYREF
  int v12; // [esp+1Ch] [ebp-4h]

  v2 = a2; /*0x416e34*/
  v12 = 0; /*0x416e38*/
  v3 = 0; /*0x416e40*/
  while ( *((int *)Str - 3) >= 0 ) /*0x416e46*/
  {
    v4 = _mbsstr(Str, &Substr); /*0x416e52*/
    if ( !v4 ) /*0x416e5c*/
      break; /*0x416e5c*/
    v5 = v4 - Str; /*0x416e5e*/
    v6 = v5; /*0x416e62*/
    if ( v5 == -1 ) /*0x416e67*/
      break; /*0x416e67*/
    v7 = sub_412770((void **)&Str, (void **)&v11, v5); /*0x416e73*/
    LOBYTE(v12) = 1; /*0x416e7b*/
    sub_4033C0(v2, (char **)v7); /*0x416e80*/
    v8 = v11 - 16; /*0x416e89*/
    LOBYTE(v12) = 0; /*0x416e8c*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v11 - 16 + 12)) <= 0 ) /*0x416e9e*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v8 + 4))(v8); /*0x416ea8*/
    ++v3; /*0x416eaa*/
    ++v2; /*0x416eab*/
    if ( v3 > 8 ) /*0x416eb1*/
      goto LABEL_10; /*0x416eb1*/
    sub_4164D0(&Str, 0, v6 + 1); /*0x416ebb*/
  }
  sub_4033C0(&a2[v3], (char **)&Str); /*0x416ece*/
LABEL_10:
  v9 = Str - 16; /*0x416ed3*/
  v12 = -1; /*0x416edd*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str - 1) <= 0 ) /*0x416ef2*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v9 + 4))(v9); /*0x416efc*/
  return v3 + 1; /*0x416f00*/
}