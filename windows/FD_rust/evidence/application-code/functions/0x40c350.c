// rea decompile_all
// name: sub_40C350
// address: 0x40c350
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40C350(unsigned __int8 *Str2)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  char *v6; // edi
  char **v7; // eax
  int v8; // eax
  char **FileExt; // eax
  int v10; // eax
  const CHAR *v11; // ebx
  int v12; // eax
  volatile signed __int32 *v13; // eax
  int v14; // edi
  int v15; // edi
  signed int v16; // eax
  int v17; // edi
  int v18; // ebp
  unsigned __int8 v19; // bl
  int v20; // ecx
  unsigned __int8 v21; // al
  unsigned __int8 v22; // cl
  int v23; // eax
  bool v24; // zf
  int v25; // ebx
  int v26; // ebx
  int v27; // eax
  unsigned __int8 *v28; // ecx
  int v29; // ebp
  int v30; // eax
  unsigned __int8 *v31; // ecx
  int v32; // ebx
  int v33; // eax
  int v34; // edi
  int v35; // edi
  int v36; // ecx
  int v37; // ebp
  unsigned __int8 **v38; // edx
  __int16 v39; // bx
  int v40; // ecx
  int v41; // edx
  int v42; // eax
  int v43; // ebx
  int v44; // ebx
  int v45; // edi
  int v46; // edi
  int v47; // ebx
  int v48; // eax
  unsigned __int8 *v49[6]; // [esp-4h] [ebp-564h] BYREF
  int v50; // [esp+14h] [ebp-54Ch] BYREF
  char *v51; // [esp+18h] [ebp-548h] BYREF
  unsigned __int8 v52; // [esp+1Fh] [ebp-541h]
  LPCSTR lpString; // [esp+20h] [ebp-540h] BYREF
  unsigned __int8 v54; // [esp+26h] [ebp-53Ah]
  unsigned __int8 v55; // [esp+27h] [ebp-539h]
  _BYTE v56[16]; // [esp+28h] [ebp-538h] BYREF
  int v57; // [esp+38h] [ebp-528h] BYREF
  unsigned __int8 **v58; // [esp+3Ch] [ebp-524h]
  int v59; // [esp+40h] [ebp-520h]
  _BYTE v60[480]; // [esp+44h] [ebp-51Ch] BYREF
  int v61[6]; // [esp+224h] [ebp-33Ch] BYREF
  unsigned int v62; // [esp+23Ch] [ebp-324h]
  _BYTE v63[8]; // [esp+34Ch] [ebp-214h] BYREF
  unsigned __int8 Str2a[2]; // [esp+354h] [ebp-20Ch] BYREF
  unsigned __int8 v65[2]; // [esp+356h] [ebp-20Ah] BYREF
  unsigned __int16 v66; // [esp+358h] [ebp-208h] BYREF
  _WORD v67[251]; // [esp+35Ah] [ebp-206h] BYREF
  int v68; // [esp+55Ch] [ebp-4h]

  if ( *((_DWORD *)Str2 + 2982) ) /*0x40c38f*/
  {
    v2 = sub_4200D6(); /*0x40c39b*/
    if ( !v2 ) /*0x40c3a9*/
      sub_4010C0(-2147467259); /*0x40c3b0*/
    lpString = (LPCSTR)((*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16); /*0x40c3c1*/
    v68 = 0; /*0x40c3c9*/
    CFile::CFile((CFile *)v56); /*0x40c3d0*/
    LOBYTE(v68) = 1; /*0x40c3d5*/
    v3 = sub_4200D6(); /*0x40c3dd*/
    if ( !v3 ) /*0x40c3eb*/
      sub_4010C0(-2147467259); /*0x40c3f2*/
    v50 = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x40c403*/
    LOBYTE(v68) = 2; /*0x40c407*/
    v4 = sub_4200D6(); /*0x40c40f*/
    if ( !v4 ) /*0x40c41d*/
      sub_4010C0(-2147467259); /*0x40c424*/
    v51 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x40c435*/
    v5 = *((_DWORD *)Str2 + 2986); /*0x40c439*/
    LOBYTE(v68) = 3; /*0x40c43f*/
    if ( v5 == 1 ) /*0x40c44e*/
    {
      sub_402EF0((volatile signed __int32 **)&v51, "Servo Files (*.dat)|*.dat||", 27); /*0x40c457*/
    }
    else
    {
      if ( v5 == 2 ) /*0x40c461*/
        v49[0] = "Servo Files (*.mdat)|*.mdat||"; /*0x40c463*/
      else
        v49[0] = "Servo Files (*.xdat)|*.xdat||"; /*0x40c46a*/
      sub_404460((volatile signed __int32 **)&v51, (char *)v49[0]); /*0x40c46f*/
    }
    v6 = v51; /*0x40c474*/
    CFileDialog::CFileDialog((CFileDialog *)v60, 1, "xdat", 0, 6u, v51, (struct CWnd *)Str2, 0, 1); /*0x40c48b*/
    LOBYTE(v68) = 4; /*0x40c496*/
    if ( CFileDialog::DoModal((CFileDialog *)v60) != 1 ) /*0x40c4a5*/
      goto LABEL_76; /*0x40c4a5*/
    v7 = (char **)sub_427D28(&v57); /*0x40c4b4*/
    LOBYTE(v68) = 5; /*0x40c4be*/
    sub_4033C0((volatile signed __int32 **)&lpString, v7); /*0x40c4c6*/
    v8 = v57 - 16; /*0x40c4cf*/
    LOBYTE(v68) = 4; /*0x40c4d2*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v57 - 16 + 12)) <= 0 ) /*0x40c4e6*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v8 + 4))(v8); /*0x40c4f0*/
    FileExt = (char **)CFileDialog::GetFileExt(&v57); /*0x40c4fb*/
    LOBYTE(v68) = 6; /*0x40c505*/
    sub_4033C0((volatile signed __int32 **)&v50, FileExt); /*0x40c50d*/
    v10 = v57 - 16; /*0x40c516*/
    LOBYTE(v68) = 4; /*0x40c519*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v57 - 16 + 12)) <= 0 ) /*0x40c52d*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v10 + 4))(v10); /*0x40c537*/
    sub_40A7D0(&v50); /*0x40c53d*/
    v11 = lpString; /*0x40c542*/
    if ( !CFile::Open((CFile *)v56, lpString, 0, 0) ) /*0x40c54d*/
    {
      LOBYTE(v68) = 3; /*0x40c55a*/
      CFileDialog::~CFileDialog((CFileDialog *)v60); /*0x40c562*/
      LOBYTE(v68) = 2; /*0x40c56a*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v6 - 1) <= 0 ) /*0x40c57f*/
        (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v6 - 4) + 4))(*((_DWORD *)v6 - 4), v6 - 16); /*0x40c589*/
      v12 = v50 - 16; /*0x40c58f*/
      LOBYTE(v68) = 1; /*0x40c592*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v50 - 16 + 12)) <= 0 ) /*0x40c5a7*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v12 + 4))(v12); /*0x40c5b1*/
      LOBYTE(v68) = 0; /*0x40c5b7*/
      CFile::~CFile((CFile *)v56); /*0x40c5bf*/
      v13 = (volatile signed __int32 *)(v11 - 16); /*0x40c5c4*/
LABEL_81:
      v68 = -1; /*0x40ccdb*/
      if ( _InterlockedDecrement(v13 + 3) <= 0 ) /*0x40ccef*/
        (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x40ccf9*/
      return; /*0x40ccf9*/
    }
    memset(v61, 0, sizeof(v61)); /*0x40c5d5*/
    if ( !sub_426733(v11, (int)v61) ) /*0x40c606*/
    {
LABEL_41:
      CFile::Close((CFile *)v56); /*0x40c788*/
      LOBYTE(v68) = 3; /*0x40c795*/
      CFileDialog::~CFileDialog((CFileDialog *)v60); /*0x40c79d*/
      sub_402020(&v51); /*0x40c7a6*/
      sub_402020(&v50); /*0x40c7af*/
      LOBYTE(v68) = 0; /*0x40c7b8*/
      CFile::~CFile((CFile *)v56); /*0x40c7c0*/
      sub_402020(&lpString); /*0x40c7c9*/
      return; /*0x40c7ce*/
    }
    if ( sub_4021A0((const unsigned __int8 **)&v50, (unsigned __int8 *)&byte_45488C) ) /*0x40c616*/
    {
      v14 = CFile::Read((CFile *)v56, Str2a, v62); /*0x40c645*/
      sub_401200(*((_DWORD *)Str2 + 53)); /*0x40c647*/
      v15 = sub_409DA0((int)Str2, *((_DWORD *)Str2 + 2995), v14, Str2a); /*0x40c66b*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40c670*/
      if ( v15 == -2 ) /*0x40c677*/
      {
        v49[0] = (unsigned __int8 *)16; /*0x40c679*/
        if ( *((_DWORD *)Str2 + 55) ) /*0x40c67b*/
          CWnd::MessageBoxA((CWnd *)Str2, byte_454870, byte_454880, (unsigned int)v49[0]); /*0x40c68d*/
        else
          CWnd::MessageBoxA((CWnd *)Str2, "Parameter loading failed", "Parameter loading", (unsigned int)v49[0]); /*0x40c699*/
      }
      else
      {
        v49[0] = (unsigned __int8 *)48; /*0x40c69b*/
        if ( *((_DWORD *)Str2 + 55) ) /*0x40c69d*/
          CWnd::MessageBoxA((CWnd *)Str2, byte_454830, byte_454880, (unsigned int)v49[0]); /*0x40c6af*/
        else
          CWnd::MessageBoxA((CWnd *)Str2, "Parameters loaded successfully", "Parameter loading", (unsigned int)v49[0]); /*0x40c6bb*/
      }
    }
    if ( sub_4021A0((const unsigned __int8 **)&v50, "xdat") ) /*0x40c6ca*/
    {
      v52 = 0; /*0x40c6ee*/
      v16 = CFile::Read((CFile *)v56, Str2a, v62); /*0x40c6f3*/
      v17 = Str2a[1]; /*0x40c6f8*/
      v18 = v65[Str2a[1] + 1]; /*0x40c707*/
      v19 = Str2a[0]; /*0x40c70f*/
      v54 = v65[Str2a[1]]; /*0x40c716*/
      v20 = Str2a[1] + v18; /*0x40c71a*/
      if ( v16 >= v20 + 6 ) /*0x40c722*/
      {
        v21 = *((_BYTE *)&v67[-1] + v20); /*0x40c724*/
        v22 = *((_BYTE *)&v66 + v20 + 1); /*0x40c72b*/
        v55 = v21; /*0x40c732*/
        v52 = v22; /*0x40c736*/
      }
      v23 = sub_405C40(*((int **)Str2 + 50), *((_DWORD *)Str2 + 2981), (int)v65, *((_DWORD *)Str2 + 2986)); /*0x40c756*/
      if ( v23 == 2 ) /*0x40c75e*/
        goto LABEL_38; /*0x40c75e*/
      if ( v23 == 1 ) /*0x40c7d6*/
        goto LABEL_43; /*0x40c7d6*/
      sub_401200(*((_DWORD *)Str2 + 53)); /*0x40c803*/
      v25 = sub_409DA0((int)Str2, v19, v17, v65); /*0x40c824*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40c829*/
      if ( v25 == -2 ) /*0x40c82e*/
        goto LABEL_43; /*0x40c82e*/
      sub_401200(*((_DWORD *)Str2 + 53)); /*0x40c836*/
      v26 = sub_409F80(Str2, v54, v18, (int)&v67[-1] + v17); /*0x40c857*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40c85e*/
      if ( !v26 ) /*0x40c862*/
        goto LABEL_43; /*0x40c862*/
      if ( v52 ) /*0x40c86d*/
      {
        sub_401200(*((_DWORD *)Str2 + 53)); /*0x40c875*/
        v26 = sub_409F80(Str2, v55, v52, (int)v67 + v17 + v18); /*0x40c89d*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40c8a4*/
      }
      if ( !v26 ) /*0x40c8a8*/
        goto LABEL_43; /*0x40c8a8*/
      sub_401200(*((_DWORD *)Str2 + 53)); /*0x40c8b4*/
      v27 = sub_415480(500); /*0x40c8c7*/
      v49[0] = v28; /*0x40c8cc*/
      v58 = v49; /*0x40c8d5*/
      v29 = v27; /*0x40c8da*/
      sub_402E10(v49, (_DWORD *)Str2 + 3015); /*0x40c8dc*/
      v30 = sub_409960((const unsigned __int8 **)Str2 + 56, v49[0]); /*0x40c8ea*/
      v49[0] = v31; /*0x40c8ef*/
      v32 = v30; /*0x40c8f0*/
      v58 = v49; /*0x40c8fa*/
      sub_402E10(v49, (_DWORD *)Str2 + 3016); /*0x40c8ff*/
      v33 = sub_409960((const unsigned __int8 **)Str2 + 56, v49[0]); /*0x40c907*/
      if ( v33 != -1 ) /*0x40c90f*/
        sub_416070(*(Str2 + 11924), v33, 0); /*0x40c922*/
      if ( v32 != -1 ) /*0x40c92a*/
        sub_416070(*(Str2 + 11924), v32, 0); /*0x40c93d*/
      v34 = sub_415FB0(*(Str2 + 11924)); /*0x40c95f*/
      sub_415480(v29); /*0x40c961*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40c971*/
      if ( v34 ) /*0x40c975*/
      {
        sub_401200(*((_DWORD *)Str2 + 53)); /*0x40c97d*/
        sub_415D20(*(Str2 + 11924)); /*0x40c990*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40c9a0*/
        v24 = *((_DWORD *)Str2 + 55) == 0; /*0x40c9a2*/
        v49[0] = (unsigned __int8 *)48; /*0x40c9a9*/
        if ( v24 ) /*0x40c9ad*/
          CWnd::MessageBoxA((CWnd *)Str2, "Parameters loaded successfully", "Parameter loading", (unsigned int)v49[0]); /*0x40c9c5*/
        else
          CWnd::MessageBoxA((CWnd *)Str2, byte_454830, byte_454880, (unsigned int)v49[0]); /*0x40c9b9*/
      }
      else
      {
        v24 = *((_DWORD *)Str2 + 55) == 0; /*0x40c9c7*/
        v49[0] = (unsigned __int8 *)16; /*0x40c9ce*/
        if ( v24 ) /*0x40c9d2*/
          CWnd::MessageBoxA((CWnd *)Str2, "Parameter loading failed", "Parameter loading", (unsigned int)v49[0]); /*0x40c9ea*/
        else
          CWnd::MessageBoxA((CWnd *)Str2, byte_454870, byte_454880, (unsigned int)v49[0]); /*0x40c9de*/
      }
    }
    if ( !sub_4021A0((const unsigned __int8 **)&v50, "mdat") ) /*0x40ca03*/
    {
LABEL_75:
      CFile::Close((CFile *)v56); /*0x40cc59*/
      v6 = v51; /*0x40cc62*/
LABEL_76:
      LOBYTE(v68) = 3; /*0x40cc66*/
      CFileDialog::~CFileDialog((CFileDialog *)v60); /*0x40cc72*/
      LOBYTE(v68) = 2; /*0x40cc7a*/
      if ( _InterlockedDecrement((volatile signed __int32 *)v6 - 1) <= 0 ) /*0x40cc8f*/
        (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v6 - 4) + 4))(*((_DWORD *)v6 - 4), v6 - 16); /*0x40cc99*/
      v48 = v50 - 16; /*0x40cc9f*/
      LOBYTE(v68) = 1; /*0x40cca2*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v50 - 16 + 12)) <= 0 ) /*0x40ccb7*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v48 + 4))(v48); /*0x40ccc1*/
      LOBYTE(v68) = 0; /*0x40ccc7*/
      CFile::~CFile((CFile *)v56); /*0x40cccf*/
      v13 = (volatile signed __int32 *)(lpString - 16); /*0x40ccd8*/
      goto LABEL_81; /*0x40ccd8*/
    }
    CFile::Read((CFile *)v56, Str2a, v62); /*0x40ca1d*/
    v35 = *(unsigned __int16 *)v65; /*0x40ca22*/
    v36 = v67[*(unsigned __int16 *)v65 - 1]; /*0x40ca32*/
    v37 = (unsigned __int16)v67[*(unsigned __int16 *)v65]; /*0x40ca3a*/
    v38 = (unsigned __int8 **)(unsigned __int16)v67[*(unsigned __int16 *)v65 + 1 + v37]; /*0x40ca42*/
    v59 = (unsigned __int16)v67[*(unsigned __int16 *)v65 + 2 + v37]; /*0x40ca52*/
    v58 = v38; /*0x40ca5e*/
    v57 = v36; /*0x40ca63*/
    v39 = *(_WORD *)Str2a; /*0x40ca6e*/
    v63[0] = v66 / 100; /*0x40ca76*/
    v63[1] = v66 % 100; /*0x40ca85*/
    v63[2] = *(Str2 + 9370); /*0x40ca92*/
    v40 = *((_DWORD *)Str2 + 2981); /*0x40ca9c*/
    v63[4] = v67[0] % 100; /*0x40caa2*/
    v41 = *((_DWORD *)Str2 + 2986); /*0x40caa9*/
    v63[3] = v67[0] / 100; /*0x40caaf*/
    v42 = sub_405C40(*((int **)Str2 + 50), v40, (int)v63, v41); /*0x40cac6*/
    if ( v42 == 2 ) /*0x40cace*/
    {
LABEL_38:
      v24 = *((_DWORD *)Str2 + 55) == 0; /*0x40c760*/
      v49[0] = (unsigned __int8 *)16; /*0x40c767*/
      if ( v24 ) /*0x40c76b*/
        CWnd::MessageBoxA( /*0x40c783*/
          (CWnd *)Str2,
          "The parameter does not fit this servo. Please replace the parameter file",
          "Parameter loading",
          (unsigned int)v49[0]);
      else
        CWnd::MessageBoxA((CWnd *)Str2, byte_4547EC, byte_454880, (unsigned int)v49[0]); /*0x40c777*/
      goto LABEL_41; /*0x40c777*/
    }
    if ( v42 != 1 ) /*0x40cad7*/
    {
      sub_401200(*((_DWORD *)Str2 + 53)); /*0x40cae3*/
      v43 = sub_408CE0((char *)Str2, v39, v35, (int)&v66); /*0x40cb04*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40cb09*/
      if ( v43 != -2 ) /*0x40cb0e*/
      {
        sub_401200(*((_DWORD *)Str2 + 53)); /*0x40cb1a*/
        v44 = sub_408D90((int)Str2, v57, v37, &v67[v35 + 1]); /*0x40cb3b*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40cb42*/
        if ( v44 != -2 ) /*0x40cb47*/
        {
          sub_401200(*((_DWORD *)Str2 + 53)); /*0x40cb53*/
          v45 = sub_408E60((char *)Str2, (__int16)v58, v59, (int)&v67[v35 + 3 + v37]); /*0x40cb7b*/
          (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40cb82*/
          if ( v45 ) /*0x40cb86*/
          {
            sub_401200(*((_DWORD *)Str2 + 53)); /*0x40cb92*/
            v46 = sub_415480(500); /*0x40cbb8*/
            v47 = sub_413130(*(Str2 + 11924)); /*0x40cbc9*/
            sub_415480(v46); /*0x40cbcb*/
            (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40cbdb*/
            if ( v47 ) /*0x40cbdf*/
            {
              sub_401200(*((_DWORD *)Str2 + 53)); /*0x40cbe7*/
              sub_4152B0(*(Str2 + 11924)); /*0x40cbfa*/
              (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40cc0a*/
              v24 = *((_DWORD *)Str2 + 55) == 0; /*0x40cc0c*/
              v49[0] = (unsigned __int8 *)48; /*0x40cc13*/
              if ( v24 ) /*0x40cc17*/
                CWnd::MessageBoxA( /*0x40cc2f*/
                  (CWnd *)Str2,
                  "Parameters loaded successfully",
                  "Parameter loading",
                  (unsigned int)v49[0]);
              else
                CWnd::MessageBoxA((CWnd *)Str2, byte_454830, byte_454880, (unsigned int)v49[0]); /*0x40cc23*/
            }
            else
            {
              v24 = *((_DWORD *)Str2 + 55) == 0; /*0x40cc31*/
              v49[0] = (unsigned __int8 *)16; /*0x40cc38*/
              if ( v24 ) /*0x40cc3c*/
                CWnd::MessageBoxA((CWnd *)Str2, "Parameter loading failed", "Parameter loading", (unsigned int)v49[0]); /*0x40cc54*/
              else
                CWnd::MessageBoxA((CWnd *)Str2, byte_454870, byte_454880, (unsigned int)v49[0]); /*0x40cc48*/
            }
            goto LABEL_75; /*0x40cc23*/
          }
        }
      }
    }
LABEL_43:
    v24 = *((_DWORD *)Str2 + 55) == 0; /*0x40c7d8*/
    v49[0] = (unsigned __int8 *)16; /*0x40c7e1*/
    if ( v24 ) /*0x40c7e3*/
      CWnd::MessageBoxA((CWnd *)Str2, "Parameter loading failed", "Parameter loading", (unsigned int)v49[0]); /*0x40c7fb*/
    else
      CWnd::MessageBoxA((CWnd *)Str2, byte_454870, byte_454880, (unsigned int)v49[0]); /*0x40c7ef*/
    goto LABEL_41; /*0x40c7ef*/
  }
}