// rea decompile_all
// name: sub_417500
// address: 0x417500
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

BOOL __thiscall sub_417500(int this)
{
  int v2; // eax
  int v3; // esi
  int v5; // eax
  int v6; // eax
  unsigned __int8 *v7; // ebx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  char **v15; // edi
  char **v16; // esi
  BYTE *v17; // ecx
  volatile signed __int32 *v18; // edi
  volatile signed __int32 *v19; // eax
  char **v20; // eax
  volatile signed __int32 *v21; // eax
  BYTE *v22; // ecx
  volatile signed __int32 *v23; // eax
  BYTE *v24; // ecx
  volatile signed __int32 *v25; // eax
  char **v26; // eax
  volatile signed __int32 *v27; // eax
  BYTE *v28; // ecx
  volatile signed __int32 *v29; // eax
  BYTE *v30; // ecx
  const CHAR *v31; // eax
  char *v32; // eax
  unsigned int v33; // esi
  int *v34; // eax
  const CHAR *v35; // ecx
  BOOL v36; // esi
  volatile signed __int32 *v37; // eax
  char *v38; // eax
  volatile signed __int32 *v39; // eax
  volatile signed __int32 *v40; // eax
  volatile signed __int32 *v41; // eax
  unsigned __int8 *v42; // eax
  int v43; // eax
  int v44; // eax
  int v45; // [esp+0h] [ebp-C9C4h] BYREF
  LPCSTR v46; // [esp+4h] [ebp-C9C0h] BYREF
  BYTE *v47[6]; // [esp+8h] [ebp-C9BCh] BYREF
  int v48; // [esp+24h] [ebp-C9A0h] BYREF
  int v49; // [esp+28h] [ebp-C99Ch]
  volatile signed __int32 *v50; // [esp+2Ch] [ebp-C998h] BYREF
  int v51; // [esp+30h] [ebp-C994h] BYREF
  unsigned __int8 *v52; // [esp+34h] [ebp-C990h] BYREF
  unsigned __int8 *Str1; // [esp+38h] [ebp-C98Ch] BYREF
  volatile signed __int32 *v54; // [esp+3Ch] [ebp-C988h] BYREF
  BYTE **v55; // [esp+40h] [ebp-C984h]
  char *v56; // [esp+44h] [ebp-C980h] BYREF
  volatile signed __int32 *v57; // [esp+48h] [ebp-C97Ch] BYREF
  volatile signed __int32 *v58; // [esp+4Ch] [ebp-C978h] BYREF
  int i; // [esp+50h] [ebp-C974h]
  volatile signed __int32 *v60; // [esp+54h] [ebp-C970h] BYREF
  BYTE **v61; // [esp+58h] [ebp-C96Ch]
  LPCSTR *v62; // [esp+5Ch] [ebp-C968h]
  int v63; // [esp+60h] [ebp-C964h] BYREF
  volatile signed __int32 *v64; // [esp+64h] [ebp-C960h] BYREF
  _BYTE v65[16]; // [esp+68h] [ebp-C95Ch] BYREF
  int v66[7]; // [esp+78h] [ebp-C94Ch] BYREF
  int v67[7]; // [esp+94h] [ebp-C930h] BYREF
  CHAR Buffer[260]; // [esp+B0h] [ebp-C914h] BYREF
  _BYTE v69[51200]; // [esp+1B4h] [ebp-C810h] BYREF
  int v70; // [esp+C9C0h] [ebp-4h]

  v2 = sub_4200D6(); /*0x417541*/
  if ( !v2 ) /*0x417551*/
    sub_4010C0(-2147467259); /*0x417558*/
  v3 = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x417566*/
  v48 = v3; /*0x417569*/
  v70 = 0; /*0x41757a*/
  if ( !GetTempPathA(0x104u, Buffer) ) /*0x417581*/
  {
    v70 = -1; /*0x41758e*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v3 - 16 + 12)) <= 0 ) /*0x4175a6*/
      (*(void (__thiscall **)(_DWORD, int))(**(_DWORD **)(v3 - 16) + 4))(*(_DWORD *)(v3 - 16), v3 - 16); /*0x4175b0*/
    return 0; /*0x4175b4*/
  }
  sub_403480(&v48, "%s", Buffer); /*0x4175cb*/
  CFile::CFile((CFile *)v65); /*0x4175d7*/
  LOBYTE(v70) = 1; /*0x4175e4*/
  sub_4033C0((volatile signed __int32 **)(this + 76), (char **)&v48); /*0x4175ec*/
  sub_4033C0((volatile signed __int32 **)(this + 84), (char **)&v48); /*0x4175f9*/
  sub_4033C0((volatile signed __int32 **)(this + 80), (char **)&v48); /*0x417606*/
  sub_4033C0((volatile signed __int32 **)(this + 100), (char **)&v48); /*0x417613*/
  v49 = 0; /*0x417618*/
  v5 = sub_4200D6(); /*0x41761c*/
  if ( !v5 ) /*0x41762a*/
    sub_4010C0(-2147467259); /*0x417631*/
  v51 = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x417642*/
  LOBYTE(v70) = 2; /*0x417646*/
  v6 = sub_4200D6(); /*0x41764e*/
  if ( !v6 ) /*0x41765c*/
    sub_4010C0(-2147467259); /*0x417663*/
  v7 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16); /*0x417671*/
  Str1 = v7; /*0x417674*/
  LOBYTE(v70) = 3; /*0x417678*/
  v8 = sub_4200D6(); /*0x417680*/
  if ( !v8 ) /*0x41768e*/
    sub_4010C0(-2147467259); /*0x417695*/
  v52 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16); /*0x4176a6*/
  LOBYTE(v70) = 4; /*0x4176aa*/
  v9 = sub_4200D6(); /*0x4176b2*/
  if ( !v9 ) /*0x4176c0*/
    sub_4010C0(-2147467259); /*0x4176c7*/
  v54 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16); /*0x4176d8*/
  LOBYTE(v70) = 5; /*0x4176dc*/
  v10 = sub_4200D6(); /*0x4176e4*/
  if ( !v10 ) /*0x4176f2*/
    sub_4010C0(-2147467259); /*0x4176f9*/
  v57 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16); /*0x41770a*/
  LOBYTE(v70) = 6; /*0x41770e*/
  v11 = sub_4200D6(); /*0x417716*/
  if ( !v11 ) /*0x417724*/
    sub_4010C0(-2147467259); /*0x41772b*/
  v58 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16); /*0x41773c*/
  LOBYTE(v70) = 7; /*0x417740*/
  v12 = sub_4200D6(); /*0x417748*/
  if ( !v12 ) /*0x417756*/
    sub_4010C0(-2147467259); /*0x41775d*/
  v56 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v12 + 12))(v12) + 16); /*0x41776e*/
  sub_408030(v67, 10); /*0x41777b*/
  sub_408030(v66, 10); /*0x417786*/
  LOBYTE(v70) = 10; /*0x41778b*/
  v13 = sub_4200D6(); /*0x417793*/
  if ( !v13 ) /*0x4177a1*/
    sub_4010C0(-2147467259); /*0x4177a8*/
  v50 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v13 + 12))(v13) + 16); /*0x4177b9*/
  v14 = 0; /*0x4177bd*/
  LOBYTE(v70) = 11; /*0x4177bf*/
  for ( i = 0; i < 3; ++i ) /*0x4177c7*/
  {
    v47[0] = (BYTE *)&byte_453BDA; /*0x4177cb*/
    if ( v14 ) /*0x4177d2*/
    {
      if ( v14 == 1 ) /*0x417806*/
      {
        v15 = (char **)(this + 84); /*0x41780b*/
        if ( !_mbscmp(*(const unsigned __int8 **)(this + 84), v47[0]) ) /*0x41781e*/
          goto LABEL_44; /*0x41781e*/
        v16 = (char **)(this + 96); /*0x417827*/
        sub_403480(&v51, "http://www.scservo.com:9048/ftgetzuixinwenjian/%s", *(_DWORD *)(this + 96)); /*0x417835*/
      }
      else
      {
        v15 = (char **)(this + 76); /*0x41783a*/
        if ( !_mbscmp(*(const unsigned __int8 **)(this + 76), v47[0]) ) /*0x41784d*/
          goto LABEL_44; /*0x41784d*/
        v16 = (char **)(this + 88); /*0x417856*/
        sub_403480(&v51, "http://www.scservo.com:9048/ftgetzuixinwenjian/%s", *(_DWORD *)(this + 88)); /*0x417864*/
      }
    }
    else
    {
      v15 = (char **)(this + 80); /*0x4177d7*/
      if ( !_mbscmp(*(const unsigned __int8 **)(this + 80), v47[0]) ) /*0x4177ea*/
        goto LABEL_44; /*0x4177ea*/
      v16 = (char **)(this + 92); /*0x4177f3*/
      sub_403480(&v51, "http://www.scservo.com:9048/ftgetzuixinwenjian/%s", *(_DWORD *)(this + 92)); /*0x417801*/
    }
    sub_4033C0((volatile signed __int32 **)&v48, v15); /*0x417871*/
    sub_4033C0(&v50, v16); /*0x41787b*/
    v47[0] = v17; /*0x417884*/
    v18 = (volatile signed __int32 *)(v51 - 16); /*0x417885*/
    v61 = v47; /*0x417888*/
    v19 = sub_4020F0((volatile signed __int32 *)(v51 - 16)); /*0x41788f*/
    v20 = (char **)sub_4127F0(&v60, (DWORD)(v19 + 4)); /*0x4178a5*/
    LOBYTE(v70) = 12; /*0x4178af*/
    sub_4033C0((volatile signed __int32 **)&Str1, v20); /*0x4178b7*/
    v21 = v60 - 4; /*0x4178c0*/
    LOBYTE(v70) = 11; /*0x4178c3*/
    if ( _InterlockedDecrement(v60 - 1) <= 0 ) /*0x4178d8*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v21 + 4))(v21); /*0x4178e2*/
    v7 = Str1; /*0x4178e4*/
    if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x4178ee*/
      goto LABEL_43; /*0x4178ee*/
    v47[0] = v22; /*0x417903*/
    v61 = v47; /*0x417907*/
    v47[0] = (BYTE *)(sub_4020F0((volatile signed __int32 *)v7 - 4) + 4); /*0x417916*/
    v62 = &v46; /*0x41791f*/
    LOBYTE(v70) = 13; /*0x417926*/
    v46 = (LPCSTR)(sub_4020F0((volatile signed __int32 *)(v48 - 16)) + 4); /*0x417936*/
    v55 = (BYTE **)&v45; /*0x41793f*/
    LOBYTE(v70) = 14; /*0x417946*/
    v23 = sub_4020F0(v50 - 4); /*0x41794e*/
    LOBYTE(v70) = 11; /*0x41795d*/
    if ( sub_416FC0((LPCSTR)v23 + 16, (int)v46, (int)v47[0]) != 2 ) /*0x41796d*/
      goto LABEL_44; /*0x41796d*/
    v47[0] = v24; /*0x417973*/
    v55 = v47; /*0x417974*/
    v25 = sub_4020F0(v18); /*0x41797b*/
    v26 = (char **)sub_4127F0(&v64, (DWORD)(v25 + 4)); /*0x417991*/
    LOBYTE(v70) = 15; /*0x41799b*/
    sub_4033C0((volatile signed __int32 **)&Str1, v26); /*0x4179a3*/
    v27 = v64 - 4; /*0x4179ac*/
    LOBYTE(v70) = 11; /*0x4179af*/
    if ( _InterlockedDecrement(v64 - 1) <= 0 ) /*0x4179c4*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v27 + 4))(v27); /*0x4179ce*/
    v7 = Str1; /*0x4179d0*/
    if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x4179da*/
      goto LABEL_43; /*0x4179da*/
    v47[0] = v28; /*0x4179ef*/
    v55 = v47; /*0x4179f3*/
    v29 = sub_4020F0((volatile signed __int32 *)v7 - 4); /*0x4179fa*/
    sub_412A70(v67, (int)(v29 + 4)); /*0x417a13*/
    sub_408340(v67, (int)"data", (volatile signed __int32 **)&v52); /*0x417a29*/
    if ( !_mbscmp(v52, "null") ) /*0x417a38*/
      goto LABEL_43; /*0x417a38*/
    if ( sub_4021A0((const unsigned __int8 **)&v52, (unsigned __int8 *)&byte_453BDA) ) /*0x417a57*/
      goto LABEL_43; /*0x417a57*/
    v47[0] = v30; /*0x417a67*/
    v55 = v47; /*0x417a6e*/
    sub_402E10(v47, &v52); /*0x417a73*/
    sub_412A70(v66, (int)v47[0]); /*0x417a81*/
    sub_408340(v66, (int)"wenjian", &v54); /*0x417a94*/
    sub_408340(v66, (int)"filename", &v57); /*0x417aa7*/
    sub_408340(v66, (int)"createdDate", &v58); /*0x417aba*/
    v31 = (const CHAR *)*((_DWORD *)v54 - 3); /*0x417ac3*/
    v47[0] = v69; /*0x417acd*/
    v46 = v31; /*0x417ace*/
    v32 = (char *)sub_402000(&v54); /*0x417ad3*/
    v33 = sub_412500(v32, (int)v46, (int)v47[0]); /*0x417ae2*/
    v34 = sub_406B30(&v63, (void **)&v48, (void **)&v57); /*0x417af3*/
    LOBYTE(v70) = 16; /*0x417b00*/
    sub_4033C0((volatile signed __int32 **)&v56, (char **)v34); /*0x417b08*/
    LOBYTE(v70) = 11; /*0x417b11*/
    sub_402020(&v63); /*0x417b19*/
    if ( CFile::Open((CFile *)v65, v56, 0x1002u, 0) ) /*0x417b2e*/
    {
      CFile::Write((CFile *)v65, v69, v33); /*0x417b44*/
      CFile::Close((CFile *)v65); /*0x417b4d*/
      memset(v69, 255, sizeof(v69)); /*0x417b64*/
      v55 = v47; /*0x417b72*/
      sub_402E10(v47, &v58); /*0x417b77*/
      v46 = v35; /*0x417b7c*/
      v62 = &v46; /*0x417b83*/
      LOBYTE(v70) = 17; /*0x417b88*/
      sub_402E10(&v46, &v50); /*0x417b90*/
      LOBYTE(v70) = 11; /*0x417b97*/
      sub_4167D0(v46, v47[0]); /*0x417b9f*/
    }
    else
    {
LABEL_43:
      ++v49; /*0x417ba6*/
    }
LABEL_44:
    v14 = i + 1; /*0x417baa*/
  }
  LOBYTE(v70) = 10; /*0x417bc3*/
  v36 = v49 < 3; /*0x417bd1*/
  v37 = v50 - 4; /*0x417bd7*/
  if ( _InterlockedDecrement(v50 - 1) <= 0 ) /*0x417be4*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v37 + 4))(v37); /*0x417bee*/
  LOBYTE(v70) = 9; /*0x417bf4*/
  sub_408380(v66); /*0x417bfc*/
  LOBYTE(v70) = 8; /*0x417c08*/
  sub_408380(v67); /*0x417c10*/
  v38 = v56 - 16; /*0x417c19*/
  LOBYTE(v70) = 7; /*0x417c1c*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v56 - 1) <= 0 ) /*0x417c31*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v38 + 4))(v38); /*0x417c3b*/
  v39 = v58 - 4; /*0x417c41*/
  LOBYTE(v70) = 6; /*0x417c44*/
  if ( _InterlockedDecrement(v58 - 1) <= 0 ) /*0x417c59*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v39 + 4))(v39); /*0x417c63*/
  v40 = v57 - 4; /*0x417c69*/
  LOBYTE(v70) = 5; /*0x417c6c*/
  if ( _InterlockedDecrement(v57 - 1) <= 0 ) /*0x417c81*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v40 + 4))(v40); /*0x417c8b*/
  v41 = v54 - 4; /*0x417c91*/
  LOBYTE(v70) = 4; /*0x417c94*/
  if ( _InterlockedDecrement(v54 - 1) <= 0 ) /*0x417ca9*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v41 + 4))(v41); /*0x417cb3*/
  v42 = v52 - 16; /*0x417cb9*/
  LOBYTE(v70) = 3; /*0x417cbc*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v52 - 1) <= 0 ) /*0x417cd1*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v42 + 4))(v42); /*0x417cdb*/
  LOBYTE(v70) = 2; /*0x417ce0*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v7 - 1) <= 0 ) /*0x417cf5*/
    (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v7 - 4) + 4))(*((_DWORD *)v7 - 4), v7 - 16); /*0x417cff*/
  v43 = v51 - 16; /*0x417d05*/
  LOBYTE(v70) = 1; /*0x417d08*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v51 - 16 + 12)) <= 0 ) /*0x417d1d*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v43 + 4))(v43); /*0x417d27*/
  LOBYTE(v70) = 0; /*0x417d2d*/
  CFile::~CFile((CFile *)v65); /*0x417d35*/
  v44 = v48 - 16; /*0x417d3e*/
  v70 = -1; /*0x417d41*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v48 - 16 + 12)) <= 0 ) /*0x417d59*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v44 + 4))(v44); /*0x417d63*/
  return v36; /*0x417d67*/
}