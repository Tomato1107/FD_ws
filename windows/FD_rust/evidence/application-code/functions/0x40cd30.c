// rea decompile_all
// name: sub_40CD30
// address: 0x40cd30
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40CD30(struct CWnd *this)
{
  int v2; // eax
  int v3; // eax
  unsigned __int8 *v4; // ebp
  int v5; // eax
  int v6; // eax
  char **v7; // eax
  int v8; // eax
  char **FileExt; // eax
  int v10; // eax
  char *v11; // eax
  char *v12; // eax
  char *v13; // [esp+10h] [ebp-210h] BYREF
  char *v14[4]; // [esp+14h] [ebp-20Ch] BYREF
  char *v15; // [esp+24h] [ebp-1FCh] BYREF
  unsigned __int8 *Str1; // [esp+28h] [ebp-1F8h] BYREF
  int v17; // [esp+2Ch] [ebp-1F4h] BYREF
  _BYTE v18[480]; // [esp+30h] [ebp-1F0h] BYREF
  int v19; // [esp+21Ch] [ebp-4h]

  if ( *((_DWORD *)this + 2982) ) /*0x40cd6c*/
  {
    v2 = sub_4200D6(); /*0x40cd79*/
    if ( !v2 ) /*0x40cd87*/
      sub_4010C0(-2147467259); /*0x40cd8e*/
    v15 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16); /*0x40cd9f*/
    v19 = 0; /*0x40cda7*/
    CFile::CFile((CFile *)v14); /*0x40cdb2*/
    LOBYTE(v19) = 1; /*0x40cdb7*/
    v3 = sub_4200D6(); /*0x40cdbf*/
    if ( !v3 ) /*0x40cdcd*/
      sub_4010C0(-2147467259); /*0x40cdd4*/
    v4 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x40cde2*/
    Str1 = v4; /*0x40cde5*/
    LOBYTE(v19) = 2; /*0x40cde9*/
    v5 = sub_4200D6(); /*0x40cdf1*/
    if ( !v5 ) /*0x40cdff*/
      sub_4010C0(-2147467259); /*0x40ce06*/
    v13 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16); /*0x40ce17*/
    v6 = *((_DWORD *)this + 2986); /*0x40ce1b*/
    LOBYTE(v19) = 3; /*0x40ce21*/
    if ( v6 == 1 ) /*0x40ce30*/
    {
      sub_402EF0((volatile signed __int32 **)&v13, "Servo Files (*.dat)|*.dat||", 27); /*0x40ce39*/
    }
    else if ( v6 == 2 ) /*0x40ce43*/
    {
      sub_404460((volatile signed __int32 **)&v13, "Servo Files (*.mdat)|*.mdat||"); /*0x40ce4a*/
    }
    else
    {
      sub_404460((volatile signed __int32 **)&v13, "Servo Files (*.xdat)|*.xdat||"); /*0x40ce51*/
    }
    CFileDialog::CFileDialog((CFileDialog *)v18, 0, "xdat", 0, 6u, v13, this, 0, 1); /*0x40ce6f*/
    LOBYTE(v19) = 4; /*0x40ce78*/
    if ( CFileDialog::DoModal((CFileDialog *)v18) == 1 ) /*0x40ce88*/
    {
      v7 = (char **)sub_427D28(&v17); /*0x40ce97*/
      LOBYTE(v19) = 5; /*0x40cea1*/
      sub_4033C0((volatile signed __int32 **)&v15, v7); /*0x40cea9*/
      v8 = v17 - 16; /*0x40ceb2*/
      LOBYTE(v19) = 4; /*0x40ceb5*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v17 - 16 + 12)) <= 0 ) /*0x40ceca*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v8 + 4))(v8); /*0x40ced4*/
      FileExt = (char **)CFileDialog::GetFileExt(&v17); /*0x40cedf*/
      LOBYTE(v19) = 6; /*0x40cee9*/
      sub_4033C0((volatile signed __int32 **)&Str1, FileExt); /*0x40cef1*/
      v10 = v17 - 16; /*0x40cefa*/
      LOBYTE(v19) = 4; /*0x40cefd*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v17 - 16 + 12)) <= 0 ) /*0x40cf12*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v10 + 4))(v10); /*0x40cf1c*/
      sub_40A7D0((int *)&Str1); /*0x40cf22*/
      CFile::Open((CFile *)v14, v15, 0x1002u, 0); /*0x40cf37*/
      v4 = Str1; /*0x40cf3c*/
      if ( !_mbscmp(Str1, &byte_45488C) ) /*0x40cf46*/
        CFile::Write((CFile *)v14, (char *)this + 9881, *((_DWORD *)this + 2988)); /*0x40cf69*/
      if ( !_mbscmp(v4, "xdat") ) /*0x40cf74*/
      {
        CFile::Write((CFile *)v14, (char *)this + 11980, 1u); /*0x40cf96*/
        CFile::Write((CFile *)v14, (char *)this + 11952, 1u); /*0x40cfa8*/
        CFile::Write((CFile *)v14, (char *)this + 9881, *((_DWORD *)this + 2988)); /*0x40cfbb*/
        CFile::Write((CFile *)v14, (char *)this + 11992, 1u); /*0x40cfcd*/
        CFile::Write((CFile *)v14, (char *)this + 11964, 1u); /*0x40cfdf*/
        CFile::Write((CFile *)v14, (char *)this + 10389, *((_DWORD *)this + 2991)); /*0x40cff2*/
        if ( *((_DWORD *)this + 2992) ) /*0x40cff7*/
        {
          CFile::Write((CFile *)v14, (char *)this + 11996, 1u); /*0x40d013*/
          CFile::Write((CFile *)v14, (char *)this + 11968, 1u); /*0x40d01f*/
          CFile::Write((CFile *)v14, (char *)this + 9373, *((_DWORD *)this + 2992)); /*0x40d032*/
        }
      }
      if ( !_mbscmp(v4, "mdat") ) /*0x40d03d*/
      {
        CFile::Write((CFile *)v14, (char *)this + 11976, 2u); /*0x40d05f*/
        CFile::Write((CFile *)v14, (char *)this + 11948, 2u); /*0x40d071*/
        CFile::Write((CFile *)v14, (char *)this + 10644, 2 * *((_DWORD *)this + 2987)); /*0x40d086*/
        CFile::Write((CFile *)v14, (char *)this + 11980, 2u); /*0x40d098*/
        CFile::Write((CFile *)v14, (char *)this + 11952, 2u); /*0x40d0aa*/
        CFile::Write((CFile *)v14, (char *)this + 10900, 2 * *((_DWORD *)this + 2988)); /*0x40d0bf*/
        CFile::Write((CFile *)v14, (char *)this + 11992, 2u); /*0x40d0d1*/
        CFile::Write((CFile *)v14, (char *)this + 11964, 2u); /*0x40d0e3*/
        CFile::Write((CFile *)v14, (char *)this + 11668, 2 * *((_DWORD *)this + 2991)); /*0x40d0f8*/
      }
      CFile::Close((CFile *)v14); /*0x40d101*/
    }
    LOBYTE(v19) = 3; /*0x40d10a*/
    CFileDialog::~CFileDialog((CFileDialog *)v18); /*0x40d112*/
    v11 = v13 - 16; /*0x40d11b*/
    LOBYTE(v19) = 2; /*0x40d11e*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v13 - 1) <= 0 ) /*0x40d133*/
      (*(void (__stdcall **)(char *))(**(_DWORD **)v11 + 4))(v11); /*0x40d13d*/
    LOBYTE(v19) = 1; /*0x40d142*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v4 - 1) <= 0 ) /*0x40d157*/
      (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v4 - 4) + 4))(*((_DWORD *)v4 - 4), v4 - 16); /*0x40d161*/
    LOBYTE(v19) = 0; /*0x40d167*/
    CFile::~CFile((CFile *)v14); /*0x40d16f*/
    v12 = v15 - 16; /*0x40d178*/
    v19 = -1; /*0x40d17b*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v15 - 1) <= 0 ) /*0x40d193*/
      (*(void (__stdcall **)(char *))(**(_DWORD **)v12 + 4))(v12); /*0x40d19d*/
  }
}