// rea decompile_all
// name: sub_40FA80
// address: 0x40fa80
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40FA80(CWnd *this, char a2)
{
  CWnd *v3; // ecx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // edx
  unsigned __int8 *v9; // eax
  int v10; // ecx
  volatile signed __int32 *v11; // ebx
  volatile signed __int32 *v12; // eax
  CWnd *v13; // ecx
  unsigned __int8 *v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  int v25; // eax
  int v26; // eax
  int v27; // eax
  int v28; // ebx
  int v29; // ecx
  volatile signed __int32 *v30; // eax
  int v31; // ecx
  _DWORD *v32; // ecx
  int v33; // eax
  int *v34; // eax
  char *v35; // edi
  const char *v36; // eax
  int *v37; // eax
  int v38; // eax
  int v39; // eax
  int v40; // eax
  char *v41; // eax
  volatile signed __int32 *v42; // eax
  volatile signed __int32 *v43; // eax
  unsigned __int8 *v44; // eax
  int v45; // eax
  volatile signed __int32 *v46; // eax
  volatile signed __int32 *v47; // eax
  volatile signed __int32 *v48; // eax
  int v49; // edi
  __int16 v50; // ax
  unsigned __int8 *v51; // ebx
  unsigned __int8 *v52; // eax
  unsigned __int8 *v53; // eax
  unsigned __int8 *v54; // eax
  _DWORD *v55; // ecx
  int v56; // eax
  char *v57; // edi
  struct tm *v58; // eax
  int *v59; // eax
  int *v60; // eax
  int *v61; // eax
  char *v62; // ebp
  const char *v63; // eax
  struct tm *v64; // eax
  int *v65; // eax
  int *v66; // eax
  int *v67; // eax
  int v68; // eax
  int v69; // eax
  int v70; // eax
  int v71; // eax
  volatile signed __int32 *v72; // eax
  volatile signed __int32 *v73; // eax
  int v74; // eax
  unsigned __int8 *v75; // eax
  int v76; // eax
  int v77; // eax
  int v78; // eax
  _QWORD v79[3]; // [esp+Ch] [ebp-BCh] BYREF
  int v80; // [esp+2Ch] [ebp-9Ch] BYREF
  int v81; // [esp+30h] [ebp-98h] BYREF
  char ArgList[4]; // [esp+34h] [ebp-94h] BYREF
  char *v83; // [esp+38h] [ebp-90h] BYREF
  char *String; // [esp+3Ch] [ebp-8Ch] BYREF
  __int64 v85; // [esp+40h] [ebp-88h] BYREF
  int v86; // [esp+48h] [ebp-80h] BYREF
  volatile signed __int32 *v87; // [esp+4Ch] [ebp-7Ch] BYREF
  int v88; // [esp+50h] [ebp-78h] BYREF
  unsigned __int8 *Str1; // [esp+54h] [ebp-74h] BYREF
  int v90; // [esp+58h] [ebp-70h] BYREF
  unsigned __int8 *v91; // [esp+5Ch] [ebp-6Ch]
  unsigned __int8 *v92; // [esp+60h] [ebp-68h] BYREF
  int v93; // [esp+64h] [ebp-64h] BYREF
  int v94; // [esp+68h] [ebp-60h] BYREF
  volatile signed __int32 *v95; // [esp+6Ch] [ebp-5Ch] BYREF
  unsigned __int8 *Str; // [esp+70h] [ebp-58h] BYREF
  int v97; // [esp+74h] [ebp-54h] BYREF
  __time64_t Time; // [esp+78h] [ebp-50h] BYREF
  int v99; // [esp+80h] [ebp-48h]
  _DWORD v100[7]; // [esp+84h] [ebp-44h] BYREF
  _DWORD v101[7]; // [esp+A0h] [ebp-28h] BYREF
  int v102; // [esp+C4h] [ebp-4h]

  if ( *((_DWORD *)this + 140) ) /*0x40fab1*/
  {
    v4 = sub_4200D6(); /*0x40fae5*/
    if ( !v4 ) /*0x40faf3*/
      sub_4010C0(-2147467259); /*0x40fafa*/
    v97 = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x40fb0b*/
    v102 = 0; /*0x40fb0f*/
    v5 = sub_4200D6(); /*0x40fb16*/
    if ( !v5 ) /*0x40fb24*/
      sub_4010C0(-2147467259); /*0x40fb2b*/
    *(_DWORD *)ArgList = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x40fb3c*/
    LOBYTE(v102) = 1; /*0x40fb40*/
    v6 = sub_4200D6(); /*0x40fb48*/
    if ( !v6 ) /*0x40fb56*/
      sub_4010C0(-2147467259); /*0x40fb5d*/
    LODWORD(v85) = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x40fb6e*/
    v7 = 9 * *((_DWORD *)this + 141) + *((_DWORD *)this + 132); /*0x40fb81*/
    v8 = *(unsigned __int8 *)(v7 + 3); /*0x40fb88*/
    HIDWORD(v79[0]) = *(unsigned __int8 *)(v7 + 4); /*0x40fb8c*/
    LOBYTE(v102) = 2; /*0x40fb98*/
    sub_403480((int *)ArgList, "%d.%d", v8, HIDWORD(v79[0])); /*0x40fba0*/
    v9 = (unsigned __int8 *)(9 * *((_DWORD *)this + 141) + *((_DWORD *)this + 132)); /*0x40fbb4*/
    sub_403480((int *)&v85, "%d.%d", *v9, v9[1]); /*0x40fbca*/
    HIDWORD(v79[0]) = *(_DWORD *)ArgList; /*0x40fbdd*/
    if ( a2 == 32 ) /*0x40fbe0*/
      sub_403480(&v97, "http://www.scservo.com:9048/ftgetzuixinwenjian/%s", (const char *)HIDWORD(v79[0])); /*0x40fbec*/
    else
      sub_403480(&v97, "http://www.scservo.com:9048/ftgetzuixinwenjian/%c%s", a2, (const char *)HIDWORD(v79[0])); /*0x40fc04*/
    HIDWORD(v79[0]) = v10; /*0x40fc10*/
    v11 = (volatile signed __int32 *)(v97 - 16); /*0x40fc11*/
    v91 = (unsigned __int8 *)v79 + 4; /*0x40fc14*/
    v99 = v97 - 16; /*0x40fc1b*/
    v12 = sub_4020F0((volatile signed __int32 *)(v97 - 16)); /*0x40fc1f*/
    sub_4127F0(&Str1, (DWORD)(v12 + 4)); /*0x40fc35*/
    LOBYTE(v102) = 3; /*0x40fc44*/
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x40fc4c*/
    {
      sub_408030(v101, 10); /*0x40fd5b*/
      sub_408030(v100, 10); /*0x40fd66*/
      LOBYTE(v102) = 5; /*0x40fd6b*/
      v17 = sub_4200D6(); /*0x40fd73*/
      if ( !v17 ) /*0x40fd81*/
        sub_4010C0(-2147467259); /*0x40fd88*/
      v92 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v17 + 12))(v17) + 16); /*0x40fd99*/
      LOBYTE(v102) = 6; /*0x40fd9d*/
      v18 = sub_4200D6(); /*0x40fda5*/
      if ( !v18 ) /*0x40fdb3*/
        sub_4010C0(-2147467259); /*0x40fdba*/
      HIDWORD(v85) = (*(int (__thiscall **)(int))(*(_DWORD *)v18 + 12))(v18) + 16; /*0x40fdcb*/
      LOBYTE(v102) = 7; /*0x40fdcf*/
      v19 = sub_4200D6(); /*0x40fdd7*/
      if ( !v19 ) /*0x40fde5*/
        sub_4010C0(-2147467259); /*0x40fdec*/
      Str = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v19 + 12))(v19) + 16); /*0x40fdfd*/
      LOBYTE(v102) = 8; /*0x40fe01*/
      v20 = sub_4200D6(); /*0x40fe09*/
      if ( !v20 ) /*0x40fe17*/
        sub_4010C0(-2147467259); /*0x40fe1e*/
      v87 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v20 + 12))(v20) + 16); /*0x40fe2f*/
      LOBYTE(v102) = 9; /*0x40fe33*/
      v21 = sub_4200D6(); /*0x40fe3b*/
      if ( !v21 ) /*0x40fe49*/
        sub_4010C0(-2147467259); /*0x40fe50*/
      v95 = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v21 + 12))(v21) + 16); /*0x40fe61*/
      LOBYTE(v102) = 10; /*0x40fe65*/
      v22 = sub_4200D6(); /*0x40fe6d*/
      if ( !v22 ) /*0x40fe7b*/
        sub_4010C0(-2147467259); /*0x40fe82*/
      String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v22 + 12))(v22) + 16); /*0x40fe93*/
      LOBYTE(v102) = 11; /*0x40fe97*/
      v23 = sub_4200D6(); /*0x40fe9f*/
      if ( !v23 ) /*0x40fead*/
        sub_4010C0(-2147467259); /*0x40feb4*/
      v83 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v23 + 12))(v23) + 16); /*0x40fec5*/
      LOBYTE(v102) = 12; /*0x40fec9*/
      v24 = sub_4200D6(); /*0x40fed1*/
      if ( !v24 ) /*0x40fedf*/
        sub_4010C0(-2147467259); /*0x40fee6*/
      v80 = (*(int (__thiscall **)(int))(*(_DWORD *)v24 + 12))(v24) + 16; /*0x40fef7*/
      LOBYTE(v102) = 13; /*0x40fefb*/
      v25 = sub_4200D6(); /*0x40ff03*/
      if ( !v25 ) /*0x40ff11*/
        sub_4010C0(-2147467259); /*0x40ff18*/
      v81 = (*(int (__thiscall **)(int))(*(_DWORD *)v25 + 12))(v25) + 16; /*0x40ff29*/
      LOBYTE(v102) = 14; /*0x40ff2d*/
      v26 = sub_4200D6(); /*0x40ff35*/
      if ( !v26 ) /*0x40ff43*/
        sub_4010C0(-2147467259); /*0x40ff4a*/
      v88 = (*(int (__thiscall **)(int))(*(_DWORD *)v26 + 12))(v26) + 16; /*0x40ff5b*/
      LOBYTE(v102) = 15; /*0x40ff5f*/
      v27 = sub_4200D6(); /*0x40ff67*/
      if ( !v27 ) /*0x40ff75*/
        sub_4010C0(-2147467259); /*0x40ff7c*/
      v28 = (*(int (__thiscall **)(int))(*(_DWORD *)v27 + 12))(v27) + 16; /*0x40ff8a*/
      v90 = v28; /*0x40ff8d*/
      HIDWORD(v79[0]) = v29; /*0x40ff95*/
      v91 = (unsigned __int8 *)v79 + 4; /*0x40ff99*/
      LOBYTE(v102) = 16; /*0x40ffa0*/
      v30 = sub_4020F0((volatile signed __int32 *)Str1 - 4); /*0x40ffa8*/
      sub_412A70(v101, v30 + 4); /*0x40ffc1*/
      sub_408340(v101, (int)"data", (volatile signed __int32 **)&v92); /*0x40ffd7*/
      if ( _mbscmp(v92, "null") ) /*0x40ffe6*/
      {
        HIDWORD(v79[0]) = v31; /*0x41032b*/
        v91 = v92 - 16; /*0x410336*/
        v47 = sub_4020F0((volatile signed __int32 *)v92 - 4); /*0x41033a*/
        sub_412A70(v100, v47 + 4); /*0x410350*/
        sub_408340(v100, (int)"banben", (volatile signed __int32 **)&v85 + 1); /*0x410363*/
        sub_408340(v100, (int)"xinghao", &v95); /*0x410376*/
        sub_408340(v100, (int)"filename", (volatile signed __int32 **)&Str); /*0x410389*/
        sub_408340(v100, (int)"wenjian", &v87); /*0x41039c*/
        sub_408340(v100, (int)"createdDate", (volatile signed __int32 **)&String); /*0x4103af*/
        memset((void *)(*((_DWORD *)this + 131) + 2), 255, 0x20000u); /*0x4103c8*/
        v48 = v87; /*0x4103cd*/
        v49 = *((_DWORD *)v87 - 3); /*0x4103d1*/
        if ( *((int *)v87 - 1) > 1 ) /*0x4103db*/
        {
          sub_401350(&v87, *((_DWORD *)v87 - 3)); /*0x4103e4*/
          v48 = v87; /*0x4103e9*/
        }
        v50 = sub_412500(v48, v49, *((_DWORD *)this + 131) + 2); /*0x4103fd*/
        v51 = Str; /*0x410408*/
        **((_WORD **)this + 131) = v50; /*0x41040c*/
        *((_DWORD *)this + 144) = 1; /*0x41040f*/
        *((_DWORD *)this + 147) = 0; /*0x410419*/
        if ( *((int *)v51 - 3) < 0 || (v52 = _mbsstr(v51, "xbin")) == 0 || v52 - v51 == -1 ) /*0x41043d*/
        {
          if ( *((int *)v51 - 3) >= 0 ) /*0x41044e*/
          {
            v53 = _mbsstr(v51, "fbin"); /*0x410456*/
            if ( v53 && v53 - v51 != -1 ) /*0x410467*/
              *((_DWORD *)this + 147) = 1; /*0x410469*/
            if ( *((int *)v51 - 3) >= 0 ) /*0x410476*/
            {
              v54 = _mbsstr(v51, "mbin"); /*0x41047e*/
              if ( v54 ) /*0x410488*/
              {
                if ( v54 - v51 != -1 ) /*0x41048f*/
                  *((_DWORD *)this + 147) = 2; /*0x410491*/
              }
            }
          }
          *((_DWORD *)this + 145) = 0; /*0x41049b*/
        }
        else
        {
          *((_DWORD *)this + 145) = 1; /*0x41043f*/
        }
        HIDWORD(v79[0]) = sub_40E9F0((unsigned __int16 **)this); /*0x4104a8*/
        *((_DWORD *)this + 146) = HIDWORD(v79[0]); /*0x4104b2*/
        sub_4110F0(0, HIDWORD(v79[0])); /*0x4104b8*/
        unknown_libname_16(1); /*0x4104c1*/
        sub_411160(0); /*0x4104c9*/
        CWnd::EnableWindow((CWnd *)((char *)this + 116), 1); /*0x4104d3*/
        v55 = (_DWORD *)((char *)this + 596); /*0x4104d8*/
        if ( *((_DWORD *)this + 150) ) /*0x4104de*/
        {
          v56 = sub_402000(v55); /*0x4104ea*/
          sub_403480(&v81, (char *)&byte_454F88, *(_DWORD *)ArgList, v56); /*0x4104ff*/
          v79[0] = v85; /*0x41051c*/
          if ( a2 == 32 ) /*0x41051d*/
            sub_403480(&v80, byte_454EE0, v79[0]); /*0x410524*/
          else
            sub_403480(&v80, (char *)&byte_454ECC, v79[0]); /*0x41052c*/
          sub_403480(&v88, (char *)&byte_454EBC, v51); /*0x41053f*/
          v57 = String; /*0x410544*/
          if ( *((int *)String - 1) > 1 ) /*0x41054f*/
          {
            sub_401350(&String, *((_DWORD *)String - 3)); /*0x410559*/
            v57 = String; /*0x41055e*/
          }
          Time = _atoi64(v57) / 1000; /*0x41057e*/
          v58 = _localtime64(&Time); /*0x410586*/
          sub_403480( /*0x4105b2*/
            &v90,
            (char *)&byte_454E9C,
            v58->tm_year + 1900,
            v58->tm_mon + 1,
            v58->tm_mday,
            v58->tm_hour,
            v58->tm_min,
            v58->tm_sec);
          v59 = sub_406B30(&v94, (void **)&v81, (void **)&v80); /*0x4105c9*/
          LOBYTE(v102) = 19; /*0x4105dc*/
          v60 = sub_406B30(&v93, (void **)v59, (void **)&v88); /*0x4105e4*/
          LOBYTE(v102) = 20; /*0x4105f7*/
          v61 = sub_406B30(&v86, (void **)v60, (void **)&v90); /*0x4105ff*/
          LOBYTE(v102) = 21; /*0x41060c*/
          sub_4033C0((volatile signed __int32 **)&v83, (char **)v61); /*0x410614*/
          sub_402020(&v86); /*0x41061d*/
          sub_402020(&v93); /*0x410626*/
          LOBYTE(v102) = 16; /*0x41062f*/
          sub_402020(&v94); /*0x410637*/
          v62 = v83; /*0x41063c*/
          CWnd::SetWindowTextA((CWnd *)((char *)this + 412), v83); /*0x410647*/
          CWnd::MessageBoxA(this, byte_454E8C, byte_454FB0, 0x30u); /*0x410658*/
        }
        else
        {
          v63 = (const char *)sub_402000(v55); /*0x41065d*/
          sub_403480(&v81, "Model:%s [%s]\r\n", *(const char **)ArgList, v63); /*0x410672*/
          v79[0] = v85; /*0x41068f*/
          if ( a2 == 32 ) /*0x410690*/
            sub_403480(&v80, "Version:%s-->%s\r\n", v79[0]); /*0x410697*/
          else
            sub_403480(&v80, "Test:%s-->%s\r\n", v79[0]); /*0x41069f*/
          sub_403480(&v88, "File:%s\r\n", (const char *)v51); /*0x4106b2*/
          v57 = String; /*0x4106b7*/
          if ( *((int *)String - 1) > 1 ) /*0x4106c2*/
          {
            sub_401350(&String, *((_DWORD *)String - 3)); /*0x4106cc*/
            v57 = String; /*0x4106d1*/
          }
          Time = _atoi64(v57) / 1000; /*0x4106f1*/
          v64 = _localtime64(&Time); /*0x4106f9*/
          sub_403480( /*0x410725*/
            &v90,
            "Upload:%d-%d-%d %d:%d:%d\r\n",
            v64->tm_year + 1900,
            v64->tm_mon + 1,
            v64->tm_mday,
            v64->tm_hour,
            v64->tm_min,
            v64->tm_sec);
          v65 = sub_406B30(&v86, (void **)&v81, (void **)&v80); /*0x410739*/
          LOBYTE(v102) = 22; /*0x41074c*/
          v66 = sub_406B30(&v93, (void **)v65, (void **)&v88); /*0x410754*/
          LOBYTE(v102) = 23; /*0x41076a*/
          v67 = sub_406B30(&v94, (void **)v66, (void **)&v90); /*0x410772*/
          LOBYTE(v102) = 24; /*0x41077f*/
          sub_4033C0((volatile signed __int32 **)&v83, (char **)v67); /*0x410787*/
          sub_402020(&v94); /*0x410790*/
          sub_402020(&v93); /*0x410799*/
          LOBYTE(v102) = 16; /*0x4107a2*/
          sub_402020(&v86); /*0x4107aa*/
          v62 = v83; /*0x4107af*/
          CWnd::SetWindowTextA((CWnd *)((char *)this + 412), v83); /*0x4107ba*/
          CWnd::MessageBoxA(this, "Online detection successful!", "Online detection", 0x30u); /*0x4107cd*/
        }
        v68 = v90 - 16; /*0x4107d6*/
        LOBYTE(v102) = 15; /*0x4107d9*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v90 - 16 + 12)) <= 0 ) /*0x4107ee*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v68 + 4))(v68); /*0x4107f8*/
        v69 = v88 - 16; /*0x4107fe*/
        LOBYTE(v102) = 14; /*0x410801*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v88 - 16 + 12)) <= 0 ) /*0x410816*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v69 + 4))(v69); /*0x410820*/
        v70 = v81 - 16; /*0x410826*/
        LOBYTE(v102) = 13; /*0x410829*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v81 - 16 + 12)) <= 0 ) /*0x41083e*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v70 + 4))(v70); /*0x410848*/
        v71 = v80 - 16; /*0x41084e*/
        LOBYTE(v102) = 12; /*0x410851*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v80 - 16 + 12)) <= 0 ) /*0x410866*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v71 + 4))(v71); /*0x410870*/
        LOBYTE(v102) = 11; /*0x410875*/
        if ( _InterlockedDecrement((volatile signed __int32 *)v62 - 1) <= 0 ) /*0x41088a*/
          (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v62 - 4) + 4))(*((_DWORD *)v62 - 4), v62 - 16); /*0x410894*/
        LOBYTE(v102) = 10; /*0x410899*/
        if ( _InterlockedDecrement((volatile signed __int32 *)v57 - 1) <= 0 ) /*0x4108ae*/
          (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v57 - 4) + 4))(*((_DWORD *)v57 - 4), v57 - 16); /*0x4108b8*/
        v72 = v95 - 4; /*0x4108be*/
        LOBYTE(v102) = 9; /*0x4108c1*/
        if ( _InterlockedDecrement(v95 - 1) <= 0 ) /*0x4108d6*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v72 + 4))(v72); /*0x4108e0*/
        v73 = v87 - 4; /*0x4108e6*/
        LOBYTE(v102) = 8; /*0x4108e9*/
        if ( _InterlockedDecrement(v87 - 1) <= 0 ) /*0x4108fe*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v73 + 4))(v73); /*0x410908*/
        LOBYTE(v102) = 7; /*0x41090d*/
        if ( _InterlockedDecrement((volatile signed __int32 *)v51 - 1) <= 0 ) /*0x410922*/
          (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v51 - 4) + 4))( /*0x41092c*/
            *((_DWORD *)v51 - 4),
            v51 - 16);
        v74 = HIDWORD(v85) - 16; /*0x410932*/
        LOBYTE(v102) = 6; /*0x410935*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(HIDWORD(v85) - 16 + 12)) <= 0 ) /*0x41094a*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v74 + 4))(v74); /*0x410954*/
        v46 = (volatile signed __int32 *)v91; /*0x410956*/
      }
      else
      {
        CWnd::EnableWindow((CWnd *)((char *)this + 116), 0); /*0x40ffff*/
        v32 = (_DWORD *)((char *)this + 596); /*0x410004*/
        if ( *((_DWORD *)this + 150) ) /*0x41000a*/
        {
          v33 = sub_402000(v32); /*0x410016*/
          sub_403480(&v81, (char *)&byte_454F88, *(_DWORD *)ArgList, v33); /*0x41002b*/
          if ( a2 == 32 ) /*0x41003b*/
            sub_403480(&v80, (char *)&byte_454F64, byte_454F74); /*0x41004c*/
          else
            sub_403480(&v80, (char *)&byte_454F64, byte_454F50); /*0x41005d*/
          v34 = sub_406B30(&v86, (void **)&v81, (void **)&v80); /*0x410074*/
          LOBYTE(v102) = 17; /*0x410081*/
          sub_4033C0((volatile signed __int32 **)&v83, (char **)v34); /*0x410089*/
          LOBYTE(v102) = 16; /*0x410092*/
          sub_402020(&v86); /*0x41009a*/
          v35 = v83; /*0x41009f*/
          CWnd::SetWindowTextA((CWnd *)((char *)this + 412), v83); /*0x4100aa*/
          HIDWORD(v79[0]) = 16; /*0x4100b7*/
          if ( a2 == 32 ) /*0x4100c0*/
            CWnd::MessageBoxA(this, byte_454F74, byte_454FB0, HIDWORD(v79[0])); /*0x4100c7*/
          else
            CWnd::MessageBoxA(this, byte_454F50, byte_454FB0, HIDWORD(v79[0])); /*0x4100d1*/
        }
        else
        {
          v36 = (const char *)sub_402000(v32); /*0x4100d6*/
          sub_403480(&v81, "Model:%s [%s]\r\n", *(const char **)ArgList, v36); /*0x4100eb*/
          if ( a2 == 32 ) /*0x4100fb*/
            sub_403480(&v80, "Version:%s\r\n", "No firmware detected!"); /*0x41010c*/
          else
            sub_403480(&v80, "Version:%s\r\n", "No test firmware detected!"); /*0x41011d*/
          v37 = sub_406B30(&v86, (void **)&v81, (void **)&v80); /*0x410134*/
          LOBYTE(v102) = 18; /*0x410141*/
          sub_4033C0((volatile signed __int32 **)&v83, (char **)v37); /*0x410149*/
          LOBYTE(v102) = 16; /*0x410152*/
          sub_402020(&v86); /*0x41015a*/
          v35 = v83; /*0x41015f*/
          CWnd::SetWindowTextA((CWnd *)((char *)this + 412), v83); /*0x41016a*/
          HIDWORD(v79[0]) = 16; /*0x410177*/
          if ( a2 == 32 ) /*0x410180*/
            CWnd::MessageBoxA(this, "No firmware detected!", "Online detection", HIDWORD(v79[0])); /*0x410187*/
          else
            CWnd::MessageBoxA(this, "No test firmware detected!", "Online detection", HIDWORD(v79[0])); /*0x41018e*/
        }
        LOBYTE(v102) = 15; /*0x410196*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v28 - 16 + 12)) <= 0 ) /*0x4101ab*/
          (*(void (__thiscall **)(_DWORD, int))(**(_DWORD **)(v28 - 16) + 4))(*(_DWORD *)(v28 - 16), v28 - 16); /*0x4101b5*/
        v38 = v88 - 16; /*0x4101bb*/
        LOBYTE(v102) = 14; /*0x4101be*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v88 - 16 + 12)) <= 0 ) /*0x4101d3*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v38 + 4))(v38); /*0x4101dd*/
        v39 = v81 - 16; /*0x4101e3*/
        LOBYTE(v102) = 13; /*0x4101e6*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v81 - 16 + 12)) <= 0 ) /*0x4101fb*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v39 + 4))(v39); /*0x410205*/
        v40 = v80 - 16; /*0x41020b*/
        LOBYTE(v102) = 12; /*0x41020e*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(v80 - 16 + 12)) <= 0 ) /*0x410223*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v40 + 4))(v40); /*0x41022d*/
        LOBYTE(v102) = 11; /*0x410232*/
        if ( _InterlockedDecrement((volatile signed __int32 *)v35 - 1) <= 0 ) /*0x410247*/
          (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v35 - 4) + 4))(*((_DWORD *)v35 - 4), v35 - 16); /*0x410251*/
        v41 = String - 16; /*0x410257*/
        LOBYTE(v102) = 10; /*0x41025a*/
        if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x41026f*/
          (*(void (__stdcall **)(char *))(**(_DWORD **)v41 + 4))(v41); /*0x410279*/
        v42 = v95 - 4; /*0x41027f*/
        LOBYTE(v102) = 9; /*0x410282*/
        if ( _InterlockedDecrement(v95 - 1) <= 0 ) /*0x410297*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v42 + 4))(v42); /*0x4102a1*/
        v43 = v87 - 4; /*0x4102a7*/
        LOBYTE(v102) = 8; /*0x4102aa*/
        if ( _InterlockedDecrement(v87 - 1) <= 0 ) /*0x4102bf*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v43 + 4))(v43); /*0x4102c9*/
        v44 = Str - 16; /*0x4102cf*/
        LOBYTE(v102) = 7; /*0x4102d2*/
        if ( _InterlockedDecrement((volatile signed __int32 *)Str - 1) <= 0 ) /*0x4102e7*/
          (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v44 + 4))(v44); /*0x4102f1*/
        v45 = HIDWORD(v85) - 16; /*0x4102f7*/
        LOBYTE(v102) = 6; /*0x4102fa*/
        if ( _InterlockedDecrement((volatile signed __int32 *)(HIDWORD(v85) - 16 + 12)) <= 0 ) /*0x41030f*/
          (*(void (__stdcall **)(int))(**(_DWORD **)v45 + 4))(v45); /*0x410319*/
        v46 = (volatile signed __int32 *)(v92 - 16); /*0x41031f*/
      }
      LOBYTE(v102) = 5; /*0x410960*/
      if ( _InterlockedDecrement(v46 + 3) <= 0 ) /*0x41096f*/
        (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v46 + 4))(v46); /*0x410979*/
      LOBYTE(v102) = 4; /*0x41097f*/
      sub_408380(v100); /*0x410987*/
      LOBYTE(v102) = 3; /*0x410993*/
      sub_408380(v101); /*0x41099b*/
      v75 = Str1 - 16; /*0x4109a4*/
      LOBYTE(v102) = 2; /*0x4109ad*/
      if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x4109bc*/
        (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v75 + 4))(v75); /*0x4109c6*/
      v76 = v85 - 16; /*0x4109cc*/
      LOBYTE(v102) = 1; /*0x4109d5*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v85 - 16 + 12)) <= 0 ) /*0x4109e4*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v76 + 4))(v76); /*0x4109ee*/
      v77 = *(_DWORD *)ArgList - 16; /*0x4109f4*/
      LOBYTE(v102) = 0; /*0x4109fd*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(*(_DWORD *)ArgList - 16 + 12)) <= 0 ) /*0x410a0c*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v77 + 4))(v77); /*0x410a16*/
      v78 = v99; /*0x410a18*/
      v102 = -1; /*0x410a22*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v99 + 12)) <= 0 ) /*0x410a30*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v78 + 4))(v78); /*0x410a3a*/
    }
    else
    {
      CWnd::EnableWindow((CWnd *)((char *)this + 116), 0); /*0x40fc65*/
      v13 = (CWnd *)((char *)this + 412); /*0x40fc6a*/
      if ( *((_DWORD *)this + 150) ) /*0x40fc70*/
      {
        CWnd::SetWindowTextA(v13, byte_45495C); /*0x40fc7d*/
        CWnd::MessageBoxA(this, byte_45495C, byte_454FB0, 0x10u); /*0x40fc8e*/
      }
      else
      {
        CWnd::SetWindowTextA(v13, "Server no returned!"); /*0x40fc95*/
        CWnd::MessageBoxA(this, "Server no returned!", "Online detection", 0x10u); /*0x40fca8*/
      }
      v14 = Str1 - 16; /*0x40fcb1*/
      LOBYTE(v102) = 2; /*0x40fcb4*/
      if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x40fcc9*/
        (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v14 + 4))(v14); /*0x40fcd3*/
      v15 = v85 - 16; /*0x40fcd9*/
      LOBYTE(v102) = 1; /*0x40fcdc*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v85 - 16 + 12)) <= 0 ) /*0x40fcf1*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v15 + 4))(v15); /*0x40fcfb*/
      v16 = *(_DWORD *)ArgList - 16; /*0x40fd01*/
      LOBYTE(v102) = 0; /*0x40fd04*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(*(_DWORD *)ArgList - 16 + 12)) <= 0 ) /*0x40fd19*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v16 + 4))(v16); /*0x40fd23*/
      v102 = -1; /*0x40fd25*/
      if ( _InterlockedDecrement(v11 + 3) <= 0 ) /*0x40fd3d*/
        (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v11 + 4))(v11); /*0x40fd4b*/
    }
  }
  else
  {
    v3 = (CWnd *)((char *)this + 412); /*0x40fab9*/
    if ( *((_DWORD *)this + 150) ) /*0x40fabf*/
      CWnd::SetWindowTextA(v3, &byte_455014); /*0x40facc*/
    else
      CWnd::SetWindowTextA(v3, "Please select the servo!"); /*0x40fadb*/
  }
}