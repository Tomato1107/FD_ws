// rea decompile_all
// name: sub_40D1D0
// address: 0x40d1d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40D1D0(unsigned __int8 *Str2)
{
  int v2; // eax
  int v3; // eax
  int v4; // edx
  int v5; // ebp
  volatile signed __int32 *v6; // ebx
  volatile signed __int32 *v7; // eax
  bool v8; // zf
  unsigned __int8 *v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  volatile signed __int32 *v13; // ebx
  int v14; // eax
  int v15; // ebp
  unsigned int v16; // ecx
  volatile signed __int32 *v17; // eax
  unsigned __int8 *v18; // edi
  unsigned int v19; // ecx
  unsigned __int8 *v20; // edi
  unsigned __int8 *v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  int v25; // edi
  int v26; // ebp
  unsigned __int8 v27; // bl
  int v28; // ecx
  unsigned __int8 v29; // al
  unsigned __int8 v30; // cl
  int v31; // eax
  int v32; // ebx
  int v33; // ebx
  int v34; // edi
  int v35; // ebx
  unsigned __int8 *v36; // eax
  int v37; // eax
  int v38; // eax
  int v39; // edi
  int v40; // ebp
  unsigned int *v41; // ecx
  __int16 v42; // bx
  int v43; // ecx
  int v44; // edx
  int v45; // eax
  int v46; // ebx
  int v47; // ebx
  int v48; // edi
  int v49; // edi
  int v50; // ebx
  unsigned __int8 *v51; // eax
  int v52; // eax
  int v53; // eax
  int v54; // edi
  int v55; // edi
  unsigned __int8 *v56; // eax
  unsigned __int8 *v57; // eax
  int v58; // eax
  unsigned int *v59; // eax
  int v60; // [esp-8h] [ebp-29Ch]
  int v61; // [esp-8h] [ebp-29Ch]
  int v62; // [esp-8h] [ebp-29Ch]
  unsigned int v63[6]; // [esp-4h] [ebp-298h] BYREF
  volatile signed __int32 *v64; // [esp+18h] [ebp-27Ch] BYREF
  unsigned __int8 *v65; // [esp+1Ch] [ebp-278h] BYREF
  unsigned __int8 v66; // [esp+23h] [ebp-271h]
  unsigned __int8 *Str1; // [esp+24h] [ebp-270h] BYREF
  char ArgList[4]; // [esp+28h] [ebp-26Ch] BYREF
  unsigned __int8 *Str; // [esp+2Ch] [ebp-268h] BYREF
  int v70; // [esp+30h] [ebp-264h] BYREF
  int v71; // [esp+34h] [ebp-260h] BYREF
  unsigned __int8 v72; // [esp+3Ah] [ebp-25Ah]
  unsigned __int8 v73; // [esp+3Bh] [ebp-259h]
  unsigned int *v74; // [esp+3Ch] [ebp-258h]
  unsigned int *v75; // [esp+40h] [ebp-254h]
  _DWORD v76[7]; // [esp+44h] [ebp-250h] BYREF
  _DWORD v77[7]; // [esp+60h] [ebp-234h] BYREF
  int v78; // [esp+7Ch] [ebp-218h]
  _BYTE v79[8]; // [esp+80h] [ebp-214h] BYREF
  unsigned __int8 v80[2]; // [esp+88h] [ebp-20Ch] BYREF
  unsigned __int8 Str2a[2]; // [esp+8Ah] [ebp-20Ah] BYREF
  unsigned __int16 v82; // [esp+8Ch] [ebp-208h] BYREF
  _WORD v83[251]; // [esp+8Eh] [ebp-206h] BYREF
  int v84; // [esp+290h] [ebp-4h]

  if ( !*((_DWORD *)Str2 + 2982) || *((_DWORD *)Str2 + 2981) == -1 ) /*0x40d221*/
    return; /*0x40d221*/
  v2 = sub_4200D6(); /*0x40d227*/
  if ( !v2 ) /*0x40d235*/
    sub_4010C0(-2147467259); /*0x40d23c*/
  v70 = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x40d24d*/
  v84 = 0; /*0x40d251*/
  v3 = sub_4200D6(); /*0x40d25c*/
  if ( !v3 ) /*0x40d26a*/
    sub_4010C0(-2147467259); /*0x40d271*/
  *(_DWORD *)ArgList = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x40d282*/
  v4 = *(Str2 + 9371); /*0x40d28d*/
  v63[0] = *(Str2 + 9372); /*0x40d294*/
  LOBYTE(v84) = 1; /*0x40d2a0*/
  sub_403480((int *)ArgList, "s%d.%d", v4, v63[0]); /*0x40d2a8*/
  v5 = *(_DWORD *)ArgList; /*0x40d2ad*/
  sub_403480(&v70, "http://www.scservo.com:9048/ftgetzuixinwenjian/%s", *(const char **)ArgList); /*0x40d2bc*/
  v6 = (volatile signed __int32 *)(v70 - 16); /*0x40d2c8*/
  v74 = (unsigned int *)(v70 - 16); /*0x40d2d2*/
  v7 = sub_4020F0((volatile signed __int32 *)(v70 - 16)); /*0x40d2d6*/
  sub_4127F0(&Str1, (DWORD)(v7 + 4)); /*0x40d2ec*/
  LOBYTE(v84) = 2; /*0x40d2fb*/
  if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x40d303*/
  {
    v8 = *((_DWORD *)Str2 + 55) == 0; /*0x40d318*/
    v63[0] = 16; /*0x40d31f*/
    if ( v8 ) /*0x40d323*/
      CWnd::MessageBoxA((CWnd *)Str2, "Server no returned!", "Online loading", v63[0]); /*0x40d33b*/
    else
      CWnd::MessageBoxA((CWnd *)Str2, byte_45495C, byte_45496C, v63[0]); /*0x40d32f*/
    v9 = Str1 - 16; /*0x40d344*/
    LOBYTE(v84) = 1; /*0x40d347*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40d35c*/
      (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v9 + 4))(v9); /*0x40d366*/
    LOBYTE(v84) = 0; /*0x40d36b*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v5 - 16 + 12)) <= 0 ) /*0x40d380*/
      (*(void (__thiscall **)(_DWORD, int))(**(_DWORD **)(v5 - 16) + 4))(*(_DWORD *)(v5 - 16), v5 - 16); /*0x40d38a*/
    v84 = -1; /*0x40d38c*/
    if ( _InterlockedDecrement(v6 + 3) <= 0 ) /*0x40d3a4*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v6 + 4))(v6); /*0x40d3b2*/
    return; /*0x40d3b4*/
  }
  sub_408030(v77, 10); /*0x40d3bf*/
  sub_408030(v76, 10); /*0x40d3ca*/
  LOBYTE(v84) = 4; /*0x40d3cf*/
  v10 = sub_4200D6(); /*0x40d3d7*/
  if ( !v10 ) /*0x40d3e5*/
    sub_4010C0(-2147467259); /*0x40d3ec*/
  v65 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16); /*0x40d3fd*/
  LOBYTE(v84) = 5; /*0x40d401*/
  v11 = sub_4200D6(); /*0x40d409*/
  if ( !v11 ) /*0x40d417*/
    sub_4010C0(-2147467259); /*0x40d41e*/
  Str = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16); /*0x40d42f*/
  LOBYTE(v84) = 6; /*0x40d433*/
  v12 = sub_4200D6(); /*0x40d43b*/
  if ( !v12 ) /*0x40d449*/
    sub_4010C0(-2147467259); /*0x40d450*/
  v13 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v12 + 12))(v12) + 16); /*0x40d45e*/
  v64 = v13; /*0x40d461*/
  LOBYTE(v84) = 7; /*0x40d465*/
  v14 = sub_4200D6(); /*0x40d46d*/
  if ( !v14 ) /*0x40d47b*/
    sub_4010C0(-2147467259); /*0x40d482*/
  v15 = (*(int (__thiscall **)(int))(*(_DWORD *)v14 + 12))(v14) + 16; /*0x40d490*/
  v71 = v15; /*0x40d493*/
  v63[0] = v16; /*0x40d49b*/
  v75 = v63; /*0x40d49f*/
  LOBYTE(v84) = 8; /*0x40d4a6*/
  v17 = sub_4020F0((volatile signed __int32 *)Str1 - 4); /*0x40d4ae*/
  sub_412A70(v77, v17 + 4); /*0x40d4c4*/
  sub_408340(v77, (int)"data", (volatile signed __int32 **)&v65); /*0x40d4d7*/
  v18 = v65; /*0x40d4dc*/
  if ( _mbscmp(v65, "null") && !sub_4021A0((const unsigned __int8 **)&v65, (unsigned __int8 *)&byte_453BDA) ) /*0x40d505*/
  {
    v63[0] = v19; /*0x40d515*/
    v74 = v63; /*0x40d51c*/
    sub_402E10(v63, &v65); /*0x40d521*/
    sub_412A70(v76, v63[0]); /*0x40d52f*/
    sub_408340(v76, (int)"filename", (volatile signed __int32 **)&Str); /*0x40d542*/
    sub_408340(v76, (int)"wenjian", &v64); /*0x40d555*/
    v20 = Str; /*0x40d55a*/
    if ( *((int *)Str - 3) >= 0 ) /*0x40d562*/
    {
      v21 = _mbsstr(Str, "xdat"); /*0x40d56e*/
      if ( v21 && v21 - v20 != -1 ) /*0x40d583*/
      {
        v22 = *((_DWORD *)v64 - 3); /*0x40d58d*/
        v63[0] = (unsigned int)v80; /*0x40d597*/
        v60 = v22; /*0x40d598*/
        v66 = 0; /*0x40d59d*/
        v23 = sub_402000(&v64); /*0x40d5a2*/
        v24 = sub_412500(v23, v60, v63[0]); /*0x40d5ac*/
        v25 = v80[1]; /*0x40d5b1*/
        v26 = Str2a[v80[1] + 1]; /*0x40d5b9*/
        v27 = v80[0]; /*0x40d5c8*/
        v28 = v80[1] + v26; /*0x40d5cf*/
        v72 = Str2a[v80[1]]; /*0x40d5d2*/
        if ( v24 >= v28 + 6 ) /*0x40d5db*/
        {
          v29 = *((_BYTE *)&v83[-1] + v28); /*0x40d5dd*/
          v30 = *((_BYTE *)&v82 + v28 + 1); /*0x40d5e4*/
          v73 = v29; /*0x40d5eb*/
          v66 = v30; /*0x40d5ef*/
        }
        v31 = sub_405C40(*((int **)Str2 + 50), *((_DWORD *)Str2 + 2981), (int)Str2a, *((_DWORD *)Str2 + 2986)); /*0x40d60f*/
        if ( v31 != 2 ) /*0x40d617*/
        {
          if ( v31 != 1 ) /*0x40d620*/
          {
            sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d62c*/
            v32 = sub_409DA0((int)Str2, v27, v25, Str2a); /*0x40d64d*/
            (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d652*/
            if ( v32 != -2 ) /*0x40d657*/
            {
              sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d663*/
              v33 = sub_409F80(Str2, v72, v26, (int)&v83[-1] + v25); /*0x40d684*/
              (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d68b*/
              if ( v33 ) /*0x40d68f*/
              {
                if ( v66 ) /*0x40d69a*/
                {
                  sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d6a2*/
                  v33 = sub_409F80(Str2, v73, v66, (int)v83 + v25 + v26); /*0x40d6ca*/
                  (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d6d1*/
                }
                if ( v33 ) /*0x40d6d5*/
                {
                  sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d6e1*/
                  v34 = sub_415480(500); /*0x40d707*/
                  v35 = sub_415FB0(*(Str2 + 11924)); /*0x40d718*/
                  sub_415480(v34); /*0x40d71a*/
                  (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d72a*/
                  if ( v35 ) /*0x40d72e*/
                  {
                    sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d73a*/
                    sub_415D20(*(Str2 + 11924)); /*0x40d74d*/
                    (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d75d*/
LABEL_41:
                    v8 = *((_DWORD *)Str2 + 55) == 0; /*0x40d75f*/
                    v63[0] = 48; /*0x40d766*/
                    if ( v8 ) /*0x40d76a*/
                      CWnd::MessageBoxA((CWnd *)Str2, "Parameters loaded successfully", "Online loading", v63[0]); /*0x40dadb*/
                    else
                      CWnd::MessageBoxA((CWnd *)Str2, byte_454830, byte_45496C, v63[0]); /*0x40d77a*/
                    goto LABEL_57; /*0x40d77a*/
                  }
                }
              }
            }
          }
LABEL_54:
          v8 = *((_DWORD *)Str2 + 55) == 0; /*0x40d956*/
          v63[0] = 16; /*0x40d95f*/
          if ( v8 ) /*0x40d961*/
            CWnd::MessageBoxA((CWnd *)Str2, "Parameter loading failed", "Online loading", v63[0]); /*0x40d979*/
          else
            CWnd::MessageBoxA((CWnd *)Str2, byte_454870, byte_45496C, v63[0]); /*0x40d96d*/
          goto LABEL_57; /*0x40d96d*/
        }
        goto LABEL_47; /*0x40d617*/
      }
      if ( *((int *)v20 - 3) >= 0 ) /*0x40d783*/
      {
        v36 = _mbsstr(v20, "mdat"); /*0x40d78f*/
        if ( !v36 || v36 - v20 == -1 ) /*0x40d7a4*/
        {
          if ( *((int *)v20 - 3) < 0 ) /*0x40da46*/
            goto LABEL_57; /*0x40da46*/
          v51 = _mbsstr(v20, &byte_45488C); /*0x40da52*/
          if ( !v51 || v51 - v20 == -1 ) /*0x40da67*/
            goto LABEL_57; /*0x40da67*/
          v52 = *((_DWORD *)v64 - 3); /*0x40da71*/
          v63[0] = (unsigned int)v80; /*0x40da7b*/
          v62 = v52; /*0x40da7c*/
          v53 = sub_402000(&v64); /*0x40da81*/
          v54 = sub_412500(v53, v62, v63[0]); /*0x40da96*/
          sub_401200(*((_DWORD *)Str2 + 53)); /*0x40da98*/
          v55 = sub_409DA0((int)Str2, *((_DWORD *)Str2 + 2995), v54, v80); /*0x40dabc*/
          (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40dac1*/
          if ( v55 != -2 ) /*0x40dac6*/
            goto LABEL_41; /*0x40dac6*/
          goto LABEL_54; /*0x40dac6*/
        }
        v37 = *((_DWORD *)v64 - 3); /*0x40d7ae*/
        v63[0] = (unsigned int)v80; /*0x40d7b8*/
        v61 = v37; /*0x40d7b9*/
        v38 = sub_402000(&v64); /*0x40d7be*/
        sub_412500(v38, v61, v63[0]); /*0x40d7c8*/
        v39 = *(unsigned __int16 *)Str2a; /*0x40d7cd*/
        v78 = v83[*(unsigned __int16 *)Str2a - 1]; /*0x40d7dd*/
        v40 = (unsigned __int16)v83[*(unsigned __int16 *)Str2a]; /*0x40d7e9*/
        v41 = (unsigned int *)(unsigned __int16)v83[*(unsigned __int16 *)Str2a + 1 + v40]; /*0x40d7f1*/
        v75 = (unsigned int *)(unsigned __int16)v83[*(unsigned __int16 *)Str2a + 2 + v40]; /*0x40d809*/
        v74 = v41; /*0x40d80e*/
        v42 = *(_WORD *)v80; /*0x40d819*/
        v79[0] = v82 / 100; /*0x40d821*/
        v79[1] = v82 % 100; /*0x40d830*/
        v79[2] = *(Str2 + 9370); /*0x40d83d*/
        v43 = *((_DWORD *)Str2 + 2981); /*0x40d847*/
        v79[4] = v83[0] % 100; /*0x40d84d*/
        v44 = *((_DWORD *)Str2 + 2986); /*0x40d854*/
        v79[3] = v83[0] / 100; /*0x40d85a*/
        v45 = sub_405C40(*((int **)Str2 + 50), v43, (int)v79, v44); /*0x40d871*/
        if ( v45 != 2 ) /*0x40d879*/
        {
          if ( v45 != 1 ) /*0x40d8a9*/
          {
            sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d8b5*/
            v46 = sub_408CE0((char *)Str2, v42, v39, (int)&v82); /*0x40d8d6*/
            (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d8db*/
            if ( v46 != -2 ) /*0x40d8e0*/
            {
              sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d8e8*/
              v47 = sub_408D90((int)Str2, v78, v40, &v83[v39 + 1]); /*0x40d909*/
              (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d910*/
              if ( v47 != -2 ) /*0x40d915*/
              {
                sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d91d*/
                v48 = sub_408E60((char *)Str2, (__int16)v74, (char)v75, (int)&v83[v39 + 3 + v40]); /*0x40d945*/
                (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40d94c*/
                if ( v48 ) /*0x40d950*/
                {
                  sub_401200(*((_DWORD *)Str2 + 53)); /*0x40d9ea*/
                  v49 = sub_415480(500); /*0x40da10*/
                  v50 = sub_413130(*(Str2 + 11924)); /*0x40da21*/
                  sub_415480(v49); /*0x40da23*/
                  (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40da33*/
                  if ( v50 ) /*0x40da37*/
                    goto LABEL_41; /*0x40da37*/
                }
              }
            }
          }
          goto LABEL_54; /*0x40da37*/
        }
LABEL_47:
        v8 = *((_DWORD *)Str2 + 55) == 0; /*0x40d87b*/
        v63[0] = 16; /*0x40d884*/
        if ( v8 ) /*0x40d886*/
          CWnd::MessageBoxA( /*0x40d8a1*/
            (CWnd *)Str2,
            "The parameter does not fit this servo. Please replace the parameter file",
            "Online loading",
            v63[0]);
        else
          CWnd::MessageBoxA((CWnd *)Str2, byte_4547EC, byte_45496C, v63[0]); /*0x40d892*/
      }
    }
LABEL_57:
    sub_402020(&v71); /*0x40d97e*/
    sub_402020(&v64); /*0x40d98b*/
    sub_402020(&Str); /*0x40d994*/
    sub_402020(&v65); /*0x40d99d*/
    LOBYTE(v84) = 3; /*0x40d9a6*/
    sub_408380(v76); /*0x40d9ae*/
    LOBYTE(v84) = 2; /*0x40d9b7*/
    sub_408380(v77); /*0x40d9bf*/
    sub_402020(&Str1); /*0x40d9c8*/
    sub_402020(ArgList); /*0x40d9d1*/
    sub_402020(&v70); /*0x40d9da*/
    return; /*0x40d9df*/
  }
  v8 = *((_DWORD *)Str2 + 55) == 0; /*0x40dae0*/
  v63[0] = 16; /*0x40dae7*/
  if ( v8 ) /*0x40daeb*/
    CWnd::MessageBoxA((CWnd *)Str2, "Parameter loading failed!", "Online loading", v63[0]); /*0x40db03*/
  else
    CWnd::MessageBoxA((CWnd *)Str2, byte_454910, byte_45496C, v63[0]); /*0x40daf7*/
  LOBYTE(v84) = 7; /*0x40db0b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v15 - 16 + 12)) <= 0 ) /*0x40db20*/
    (*(void (__thiscall **)(_DWORD, int))(**(_DWORD **)(v15 - 16) + 4))(*(_DWORD *)(v15 - 16), v15 - 16); /*0x40db2a*/
  LOBYTE(v84) = 6; /*0x40db2f*/
  if ( _InterlockedDecrement(v13 - 1) <= 0 ) /*0x40db44*/
    (*(void (__thiscall **)(_DWORD, volatile signed __int32 *))(**((_DWORD **)v13 - 4) + 4))( /*0x40db4e*/
      *((_DWORD *)v13 - 4),
      v13 - 4);
  v56 = Str - 16; /*0x40db54*/
  LOBYTE(v84) = 5; /*0x40db57*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str - 1) <= 0 ) /*0x40db6c*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v56 + 4))(v56); /*0x40db76*/
  LOBYTE(v84) = 4; /*0x40db7b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v18 - 1) <= 0 ) /*0x40db90*/
    (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v18 - 4) + 4))(*((_DWORD *)v18 - 4), v18 - 16); /*0x40db9a*/
  LOBYTE(v84) = 3; /*0x40dba0*/
  sub_408380(v76); /*0x40dba8*/
  LOBYTE(v84) = 2; /*0x40dbb1*/
  sub_408380(v77); /*0x40dbb9*/
  v57 = Str1 - 16; /*0x40dbc2*/
  LOBYTE(v84) = 1; /*0x40dbc5*/
  if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40dbda*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v57 + 4))(v57); /*0x40dbe4*/
  v58 = *(_DWORD *)ArgList - 16; /*0x40dbea*/
  LOBYTE(v84) = 0; /*0x40dbed*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(*(_DWORD *)ArgList - 16 + 12)) <= 0 ) /*0x40dc02*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v58 + 4))(v58); /*0x40dc0c*/
  v59 = v74; /*0x40dc0e*/
  v84 = -1; /*0x40dc12*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v74 + 3) <= 0 ) /*0x40dc2a*/
    (*(void (__stdcall **)(unsigned int *))(*(_DWORD *)*v59 + 4))(v59); /*0x40dc34*/
}