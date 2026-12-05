// rea decompile_all
// name: sub_412A70
// address: 0x412a70
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_412A70(int *a1, int a2)
{
  unsigned __int8 *v2; // eax
  signed int v3; // eax
  signed int v4; // ebx
  char *v5; // ecx
  volatile signed __int32 *v6; // eax
  volatile signed __int32 *v7; // esi
  volatile signed __int32 *v8; // ebp
  unsigned __int8 *v9; // eax
  int v10; // edi
  unsigned __int8 *v11; // eax
  int v12; // esi
  unsigned __int8 *v13; // eax
  void **v14; // eax
  int v15; // eax
  void **v16; // eax
  int v17; // eax
  void **v18; // eax
  volatile signed __int32 *v19; // eax
  int v20; // ebp
  int v21; // eax
  unsigned __int8 *v22; // edi
  int v23; // ebx
  signed int v24; // esi
  unsigned __int8 *v25; // eax
  void **v26; // eax
  int v27; // eax
  void **v28; // eax
  int v29; // eax
  char *v30; // esi
  volatile signed __int32 **v31; // ecx
  int v32; // edx
  char *v33; // eax
  char *v34; // eax
  unsigned __int8 *v35; // eax
  unsigned __int8 *v36; // eax
  int result; // eax
  unsigned __int8 *Str; // [esp+18h] [ebp-40h] BYREF
  unsigned __int8 *v39; // [esp+1Ch] [ebp-3Ch] BYREF
  unsigned __int8 *v40; // [esp+20h] [ebp-38h] BYREF
  void *Source; // [esp+24h] [ebp-34h] BYREF
  void *v42; // [esp+28h] [ebp-30h] BYREF
  int v43; // [esp+2Ch] [ebp-2Ch] BYREF
  int v44; // [esp+30h] [ebp-28h] BYREF
  int v45; // [esp+34h] [ebp-24h] BYREF
  int v46[2]; // [esp+38h] [ebp-20h] BYREF
  int v47; // [esp+40h] [ebp-18h]
  int v48; // [esp+54h] [ebp-4h]

  v48 = 0; /*0x412a9b*/
  sub_42ADEF(v46); /*0x412aa3*/
  LOBYTE(v48) = 1; /*0x412ab0*/
  Str = (unsigned __int8 *)(sub_4020F0((volatile signed __int32 *)(a2 - 16)) + 4); /*0x412ac0*/
  LOBYTE(v48) = 2; /*0x412acd*/
  sub_404510((volatile signed __int32 **)&v39, (char *)&byte_453BDA); /*0x412ad2*/
  LOBYTE(v48) = 3; /*0x412add*/
  sub_412630((int *)&Str, 34); /*0x412ae2*/
  while ( *((int *)Str - 3) > 0 ) /*0x412af4*/
  {
    v2 = _mbschr(Str, 0x2Cu); /*0x412b01*/
    if ( !v2 ) /*0x412b0b*/
      break; /*0x412b0b*/
    v3 = v2 - Str; /*0x412b11*/
    v4 = v3; /*0x412b15*/
    if ( v3 == -1 ) /*0x412b1a*/
      break; /*0x412b1a*/
    v5 = (char *)*sub_412770((void **)&Str, (void **)&v40, v3); /*0x412b2f*/
    v6 = (volatile signed __int32 *)(v5 - 16); /*0x412b35*/
    v7 = (volatile signed __int32 *)(v39 - 16); /*0x412b38*/
    LOBYTE(v48) = 4; /*0x412b3b*/
    if ( v5 - 16 != (char *)(v39 - 16) ) /*0x412b42*/
    {
      if ( *((int *)v7 + 3) >= 0 && *v6 == *v7 ) /*0x412b51*/
      {
        v8 = sub_4020F0(v6); /*0x412b59*/
        if ( _InterlockedDecrement(v7 + 3) <= 0 ) /*0x412b68*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v7 + 4))(v7); /*0x412b72*/
        v39 = (unsigned __int8 *)(v8 + 4); /*0x412b77*/
      }
      else
      {
        sub_402EF0((volatile signed __int32 **)&v39, v5, *((_DWORD *)v5 - 3)); /*0x412b86*/
      }
    }
    v9 = v40 - 16; /*0x412b8f*/
    LOBYTE(v48) = 3; /*0x412b92*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v40 - 1) <= 0 ) /*0x412ba4*/
      (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v9 + 4))(v9); /*0x412bae*/
    if ( *((int *)v39 - 3) > 0 ) /*0x412bb8*/
    {
      v11 = _mbschr(v39, 0x7Bu); /*0x412bc2*/
      if ( v11 ) /*0x412bcc*/
        v10 = v11 - v39; /*0x412bd7*/
      else
        v10 = -1; /*0x412bce*/
    }
    else
    {
      v10 = -1; /*0x412bba*/
    }
    if ( *((int *)Str - 3) > 0 ) /*0x412be1*/
    {
      v13 = _mbschr(Str, 0x7Du); /*0x412beb*/
      if ( v13 ) /*0x412bf5*/
        v12 = v13 - Str; /*0x412c00*/
      else
        v12 = -1; /*0x412bf7*/
    }
    else
    {
      v12 = -1; /*0x412be3*/
    }
    if ( v10 == -1 || v12 == -1 || !v10 ) /*0x412c0e*/
    {
      sub_412630((int *)&v39, 123); /*0x412c8a*/
      v18 = sub_4126F0((int *)&Str, (void **)&v45, *((_DWORD *)Str - 3) - v4 - 1); /*0x412ca3*/
      LOBYTE(v48) = 7; /*0x412cad*/
      sub_4033C0((volatile signed __int32 **)&Str, (char **)v18); /*0x412cb2*/
      v17 = v45; /*0x412cb7*/
    }
    else
    {
      v14 = sub_412770((void **)&Str, (void **)&v43, v12 + 1); /*0x412c1d*/
      LOBYTE(v48) = 5; /*0x412c27*/
      sub_4033C0((volatile signed __int32 **)&v39, (char **)v14); /*0x412c2c*/
      v15 = v43 - 16; /*0x412c35*/
      LOBYTE(v48) = 3; /*0x412c38*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v43 - 16 + 12)) <= 0 ) /*0x412c4a*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v15 + 4))(v15); /*0x412c54*/
      v16 = sub_4126F0((int *)&Str, (void **)&v44, *((_DWORD *)Str - 3) - v12 - 1); /*0x412c6a*/
      LOBYTE(v48) = 6; /*0x412c74*/
      sub_4033C0((volatile signed __int32 **)&Str, (char **)v16); /*0x412c79*/
      v17 = v44; /*0x412c7e*/
    }
    v19 = (volatile signed __int32 *)(v17 - 16); /*0x412cbb*/
    LOBYTE(v48) = 3; /*0x412cc4*/
    if ( _InterlockedDecrement(v19 + 3) <= 0 ) /*0x412cd0*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v19 + 4))(v19); /*0x412cda*/
    sub_42B0C5((CStringArray *)v46, v47, (int)&v39); /*0x412cea*/
  }
  sub_412630((int *)&Str, 125); /*0x412cfa*/
  if ( _mbscmp(Str, (const unsigned __int8 *)&byte_453BDA) ) /*0x412d09*/
    sub_42B0C5((CStringArray *)v46, v47, (int)&Str); /*0x412d28*/
  v20 = v47; /*0x412d2d*/
  v43 = v47; /*0x412d31*/
  v21 = sub_4200D6(); /*0x412d35*/
  if ( !v21 ) /*0x412d43*/
    sub_4010C0(-2147467259); /*0x412d4a*/
  v22 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v21 + 12))(v21) + 16); /*0x412d58*/
  v40 = v22; /*0x412d5b*/
  LOBYTE(v48) = 8; /*0x412d68*/
  sub_404510((volatile signed __int32 **)&v42, (char *)&byte_453BDA); /*0x412d6d*/
  LOBYTE(v48) = 9; /*0x412d7b*/
  sub_404510((volatile signed __int32 **)&Source, (char *)&byte_453BDA); /*0x412d80*/
  v23 = 0; /*0x412d85*/
  for ( LOBYTE(v48) = 10; v23 < v20; ++v23 ) /*0x412d8e*/
  {
    if ( v23 < 0 || v23 >= v47 ) /*0x412da0*/
      AfxThrowInvalidArgException(); /*0x412fae*/
    sub_4033C0((volatile signed __int32 **)&v40, (char **)(v46[1] + 4 * v23)); /*0x412db2*/
    v22 = v40; /*0x412db7*/
    if ( *((int *)v40 - 3) > 0 ) /*0x412dbf*/
    {
      v25 = _mbschr(v40, 0x3Au); /*0x412dc9*/
      if ( v25 ) /*0x412dd3*/
        v24 = v25 - v22; /*0x412ddc*/
      else
        v24 = -1; /*0x412dd5*/
    }
    else
    {
      v24 = -1; /*0x412dc1*/
    }
    v26 = sub_412770((void **)&v40, (void **)&v45, v24); /*0x412de8*/
    LOBYTE(v48) = 11; /*0x412df2*/
    sub_4033C0((volatile signed __int32 **)&v42, (char **)v26); /*0x412df7*/
    v27 = v45 - 16; /*0x412e00*/
    LOBYTE(v48) = 10; /*0x412e03*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v45 - 16 + 12)) <= 0 ) /*0x412e15*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v27 + 4))(v27); /*0x412e1f*/
    v28 = sub_4126F0((int *)&v40, (void **)&v44, *((_DWORD *)v22 - 3) - v24 - 1); /*0x412e31*/
    LOBYTE(v48) = 12; /*0x412e3b*/
    sub_4033C0((volatile signed __int32 **)&Source, (char **)v28); /*0x412e40*/
    v29 = v44 - 16; /*0x412e49*/
    LOBYTE(v48) = 10; /*0x412e4c*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v44 - 16 + 12)) <= 0 ) /*0x412e5e*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v29 + 4))(v29); /*0x412e68*/
    v30 = (char *)Source; /*0x412e6e*/
    v31 = (volatile signed __int32 **)sub_408A20(a1, (char *)v42); /*0x412e7c*/
    if ( v30 ) /*0x412e80*/
    {
      v32 = strlen(v30); /*0x412e88*/
      v20 = v43; /*0x412e99*/
    }
    else
    {
      v32 = 0; /*0x412e82*/
    }
    sub_402EF0(v31, v30, v32); /*0x412e9f*/
  }
  v33 = (char *)Source - 16; /*0x412eb1*/
  LOBYTE(v48) = 9; /*0x412eb4*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Source - 1) <= 0 ) /*0x412ec6*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v33 + 4))(v33); /*0x412ed0*/
  v34 = (char *)v42 - 16; /*0x412ed6*/
  LOBYTE(v48) = 8; /*0x412ed9*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v42 - 1) <= 0 ) /*0x412eeb*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v34 + 4))(v34); /*0x412ef5*/
  LOBYTE(v48) = 3; /*0x412efa*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v22 - 1) <= 0 ) /*0x412f0c*/
    (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v22 - 4) + 4))(*((_DWORD *)v22 - 4), v22 - 16); /*0x412f16*/
  v35 = v39 - 16; /*0x412f1c*/
  LOBYTE(v48) = 2; /*0x412f1f*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v39 - 1) <= 0 ) /*0x412f31*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v35 + 4))(v35); /*0x412f3b*/
  v36 = Str - 16; /*0x412f41*/
  LOBYTE(v48) = 1; /*0x412f44*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str - 1) <= 0 ) /*0x412f56*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v36 + 4))(v36); /*0x412f60*/
  LOBYTE(v48) = 0; /*0x412f66*/
  CStringArray::~CStringArray((CStringArray *)v46); /*0x412f6b*/
  result = a2 - 16; /*0x412f74*/
  v48 = -1; /*0x412f77*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a2 - 16 + 12)) <= 0 ) /*0x412f8c*/
    return (*(int (__stdcall **)(int))(**(_DWORD **)result + 4))(result); /*0x412f96*/
  return result; /*0x412f98*/
}