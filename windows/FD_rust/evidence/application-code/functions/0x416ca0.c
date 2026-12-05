// rea decompile_all
// name: sub_416CA0
// address: 0x416ca0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned int __thiscall sub_416CA0(_WORD *this, unsigned __int8 *Str)
{
  unsigned int v2; // ebp
  _WORD *v3; // ebx
  const char *v4; // ecx
  unsigned __int8 *v5; // eax
  signed int v6; // eax
  signed int v7; // edi
  char *v8; // esi
  bool v9; // cc
  __int16 v10; // ax
  unsigned __int8 *v11; // eax
  char *String; // [esp+14h] [ebp-14h] BYREF
  _WORD *v14; // [esp+18h] [ebp-10h]
  int v15; // [esp+24h] [ebp-4h]

  v14 = this; /*0x416cc7*/
  v2 = 0; /*0x416ccb*/
  v15 = 0; /*0x416ccd*/
  v3 = this + 8; /*0x416cd1*/
  while ( 1 ) /*0x416cd4*/
  {
    v4 = (const char *)Str; /*0x416cd4*/
    if ( *((int *)Str - 3) < 0 ) /*0x416cdc*/
      break; /*0x416cdc*/
    v5 = _mbsstr(Str, &Substr); /*0x416ce8*/
    v4 = (const char *)Str; /*0x416ced*/
    if ( !v5 ) /*0x416cf6*/
      break; /*0x416cf6*/
    v6 = v5 - Str; /*0x416cfc*/
    v7 = v6; /*0x416cfe*/
    if ( v6 == -1 ) /*0x416d03*/
      break; /*0x416d03*/
    sub_412770((void **)&Str, (void **)&String, v6); /*0x416d0f*/
    v8 = String; /*0x416d14*/
    v9 = *((_DWORD *)String - 1) <= 1; /*0x416d18*/
    LOBYTE(v15) = 1; /*0x416d1c*/
    if ( !v9 ) /*0x416d21*/
    {
      sub_401350(&String, *((_DWORD *)String - 3)); /*0x416d2b*/
      v8 = String; /*0x416d30*/
    }
    *v3 = atoi(v8); /*0x416d3a*/
    ++v2; /*0x416d3d*/
    ++v3; /*0x416d41*/
    if ( v2 >= 0x1A ) /*0x416d47*/
    {
      LOBYTE(v15) = 0; /*0x416dae*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v8 - 1) <= 0 ) /*0x416dc0*/
        (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v8 - 4) + 4))(*((_DWORD *)v8 - 4), v8 - 16); /*0x416dca*/
      goto LABEL_15; /*0x416dca*/
    }
    sub_4164D0(&Str, 0, v7 + 1); /*0x416d51*/
    LOBYTE(v15) = 0; /*0x416d59*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v8 - 1) <= 0 ) /*0x416d6b*/
      (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v8 - 4) + 4))(*((_DWORD *)v8 - 4), v8 - 16); /*0x416d79*/
  }
  if ( *((int *)v4 - 1) > 1 ) /*0x416d84*/
  {
    sub_401350(&Str, *((_DWORD *)v4 - 3)); /*0x416d8e*/
    v4 = (const char *)Str; /*0x416d93*/
  }
  v10 = atoi(v4); /*0x416d98*/
  v14[v2 + 8] = v10; /*0x416da4*/
LABEL_15:
  v11 = Str - 16; /*0x416dcc*/
  v15 = -1; /*0x416dd6*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str - 1) <= 0 ) /*0x416deb*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v11 + 4))(v11); /*0x416df5*/
  return v2 + 1; /*0x416df9*/
}