// rea decompile_all
// name: sub_415DB0
// address: 0x415db0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415DB0(int this, char a2, char a3, int a4, unsigned __int8 a5)
{
  int v7; // edi
  char v8; // dl
  char v9; // cl
  char v10; // bl
  int v11; // eax
  int v12; // edi
  char v13; // [esp+18h] [ebp-4h] BYREF
  unsigned __int8 v14; // [esp+19h] [ebp-3h]
  char v15; // [esp+1Ah] [ebp-2h]
  char v16; // [esp+1Bh] [ebp-1h] BYREF
  int v17; // [esp+24h] [ebp+8h]

  (*(void (__thiscall **)(int))(*(_DWORD *)this + 12))(this); /*0x415dba*/
  sub_415B00((int *)this, a2, a3, &a5, 1u, 2); /*0x415dd1*/
  (*(void (__thiscall **)(int))(*(_DWORD *)this + 16))(this); /*0x415ddd*/
  if ( !sub_415CC0((void *)this) /*0x415e1c*/
    || (*(int (__thiscall **)(int, char *, int))(*(_DWORD *)this + 8))(this, &v13, 3) != 3
    || v13 != a2
    || v14 != a5 + 2 )
  {
    return 0; /*0x415deb*/
  }
  v7 = (*(int (__thiscall **)(int, int, _DWORD))(*(_DWORD *)this + 8))(this, a4, a5); /*0x415e2e*/
  v17 = v7; /*0x415e35*/
  if ( v7 != a5 || !(*(int (__thiscall **)(int, char *, int))(*(_DWORD *)this + 8))(this, &v16, 1) ) /*0x415e4b*/
    return 0; /*0x415e4b*/
  v8 = v13 + v14 + v15; /*0x415e5b*/
  v9 = 0; /*0x415e5d*/
  v10 = 0; /*0x415e5f*/
  v11 = 0; /*0x415e61*/
  if ( v7 >= 2 ) /*0x415e67*/
  {
    v12 = v7 - 1; /*0x415e69*/
    do /*0x415e80*/
    {
      v9 += *(_BYTE *)(v11 + a4); /*0x415e74*/
      v10 += *(_BYTE *)(v11 + a4 + 1); /*0x415e77*/
      v11 += 2; /*0x415e7b*/
    }
    while ( v11 < v12 ); /*0x415e80*/
    v7 = v17; /*0x415e82*/
  }
  if ( v11 < v7 ) /*0x415e88*/
    v8 += *(_BYTE *)(v11 + a4); /*0x415e8e*/
  if ( ~(v8 + v10 + v9) != v16 ) /*0x415e9c*/
    return 0; /*0x415ea0*/
  *(_BYTE *)(this + 6) = v15; /*0x415eab*/
  return v7; /*0x415dea*/
}