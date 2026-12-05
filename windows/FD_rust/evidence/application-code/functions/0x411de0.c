// rea decompile_all
// name: sub_411DE0
// address: 0x411de0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_411DE0(_DWORD *this)
{
  _DWORD *v1; // edx
  _DWORD *result; // eax
  int v3; // ecx
  _DWORD *v4; // ecx
  int v5; // edx
  int v6; // edi
  int v7; // ebx
  int v8; // esi
  bool v9; // zf
  _DWORD *v10; // [esp+0h] [ebp-44h]
  char *v11; // [esp+4h] [ebp-40h]
  int v12; // [esp+8h] [ebp-3Ch]
  int v14; // [esp+18h] [ebp-2Ch]
  int v15; // [esp+1Ch] [ebp-28h]
  int v16; // [esp+20h] [ebp-24h]
  int v17; // [esp+24h] [ebp-20h]
  int v18; // [esp+34h] [ebp-10h]
  int v19; // [esp+38h] [ebp-Ch]
  int v20; // [esp+3Ch] [ebp-8h]

  v1 = this; /*0x411dee*/
  result = (_DWORD *)*(this + 32772); /*0x411df0*/
  if ( (int)result > 0 ) /*0x411dfc*/
  {
    v3 = (int)result - 1; /*0x411e05*/
    v11 = (char *)result - 1; /*0x411e09*/
    v10 = result; /*0x411e0d*/
    do /*0x411edb*/
    {
      result = (_DWORD *)v1[32770]; /*0x411e20*/
      if ( v3 > 0 ) /*0x411e28*/
      {
        v12 = v3; /*0x411e2e*/
        do /*0x411ec3*/
        {
          v4 = (_DWORD *)*result; /*0x411e32*/
          v5 = result[3]; /*0x411e3a*/
          v6 = result[2]; /*0x411e3d*/
          v7 = result[4]; /*0x411e40*/
          v18 = result[5]; /*0x411e43*/
          v14 = *(_DWORD *)(*result + 16); /*0x411e4a*/
          v19 = result[6]; /*0x411e51*/
          v15 = *(_DWORD *)(*result + 20); /*0x411e58*/
          v20 = result[7]; /*0x411e5f*/
          v8 = *(_DWORD *)(*result + 12); /*0x411e63*/
          v16 = *(_DWORD *)(*result + 24); /*0x411e68*/
          v17 = *(_DWORD *)(*result + 28); /*0x411e6f*/
          if ( v8 < v5 ) /*0x411e73*/
          {
            result[2] = v4[2]; /*0x411e78*/
            result[3] = v8; /*0x411e7b*/
            result[4] = v14; /*0x411e82*/
            result[5] = v15; /*0x411e89*/
            result[6] = v16; /*0x411e90*/
            result[7] = v17; /*0x411e97*/
            v4[2] = v6; /*0x411e9e*/
            v4[3] = v5; /*0x411ea1*/
            v4[4] = v7; /*0x411ea8*/
            v4[5] = v18; /*0x411eab*/
            v4[6] = v19; /*0x411eb2*/
            v4[7] = v20; /*0x411eb5*/
          }
          v9 = v12-- == 1; /*0x411ebd*/
          result = v4; /*0x411ec1*/
        }
        while ( !v9 ); /*0x411ec3*/
        v1 = this; /*0x411ec9*/
        v3 = (int)v11; /*0x411ecd*/
      }
      --v3; /*0x411ed1*/
      v9 = v10 == (_DWORD *)1; /*0x411ed3*/
      v10 = (_DWORD *)((char *)v10 - 1); /*0x411ed3*/
      v11 = (char *)v3; /*0x411ed7*/
    }
    while ( !v9 ); /*0x411edb*/
  }
  return result; /*0x411ee5*/
}