// rea decompile_all
// name: sub_406C60
// address: 0x406c60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __cdecl sub_406C60(CWnd *a1)
{
  int v2; // eax
  int v3; // ebp
  char *v4; // esi
  int v5; // ebx
  int v6; // eax
  int v7; // eax
  bool v8; // zf
  int v9; // eax
  char *v10; // eax
  volatile signed __int32 *v11; // eax
  char **v12; // eax
  int *v13; // ecx
  int v14; // edx
  char *v15; // ecx
  int v16; // eax
  volatile signed __int32 *v17; // eax
  char *v18; // ecx
  unsigned int v19; // eax
  volatile signed __int32 *v20; // eax
  volatile signed __int32 *v21; // eax
  char **v22; // eax
  int v23; // eax
  volatile signed __int32 *v24; // eax
  unsigned __int8 *v25; // eax
  bool v26; // cc
  unsigned __int8 v27; // al
  int *v28; // ecx
  char **v29; // edx
  int v30; // eax
  char v31; // al
  char v32; // dl
  int v33; // eax
  volatile signed __int32 *v34; // eax
  volatile signed __int32 *v35; // eax
  int v36; // eax
  char *v37; // ecx
  volatile signed __int32 *v38; // eax
  int v39; // esi
  int v40; // ecx
  int v41; // esi
  int (__thiscall ***v42)(_DWORD, _DWORD, int); // eax
  int v43; // ebx
  int v44; // eax
  volatile signed __int32 *v46; // [esp-8h] [ebp-60h]
  char *v47[6]; // [esp-4h] [ebp-5Ch] BYREF
  unsigned __int8 *Str1; // [esp+14h] [ebp-44h] BYREF
  char **v49; // [esp+18h] [ebp-40h]
  char ArgList[4]; // [esp+1Ch] [ebp-3Ch]
  int v51; // [esp+20h] [ebp-38h] BYREF
  _DWORD v52[2]; // [esp+24h] [ebp-34h] BYREF
  _DWORD v53[2]; // [esp+2Ch] [ebp-2Ch] BYREF
  int v54; // [esp+34h] [ebp-24h]
  CWnd *DlgItem; // [esp+38h] [ebp-20h]
  _WORD v56[8]; // [esp+3Ch] [ebp-1Ch] BYREF
  int v57; // [esp+54h] [ebp-4h]
  char *v58; // [esp+5Ch] [ebp+4h]

  v2 = *((_DWORD *)a1 + 59); /*0x406c91*/
  v3 = *((_DWORD *)a1 + 58); /*0x406c97*/
  v53[1] = *((_DWORD *)a1 + 60); /*0x406c9d*/
  v52[1] = v2; /*0x406ca8*/
  v4 = (char *)a1 + 248; /*0x406cac*/
  DlgItem = CWnd::GetDlgItem(a1, 1176); /*0x406cb7*/
  v58 = 0; /*0x406cbd*/
  v5 = 253; /*0x406cc1*/
  *(_DWORD *)ArgList = 0; /*0x406cc6*/
  while ( 1 ) /*0x406cd0*/
  {
    v6 = sub_4200D6(); /*0x406cd0*/
    if ( !v6 ) /*0x406cde*/
      sub_4010C0(-2147467259); /*0x40707d*/
    v7 = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x406ced*/
    v51 = v7; /*0x406cf0*/
    v8 = *((_DWORD *)a1 + 891) == 0; /*0x406cf4*/
    v57 = 0; /*0x406cfb*/
    if ( v8 || !*((_DWORD *)a1 + 890) ) /*0x406d09*/
      break; /*0x406d09*/
    v9 = *((_DWORD *)a1 + 898) - 16; /*0x406d22*/
    if ( *(int *)(v9 + 12) > 1 ) /*0x406d29*/
      sub_401350((_DWORD *)a1 + 898, *(_DWORD *)(v9 + 4)); /*0x406d2f*/
    v10 = (char *)*((_DWORD *)a1 + 898); /*0x406d38*/
    v47[0] = *(char **)ArgList; /*0x406d3e*/
    sub_403480(&v51, v10); /*0x406d45*/
    v49 = v47; /*0x406d58*/
    v54 = v51 - 16; /*0x406d5d*/
    v11 = sub_4020F0((volatile signed __int32 *)(v51 - 16)); /*0x406d61*/
    *v49 = (char *)(v11 + 4); /*0x406d6d*/
    sub_406200(a1, v47[0]); /*0x406d74*/
    sub_401200(*((_DWORD *)a1 + 61)); /*0x406d7f*/
    v12 = (char **)sub_415DB0(v5, 0, v4, 9); /*0x406d8e*/
    v13 = (int *)*((_DWORD *)a1 + 61); /*0x406d93*/
    v14 = *v13; /*0x406d99*/
    v49 = v12; /*0x406d9b*/
    (*(void (__thiscall **)(int *))(v14 + 20))(v13); /*0x406da2*/
    if ( v49 == (char **)9 ) /*0x406da9*/
    {
      v16 = *(_DWORD *)(v3 + 88); /*0x406daf*/
      v47[0] = v15; /*0x406db2*/
      v49 = v47; /*0x406dba*/
      v17 = sub_4020F0((volatile signed __int32 *)(v16 - 16)); /*0x406dbf*/
      *v49 = (char *)(v17 + 4); /*0x406dcb*/
      sub_406BF0((volatile signed __int32 **)v3, (int)v47[0]); /*0x406dd2*/
      sub_418600(&Str1, v4); /*0x406ddf*/
      LOBYTE(v57) = 1; /*0x406dee*/
      if ( _mbscmp(Str1, "Unknown") ) /*0x406df3*/
      {
        v18 = v58; /*0x406e04*/
        *((_DWORD *)a1 + (_DWORD)v58 + 634) = 0; /*0x406e08*/
      }
      else
      {
        v19 = *(_DWORD *)v4; /*0x406e18*/
        *(_DWORD *)v4 = -1; /*0x406e1d*/
        *((_DWORD *)v4 + 1) = -1; /*0x406e1f*/
        v4[3] = v19; /*0x406e26*/
        v4[5] = HIBYTE(v19); /*0x406e32*/
        v47[0] = (char *)(v19 >> 8); /*0x406e35*/
        *v4 = BYTE2(v19); /*0x406e36*/
        v4[1] = BYTE1(v19); /*0x406e38*/
        v4[8] = 1; /*0x406e3b*/
        v4[6] = 5; /*0x406e3f*/
        v20 = (volatile signed __int32 *)(*(_DWORD *)(v3 + 96) - 16); /*0x406e4a*/
        v49 = v47; /*0x406e4d*/
        v21 = sub_4020F0(v20); /*0x406e52*/
        *v49 = (char *)(v21 + 4); /*0x406e63*/
        sub_406BF0((volatile signed __int32 **)v3, (int)v47[0]); /*0x406e65*/
        v22 = (char **)sub_418600(v53, v4); /*0x406e72*/
        LOBYTE(v57) = 2; /*0x406e7c*/
        sub_4033C0((volatile signed __int32 **)&Str1, v22); /*0x406e81*/
        v23 = v53[0] - 16; /*0x406e8a*/
        LOBYTE(v57) = 1; /*0x406e8d*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v53[0] - 16 + 12)) <= 0 ) /*0x406e9f*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v23 + 4))(v23); /*0x406ea9*/
        *((_DWORD *)a1 + (_DWORD)v58 + 634) = _mbscmp(Str1, "Unknown") != 0; /*0x406ecd*/
      }
      v47[0] = v18; /*0x406ed8*/
      v49 = v47; /*0x406ee0*/
      v24 = sub_4020F0((volatile signed __int32 *)Str1 - 4); /*0x406ee5*/
      *v49 = (char *)(v24 + 4); /*0x406ef4*/
      sub_406880(a1, v5, v47[0]); /*0x406ef9*/
      ++v58; /*0x406f02*/
      v25 = Str1 - 16; /*0x406f06*/
      v4 += 9; /*0x406f09*/
      LOBYTE(v57) = 0; /*0x406f0c*/
      v26 = _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0; /*0x406f1c*/
      goto LABEL_16; /*0x406f1e*/
    }
    sub_401200(*((_DWORD *)a1 + 61)); /*0x406f29*/
    v27 = sub_415370(v5, 0, v56, 4); /*0x406f3c*/
    v28 = (int *)*((_DWORD *)a1 + 61); /*0x406f41*/
    v29 = (char **)v27; /*0x406f47*/
    v30 = *v28; /*0x406f4a*/
    v49 = v29; /*0x406f4c*/
    (*(void (__thiscall **)(int *))(v30 + 20))(v28); /*0x406f53*/
    if ( v49 == (char **)4 ) /*0x406f5a*/
    {
      *(_DWORD *)v4 = -1; /*0x406f63*/
      *((_DWORD *)v4 + 1) = -1; /*0x406f65*/
      v31 = v56[0] / 100; /*0x406f73*/
      v32 = v56[0] % 100; /*0x406f73*/
      v47[0] = (char *)100; /*0x406f75*/
      v4[5] = v5; /*0x406f76*/
      v4[8] = 1; /*0x406f79*/
      v4[2] = 1; /*0x406f7d*/
      v49 = v47; /*0x406f85*/
      *v4 = v31; /*0x406f89*/
      v33 = v56[1]; /*0x406f8b*/
      v4[1] = v32; /*0x406f90*/
      v4[3] = v33 / 100; /*0x406f96*/
      v4[4] = v33 % 100; /*0x406f99*/
      v34 = sub_4020F0((volatile signed __int32 *)(*(_DWORD *)(v3 + 92) - 16)); /*0x406fa3*/
      *v49 = (char *)(v34 + 4); /*0x406fb4*/
      sub_406BF0((volatile signed __int32 **)v3, (int)v47[0]); /*0x406fb6*/
      sub_418600(v52, v4); /*0x406fc3*/
      v47[0] = v58; /*0x406fd0*/
      v49 = v47; /*0x406fd8*/
      v46 = (volatile signed __int32 *)(v52[0] - 16); /*0x406fdc*/
      LOBYTE(v57) = 3; /*0x406fdd*/
      *((_DWORD *)a1 + (_DWORD)v58 + 634) = 2; /*0x406fe2*/
      v35 = sub_4020F0(v46); /*0x406fed*/
      *v49 = (char *)(v35 + 4); /*0x406fff*/
      sub_406880(a1, v5, v47[0]); /*0x407001*/
      ++v58; /*0x40700a*/
      v25 = (unsigned __int8 *)(v52[0] - 16); /*0x40700e*/
      v4 += 9; /*0x407011*/
      LOBYTE(v57) = 0; /*0x407014*/
      v26 = _InterlockedDecrement((volatile signed __int32 *)(v52[0] - 16 + 12)) <= 0; /*0x407024*/
LABEL_16:
      if ( v26 ) /*0x407026*/
        (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v25 + 4))(v25); /*0x407030*/
    }
    if ( ++v5 == 254 ) /*0x407039*/
      v5 = 0; /*0x40703b*/
    v36 = v54; /*0x40703d*/
    v57 = -1; /*0x407041*/
    v37 = (char *)(v54 + 12); /*0x407049*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v54 + 12)) <= 0 ) /*0x407056*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v36 + 4))(v36); /*0x407060*/
    ++*(_DWORD *)ArgList; /*0x40706c*/
    if ( *(int *)ArgList >= 254 ) /*0x407070*/
      goto LABEL_27; /*0x407070*/
  }
  v38 = (volatile signed __int32 *)(v7 - 16); /*0x407082*/
  v37 = (char *)(v38 + 3); /*0x407088*/
  v57 = -1; /*0x40708b*/
  if ( _InterlockedDecrement(v38 + 3) <= 0 ) /*0x407096*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v38 + 4))(v38); /*0x4070a0*/
LABEL_27:
  *((_DWORD *)a1 + 891) = 0; /*0x4070a2*/
  if ( *((char **)a1 + 888) != v58 ) /*0x4070b6*/
    *((_DWORD *)a1 + 889) = -1; /*0x4070b8*/
  v39 = *((_DWORD *)a1 + 894); /*0x4070c2*/
  *((_DWORD *)a1 + 888) = v58; /*0x4070c8*/
  v47[0] = v37; /*0x4070ce*/
  v40 = *(_DWORD *)(v39 - 16); /*0x4070cf*/
  v41 = v39 - 16; /*0x4070d7*/
  v42 = (int (__thiscall ***)(_DWORD, _DWORD, int))(*(int (__thiscall **)(int, char *))(*(_DWORD *)v40 + 16))( /*0x4070e0*/
                                                     v40,
                                                     v47[0]);
  if ( *(int *)(v41 + 12) >= 0 && v42 == *(int (__thiscall ****)(_DWORD, _DWORD, int))v41 ) /*0x4070ed*/
  {
    v43 = v41; /*0x4070ef*/
    _InterlockedExchangeAdd((volatile signed __int32 *)(v41 + 12), 1u); /*0x4070f6*/
  }
  else
  {
    v44 = (**v42)(v42, *(_DWORD *)(v41 + 4), 1); /*0x407108*/
    v43 = v44; /*0x40710a*/
    if ( !v44 ) /*0x40710e*/
      sub_401340(); /*0x407110*/
    *(_DWORD *)(v44 + 4) = *(_DWORD *)(v41 + 4); /*0x407118*/
    memcpy_s((void *const)(v44 + 16), *(_DWORD *)(v41 + 4) + 1, (const void *const)(v41 + 16), *(_DWORD *)(v41 + 4) + 1); /*0x407129*/
  }
  sub_406200(a1, (char *)(v43 + 16)); /*0x407139*/
  CWnd::SetWindowTextA(DlgItem, *((const char **)a1 + 895)); /*0x407149*/
  if ( !*((_DWORD *)a1 + 892) ) /*0x40714e*/
    sub_404F50(*((_DWORD **)a1 + 57)); /*0x40715d*/
  if ( *((_DWORD *)a1 + 892) == 1 ) /*0x407169*/
    sub_40E880(*((_DWORD *)a1 + 55)); /*0x407171*/
  return 0; /*0x407178*/
}