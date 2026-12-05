// rea decompile_all
// name: sub_416B30
// address: 0x416b30
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned int __thiscall sub_416B30(_BYTE *this, unsigned __int8 *Str)
{
  unsigned int v2; // ebp
  const char *v3; // ecx
  unsigned __int8 *v4; // eax
  signed int v5; // eax
  signed int v6; // edi
  char *v7; // esi
  bool v8; // cc
  char v9; // al
  char v10; // al
  unsigned __int8 *v11; // eax
  char *String; // [esp+14h] [ebp-14h] BYREF
  _BYTE *v14; // [esp+18h] [ebp-10h]
  int v15; // [esp+24h] [ebp-4h]

  v14 = this; /*0x416b57*/
  v15 = 0; /*0x416b5d*/
  v2 = 0; /*0x416b61*/
  while ( 1 ) /*0x416b63*/
  {
    v3 = (const char *)Str; /*0x416b63*/
    if ( *((int *)Str - 3) < 0 ) /*0x416b6a*/
      break; /*0x416b6a*/
    v4 = _mbsstr(Str, &Substr); /*0x416b76*/
    v3 = (const char *)Str; /*0x416b7b*/
    if ( !v4 ) /*0x416b84*/
      break; /*0x416b84*/
    v5 = v4 - Str; /*0x416b8a*/
    v6 = v5; /*0x416b8c*/
    if ( v5 == -1 ) /*0x416b91*/
      break; /*0x416b91*/
    sub_412770((void **)&Str, (void **)&String, v5); /*0x416b9d*/
    v7 = String; /*0x416ba2*/
    v8 = *((_DWORD *)String - 1) <= 1; /*0x416ba6*/
    LOBYTE(v15) = 1; /*0x416baa*/
    if ( !v8 ) /*0x416baf*/
    {
      sub_401350(&String, *((_DWORD *)String - 3)); /*0x416bb9*/
      v7 = String; /*0x416bbe*/
    }
    v9 = atoi(v7); /*0x416bc3*/
    v14[v2++ + 8] = v9; /*0x416bcc*/
    if ( v2 >= 4 ) /*0x416bd7*/
    {
      LOBYTE(v15) = 0; /*0x416c3b*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v7 - 1) <= 0 ) /*0x416c4c*/
        (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v7 - 4) + 4))(*((_DWORD *)v7 - 4), v7 - 16); /*0x416c56*/
      goto LABEL_15; /*0x416c56*/
    }
    sub_4164D0(&Str, 0, v6 + 1); /*0x416be0*/
    LOBYTE(v15) = 0; /*0x416be8*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v7 - 1) <= 0 ) /*0x416bf9*/
      (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v7 - 4) + 4))(*((_DWORD *)v7 - 4), v7 - 16); /*0x416c07*/
  }
  if ( *((int *)v3 - 1) > 1 ) /*0x416c12*/
  {
    sub_401350(&Str, *((_DWORD *)v3 - 3)); /*0x416c1c*/
    v3 = (const char *)Str; /*0x416c21*/
  }
  v10 = atoi(v3); /*0x416c26*/
  v14[v2 + 8] = v10; /*0x416c32*/
LABEL_15:
  v11 = Str - 16; /*0x416c58*/
  v15 = -1; /*0x416c62*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str - 1) <= 0 ) /*0x416c77*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v11 + 4))(v11); /*0x416c81*/
  return v2 + 1; /*0x416c85*/
}