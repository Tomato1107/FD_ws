// rea decompile_all
// name: sub_40EF30
// address: 0x40ef30
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40EF30(struct CWnd *this)
{
  int v2; // eax
  char *v3; // ebp
  char **v4; // eax
  int v5; // eax
  int v6; // eax
  unsigned __int8 *v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // edi
  signed int Length; // edi
  unsigned int v12; // eax
  unsigned __int8 *v13; // eax
  const char *v14; // [esp-10h] [ebp-244h]
  void *v15; // [esp-Ch] [ebp-240h]
  unsigned __int8 *Str1; // [esp+14h] [ebp-220h] BYREF
  int v17; // [esp+18h] [ebp-21Ch] BYREF
  char *Mode; // [esp+1Ch] [ebp-218h] BYREF
  _BYTE v19[16]; // [esp+20h] [ebp-214h] BYREF
  _BYTE v20[20]; // [esp+30h] [ebp-204h] BYREF
  _BYTE v21[480]; // [esp+44h] [ebp-1F0h] BYREF
  int v22; // [esp+230h] [ebp-4h]

  v2 = sub_4200D6(); /*0x40ef6d*/
  if ( !v2 ) /*0x40ef7d*/
    sub_4010C0(-2147467259); /*0x40ef84*/
  v3 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16); /*0x40ef92*/
  Mode = v3; /*0x40ef95*/
  v22 = 0; /*0x40ef9d*/
  CStdioFile::CStdioFile((CStdioFile *)v20); /*0x40efa4*/
  LOBYTE(v22) = 1; /*0x40efad*/
  CFile::CFile((CFile *)v19); /*0x40efb5*/
  v14 = (const char *)*((_DWORD *)this + 127); /*0x40efc4*/
  LOBYTE(v22) = 2; /*0x40efd3*/
  CFileDialog::CFileDialog((CFileDialog *)v21, 1, "bin", 0, 6u, v14, this, 0, 1); /*0x40efdb*/
  LOBYTE(v22) = 3; /*0x40efe4*/
  if ( CFileDialog::DoModal((CFileDialog *)v21) != 1 ) /*0x40eff4*/
    goto LABEL_37; /*0x40eff4*/
  v4 = (char **)sub_427D28(&v17); /*0x40f003*/
  LOBYTE(v22) = 4; /*0x40f00d*/
  sub_4033C0((volatile signed __int32 **)&Mode, v4); /*0x40f015*/
  v5 = v17 - 16; /*0x40f01e*/
  LOBYTE(v22) = 3; /*0x40f024*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v17 - 16 + 12)) <= 0 ) /*0x40f038*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v5 + 4))(v5); /*0x40f042*/
  **((_WORD **)this + 131) = 0; /*0x40f050*/
  CFileDialog::GetFileExt(&Str1); /*0x40f058*/
  LOBYTE(v22) = 5; /*0x40f061*/
  sub_40A7D0((int *)&Str1); /*0x40f069*/
  v6 = _mbscmp(Str1, "hex"); /*0x40f078*/
  v3 = Mode; /*0x40f07d*/
  if ( !v6 ) /*0x40f08b*/
  {
    if ( !CStdioFile::Open((CStdioFile *)v20, Mode, 2u, 0) ) /*0x40f099*/
      goto LABEL_8; /*0x40f0a0*/
    v8 = sub_4200D6(); /*0x40f11d*/
    if ( !v8 ) /*0x40f12b*/
      sub_4010C0(-2147467259); /*0x40f132*/
    v17 = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x40f143*/
    v15 = (void *)(*((_DWORD *)this + 131) + 2); /*0x40f15a*/
    LOBYTE(v22) = 6; /*0x40f15b*/
    memset(v15, 255, 0x20000u); /*0x40f163*/
    sub_40EE40((CPlex **)(*((_DWORD *)this + 131) + 131076)); /*0x40f177*/
    if ( CStdioFile::ReadString(&v17) ) /*0x40f185*/
    {
      while ( 1 ) /*0x40f190*/
      {
        v9 = v17; /*0x40f190*/
        v10 = *(_DWORD *)(v17 - 12); /*0x40f198*/
        if ( *(int *)(v17 - 4) > 1 ) /*0x40f19b*/
        {
          sub_401350(&v17, *(_DWORD *)(v17 - 12)); /*0x40f1a4*/
          v9 = v17; /*0x40f1a9*/
        }
        if ( sub_4122C0(v9, v10) == -1 ) /*0x40f1bd*/
          break; /*0x40f1bd*/
        if ( !CStdioFile::ReadString(&v17) ) /*0x40f1c8*/
          goto LABEL_18; /*0x40f1cf*/
      }
      CWnd::EnableWindow((struct CWnd *)((char *)this + 116), 0); /*0x40f20b*/
      CStdioFile::Close((CStdioFile *)v20); /*0x40f214*/
      sub_402020(&v17); /*0x40f21d*/
      goto LABEL_20; /*0x40f21d*/
    }
LABEL_18:
    CStdioFile::Close((CStdioFile *)v20); /*0x40f1d1*/
    sub_4121C0(*((_DWORD *)this + 131)); /*0x40f1e0*/
    *((_DWORD *)this + 144) = 0; /*0x40f1e9*/
    *((_DWORD *)this + 145) = 0; /*0x40f1ef*/
    LOBYTE(v22) = 5; /*0x40f1f5*/
    sub_402020(&v17); /*0x40f1fd*/
    goto LABEL_35; /*0x40f202*/
  }
  if ( _mbscmp(Str1, "bin") /*0x40f2cb*/
    && _mbscmp(Str1, "fbin")
    && !sub_4021A0((const unsigned __int8 **)&Str1, "xbin")
    && !sub_4021A0((const unsigned __int8 **)&Str1, "mbin") )
  {
    goto LABEL_35; /*0x40f2cb*/
  }
  if ( CFile::Open((CFile *)v19, v3, 2u, 0) ) /*0x40f2d9*/
  {
    Length = CFile::GetLength((CFile *)v19); /*0x40f314*/
    if ( Length > 0x20000 ) /*0x40f31c*/
    {
      CWnd::EnableWindow((struct CWnd *)((char *)this + 116), 0); /*0x40f322*/
      CFile::Close((CFile *)v19); /*0x40f32b*/
LABEL_20:
      sub_402020(&Str1); /*0x40f222*/
      LOBYTE(v22) = 2; /*0x40f22f*/
      CFileDialog::~CFileDialog((CFileDialog *)v21); /*0x40f237*/
      LOBYTE(v22) = 1; /*0x40f240*/
      CFile::~CFile((CFile *)v19); /*0x40f248*/
      LOBYTE(v22) = 0; /*0x40f251*/
      CStdioFile::~CStdioFile((CStdioFile *)v20); /*0x40f258*/
      sub_402020(&Mode); /*0x40f261*/
      return; /*0x40f266*/
    }
    memset((void *)(*((_DWORD *)this + 131) + 2), 255, 0x20000u); /*0x40f349*/
    CFile::Read((CFile *)v19, (void *)(*((_DWORD *)this + 131) + 2), Length); /*0x40f360*/
    **((_WORD **)this + 131) = Length; /*0x40f36f*/
    CFile::Close((CFile *)v19); /*0x40f372*/
    *((_DWORD *)this + 144) = 1; /*0x40f386*/
    *((_DWORD *)this + 147) = 0; /*0x40f38c*/
    if ( sub_4021A0((const unsigned __int8 **)&Str1, "xbin") ) /*0x40f392*/
    {
      *((_DWORD *)this + 145) = 1; /*0x40f39e*/
    }
    else
    {
      if ( sub_4021A0((const unsigned __int8 **)&Str1, "fbin") ) /*0x40f3b0*/
        *((_DWORD *)this + 147) = 1; /*0x40f3bc*/
      if ( sub_4021A0((const unsigned __int8 **)&Str1, "mbin") ) /*0x40f3cc*/
        *((_DWORD *)this + 147) = 2; /*0x40f3d8*/
      *((_DWORD *)this + 145) = 0; /*0x40f3e2*/
    }
LABEL_35:
    v12 = sub_40E9F0((unsigned __int16 **)this); /*0x40f3e8*/
    *((_DWORD *)this + 146) = v12; /*0x40f3f9*/
    sub_4110F0(0, v12); /*0x40f3ff*/
    unknown_libname_16(1); /*0x40f408*/
    sub_411160(0); /*0x40f410*/
    CWnd::EnableWindow((struct CWnd *)((char *)this + 116), 1); /*0x40f41a*/
    v13 = Str1 - 16; /*0x40f423*/
    LOBYTE(v22) = 3; /*0x40f426*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40f43b*/
      (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v13 + 4))(v13); /*0x40f445*/
    goto LABEL_37; /*0x40f445*/
  }
LABEL_8:
  CWnd::EnableWindow((struct CWnd *)((char *)this + 116), 0); /*0x40f0a2*/
  v7 = Str1 - 16; /*0x40f0af*/
  LOBYTE(v22) = 3; /*0x40f0b2*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40f0c6*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v7 + 4))(v7); /*0x40f0d0*/
LABEL_37:
  LOBYTE(v22) = 2; /*0x40f447*/
  CFileDialog::~CFileDialog((CFileDialog *)v21); /*0x40f453*/
  LOBYTE(v22) = 1; /*0x40f45c*/
  CFile::~CFile((CFile *)v19); /*0x40f464*/
  LOBYTE(v22) = 0; /*0x40f46d*/
  CStdioFile::~CStdioFile((CStdioFile *)v20); /*0x40f474*/
  v22 = -1; /*0x40f47c*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v3 - 1) <= 0 ) /*0x40f494*/
    (*(void (__stdcall **)(char *))(**((_DWORD **)v3 - 4) + 4))(v3 - 16); /*0x40f49e*/
}