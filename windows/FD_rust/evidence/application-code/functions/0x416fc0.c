// rea decompile_all
// name: sub_416FC0
// address: 0x416fc0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_416FC0(LPCSTR lpValueName, int a2, int a3)
{
  const char *v3; // eax
  bool v4; // bl
  int v5; // eax
  LPCSTR v6; // eax
  int v7; // eax
  int v8; // eax
  int v10; // eax
  int v11; // eax
  const unsigned __int8 *v12; // edi
  int v13; // ecx
  volatile signed __int32 *v14; // eax
  unsigned __int8 *v15; // esi
  int v16; // ecx
  volatile signed __int32 *v17; // eax
  LPCSTR v18; // eax
  int v19; // eax
  int v20; // eax
  _DWORD v21[6]; // [esp-4h] [ebp-28Ch] BYREF
  int v22; // [esp+18h] [ebp-270h] BYREF
  unsigned __int8 *Str1; // [esp+1Ch] [ebp-26Ch] BYREF
  const unsigned __int8 *v24; // [esp+20h] [ebp-268h] BYREF
  HKEY phkResult; // [esp+24h] [ebp-264h] BYREF
  _BYTE v26[16]; // [esp+28h] [ebp-260h] BYREF
  DWORD cbData; // [esp+38h] [ebp-250h] BYREF
  _DWORD *v28; // [esp+3Ch] [ebp-24Ch]
  DWORD Type; // [esp+40h] [ebp-248h] BYREF
  int v30[7]; // [esp+44h] [ebp-244h] BYREF
  int v31[7]; // [esp+60h] [ebp-228h] BYREF
  BYTE Data[512]; // [esp+7Ch] [ebp-20Ch] BYREF
  int v33; // [esp+284h] [ebp-4h]

  v33 = 2; /*0x416ff1*/
  CFile::CFile((CFile *)v26); /*0x416ffc*/
  LOBYTE(v33) = 3; /*0x417016*/
  v3 = (const char *)*sub_406B30(&v22, (void **)&a2, (void **)&lpValueName); /*0x417026*/
  LOBYTE(v33) = 4; /*0x417031*/
  v4 = CFile::Open((CFile *)v26, v3, 0, 0) == 0; /*0x417044*/
  v5 = v22 - 16; /*0x417047*/
  LOBYTE(v33) = 3; /*0x41704d*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v22 - 16 + 12)) <= 0 ) /*0x417061*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v5 + 4))(v5); /*0x41706b*/
  if ( !v4 ) /*0x417073*/
  {
    CFile::Close((CFile *)v26); /*0x41710b*/
    v10 = sub_4200D6(); /*0x417110*/
    if ( !v10 ) /*0x41711e*/
      sub_4010C0(-2147467259); /*0x417125*/
    Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16); /*0x417136*/
    LOBYTE(v33) = 5; /*0x41713c*/
    v11 = sub_4200D6(); /*0x417143*/
    if ( !v11 ) /*0x417151*/
      sub_4010C0(-2147467259); /*0x417158*/
    v12 = (const unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16); /*0x417166*/
    v24 = v12; /*0x417169*/
    sub_408030(v31, 10); /*0x417173*/
    sub_408030(v30, 10); /*0x41717e*/
    v21[0] = v13; /*0x41718a*/
    v28 = v21; /*0x41718e*/
    LOBYTE(v33) = 8; /*0x417195*/
    v14 = sub_4020F0((volatile signed __int32 *)(a3 - 16)); /*0x41719d*/
    sub_412A70(v31, (int)(v14 + 4)); /*0x4171b3*/
    sub_408340(v31, (int)"data", (volatile signed __int32 **)&Str1); /*0x4171c6*/
    v15 = Str1; /*0x4171cb*/
    if ( _mbscmp(Str1, "null") && _mbscmp(v15, (const unsigned __int8 *)&byte_453BDA) ) /*0x4171f0*/
    {
      v21[0] = v16; /*0x417205*/
      v28 = v21; /*0x417209*/
      v17 = sub_4020F0((volatile signed __int32 *)v15 - 4); /*0x417210*/
      sub_412A70(v30, (int)(v17 + 4)); /*0x417226*/
      sub_408340(v30, (int)"createdDate", (volatile signed __int32 **)&v24); /*0x417239*/
      if ( RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\FD\\", 0, 0x20019u, &phkResult) ) /*0x417254*/
      {
LABEL_21:
        LOBYTE(v33) = 7; /*0x4172c2*/
        sub_408380(v30); /*0x4172ce*/
        LOBYTE(v33) = 6; /*0x4172d7*/
        sub_408380(v31); /*0x4172df*/
        sub_402020(&v24); /*0x4172e8*/
        sub_402020(&Str1); /*0x4172f1*/
        LOBYTE(v33) = 2; /*0x4172fa*/
        CFile::~CFile((CFile *)v26); /*0x417302*/
        sub_402020(&lpValueName); /*0x41730e*/
        sub_402020(&a2); /*0x41731a*/
        sub_402020(&a3); /*0x417326*/
        return 2; /*0x417330*/
      }
      sub_402200(&v22); /*0x417262*/
      LOBYTE(v33) = 9; /*0x417288*/
      cbData = 80; /*0x417290*/
      Type = 1; /*0x417298*/
      if ( RegQueryValueExA(phkResult, lpValueName, 0, &Type, Data, &cbData) ) /*0x4172a0*/
      {
        RegCloseKey(phkResult); /*0x4172b3*/
LABEL_20:
        sub_402020(&v22); /*0x4172bd*/
        goto LABEL_21; /*0x4172bd*/
      }
      RegCloseKey(phkResult); /*0x41733a*/
      sub_403480(&v22, "%s", (const char *)Data); /*0x41734f*/
      if ( sub_408100(&v24, (const unsigned __int8 **)&v22) ) /*0x41735e*/
        goto LABEL_20; /*0x41736c*/
      sub_402020(&v22); /*0x417372*/
      LOBYTE(v33) = 7; /*0x41737b*/
      sub_408380(v30); /*0x417383*/
      LOBYTE(v33) = 6; /*0x41738c*/
      sub_408380(v31); /*0x417394*/
      sub_402020(&v24); /*0x41739d*/
      sub_402020(&Str1); /*0x4173a6*/
      LOBYTE(v33) = 2; /*0x4173af*/
      CFile::~CFile((CFile *)v26); /*0x4173b7*/
      sub_402020(&lpValueName); /*0x4173c3*/
      sub_402020(&a2); /*0x4173cf*/
      sub_402020(&a3); /*0x4173db*/
    }
    else
    {
      LOBYTE(v33) = 7; /*0x4173e9*/
      sub_408380(v30); /*0x4173f1*/
      LOBYTE(v33) = 6; /*0x4173fa*/
      sub_408380(v31); /*0x417402*/
      LOBYTE(v33) = 5; /*0x41740a*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v12 - 1) <= 0 ) /*0x41741d*/
        (*(void (__thiscall **)(_DWORD, const unsigned __int8 *))(**((_DWORD **)v12 - 4) + 4))( /*0x417427*/
          *((_DWORD *)v12 - 4),
          v12 - 16);
      LOBYTE(v33) = 3; /*0x41742c*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v15 - 1) <= 0 ) /*0x417440*/
        (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v15 - 4) + 4))(*((_DWORD *)v15 - 4), v15 - 16); /*0x41744a*/
      LOBYTE(v33) = 2; /*0x417450*/
      CFile::~CFile((CFile *)v26); /*0x417458*/
      v18 = lpValueName - 16; /*0x417464*/
      LOBYTE(v33) = 1; /*0x417467*/
      if ( _InterlockedDecrement((volatile signed __int32 *)lpValueName - 1) <= 0 ) /*0x41747b*/
        (*(void (__stdcall **)(LPCSTR))(**(_DWORD **)v18 + 4))(v18); /*0x417485*/
      v19 = a2 - 16; /*0x41748e*/
      LOBYTE(v33) = 0; /*0x417491*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(a2 - 16 + 12)) <= 0 ) /*0x4174a5*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v19 + 4))(v19); /*0x4174af*/
      v20 = a3 - 16; /*0x4174b8*/
      v33 = -1; /*0x4174bb*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(a3 - 16 + 12)) <= 0 ) /*0x4174cc*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v20 + 4))(v20); /*0x4174d6*/
    }
    return 1; /*0x4174d8*/
  }
  LOBYTE(v33) = 2; /*0x417079*/
  CFile::~CFile((CFile *)v26); /*0x417081*/
  v6 = lpValueName - 16; /*0x41708d*/
  LOBYTE(v33) = 1; /*0x417090*/
  if ( _InterlockedDecrement((volatile signed __int32 *)lpValueName - 1) <= 0 ) /*0x4170a4*/
    (*(void (__stdcall **)(LPCSTR))(**(_DWORD **)v6 + 4))(v6); /*0x4170ae*/
  v7 = a2 - 16; /*0x4170b7*/
  LOBYTE(v33) = 0; /*0x4170ba*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a2 - 16 + 12)) <= 0 ) /*0x4170ce*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v7 + 4))(v7); /*0x4170d8*/
  v8 = a3 - 16; /*0x4170e1*/
  v33 = -1; /*0x4170e4*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a3 - 16 + 12)) <= 0 ) /*0x4170f5*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v8 + 4))(v8); /*0x4170ff*/
  return 2; /*0x4174dd*/
}