// rea decompile_all
// name: sub_40A830
// address: 0x40a830
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int *__thiscall sub_40A830(int *this, struct CWnd *a2)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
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
  HMODULE StringResourceHandle; // eax
  HMODULE v27; // eax
  HMODULE v28; // eax
  HMODULE v29; // eax
  HMODULE v30; // eax
  HMODULE v31; // eax
  HMODULE v32; // eax
  HMODULE v33; // eax
  HMODULE v34; // eax
  HMODULE v35; // eax
  HMODULE v36; // eax
  HMODULE v37; // eax
  HMODULE v38; // eax
  HMODULE v39; // eax
  HMODULE v40; // eax
  HMODULE v41; // eax
  HMODULE v42; // eax
  HMODULE v43; // eax
  HMODULE v44; // eax
  HMODULE v45; // eax
  HMODULE v46; // eax
  HMODULE v47; // eax
  HMODULE v48; // eax

  CDialog::CDialog((CDialog *)this, 0x67u, a2); /*0x40a862*/
  *this = (int)&CServoPG::`vftable'; /*0x40a872*/
  CWnd::CWnd((CWnd *)(this + 29)); /*0x40a878*/
  *(this + 29) = (int)&off_45424C; /*0x40a87d*/
  `eh vector constructor iterator'( /*0x40a8a0*/
    this + 56,
    4u,
    2286,
    (void (__thiscall *)(void *))sub_402200,
    (void (__thiscall *)(void *))sub_402020);
  v3 = sub_4200D6(); /*0x40a8aa*/
  if ( !v3 ) /*0x40a8b8*/
    sub_4010C0(-2147467259); /*0x40a8bf*/
  *(this + 3001) = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x40a8d0*/
  v4 = sub_4200D6(); /*0x40a8db*/
  if ( !v4 ) /*0x40a8e9*/
    sub_4010C0(-2147467259); /*0x40a8f0*/
  *(this + 3002) = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x40a901*/
  v5 = sub_4200D6(); /*0x40a90c*/
  if ( !v5 ) /*0x40a91a*/
    sub_4010C0(-2147467259); /*0x40a921*/
  *(this + 3003) = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x40a932*/
  v6 = sub_4200D6(); /*0x40a93d*/
  if ( !v6 ) /*0x40a94b*/
    sub_4010C0(-2147467259); /*0x40a952*/
  *(this + 3004) = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x40a963*/
  v7 = sub_4200D6(); /*0x40a96e*/
  if ( !v7 ) /*0x40a97c*/
    sub_4010C0(-2147467259); /*0x40a983*/
  *(this + 3005) = (*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16; /*0x40a994*/
  v8 = sub_4200D6(); /*0x40a99f*/
  if ( !v8 ) /*0x40a9ad*/
    sub_4010C0(-2147467259); /*0x40a9b4*/
  *(this + 3006) = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x40a9c5*/
  v9 = sub_4200D6(); /*0x40a9d0*/
  if ( !v9 ) /*0x40a9de*/
    sub_4010C0(-2147467259); /*0x40a9e5*/
  *(this + 3007) = (*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16; /*0x40a9f6*/
  v10 = sub_4200D6(); /*0x40aa01*/
  if ( !v10 ) /*0x40aa0f*/
    sub_4010C0(-2147467259); /*0x40aa16*/
  *(this + 3008) = (*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16; /*0x40aa27*/
  v11 = sub_4200D6(); /*0x40aa32*/
  if ( !v11 ) /*0x40aa40*/
    sub_4010C0(-2147467259); /*0x40aa47*/
  *(this + 3009) = (*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16; /*0x40aa58*/
  v12 = sub_4200D6(); /*0x40aa63*/
  if ( !v12 ) /*0x40aa71*/
    sub_4010C0(-2147467259); /*0x40aa78*/
  *(this + 3010) = (*(int (__thiscall **)(int))(*(_DWORD *)v12 + 12))(v12) + 16; /*0x40aa89*/
  v13 = sub_4200D6(); /*0x40aa94*/
  if ( !v13 ) /*0x40aaa2*/
    sub_4010C0(-2147467259); /*0x40aaa9*/
  *(this + 3011) = (*(int (__thiscall **)(int))(*(_DWORD *)v13 + 12))(v13) + 16; /*0x40aaba*/
  v14 = sub_4200D6(); /*0x40aac5*/
  if ( !v14 ) /*0x40aad3*/
    sub_4010C0(-2147467259); /*0x40aada*/
  *(this + 3012) = (*(int (__thiscall **)(int))(*(_DWORD *)v14 + 12))(v14) + 16; /*0x40aaeb*/
  v15 = sub_4200D6(); /*0x40aaf6*/
  if ( !v15 ) /*0x40ab04*/
    sub_4010C0(-2147467259); /*0x40ab0b*/
  *(this + 3013) = (*(int (__thiscall **)(int))(*(_DWORD *)v15 + 12))(v15) + 16; /*0x40ab1c*/
  v16 = sub_4200D6(); /*0x40ab27*/
  if ( !v16 ) /*0x40ab35*/
    sub_4010C0(-2147467259); /*0x40ab3c*/
  *(this + 3014) = (*(int (__thiscall **)(int))(*(_DWORD *)v16 + 12))(v16) + 16; /*0x40ab4d*/
  v17 = sub_4200D6(); /*0x40ab58*/
  if ( !v17 ) /*0x40ab66*/
    sub_4010C0(-2147467259); /*0x40ab6d*/
  *(this + 3015) = (*(int (__thiscall **)(int))(*(_DWORD *)v17 + 12))(v17) + 16; /*0x40ab7e*/
  v18 = sub_4200D6(); /*0x40ab89*/
  if ( !v18 ) /*0x40ab97*/
    sub_4010C0(-2147467259); /*0x40ab9e*/
  *(this + 3016) = (*(int (__thiscall **)(int))(*(_DWORD *)v18 + 12))(v18) + 16; /*0x40abaf*/
  v19 = sub_4200D6(); /*0x40abba*/
  if ( !v19 ) /*0x40abc8*/
    sub_4010C0(-2147467259); /*0x40abcf*/
  *(this + 3017) = (*(int (__thiscall **)(int))(*(_DWORD *)v19 + 12))(v19) + 16; /*0x40abe0*/
  v20 = sub_4200D6(); /*0x40abeb*/
  if ( !v20 ) /*0x40abf9*/
    sub_4010C0(-2147467259); /*0x40ac00*/
  *(this + 3018) = (*(int (__thiscall **)(int))(*(_DWORD *)v20 + 12))(v20) + 16; /*0x40ac11*/
  v21 = sub_4200D6(); /*0x40ac1c*/
  if ( !v21 ) /*0x40ac2a*/
    sub_4010C0(-2147467259); /*0x40ac31*/
  *(this + 3019) = (*(int (__thiscall **)(int))(*(_DWORD *)v21 + 12))(v21) + 16; /*0x40ac42*/
  v22 = sub_4200D6(); /*0x40ac4d*/
  if ( !v22 ) /*0x40ac5b*/
    sub_4010C0(-2147467259); /*0x40ac62*/
  *(this + 3020) = (*(int (__thiscall **)(int))(*(_DWORD *)v22 + 12))(v22) + 16; /*0x40ac73*/
  v23 = sub_4200D6(); /*0x40ac7e*/
  if ( !v23 ) /*0x40ac8c*/
    sub_4010C0(-2147467259); /*0x40ac93*/
  *(this + 3021) = (*(int (__thiscall **)(int))(*(_DWORD *)v23 + 12))(v23) + 16; /*0x40aca4*/
  v24 = sub_4200D6(); /*0x40acb5*/
  if ( !v24 ) /*0x40acc3*/
    sub_4010C0(-2147467259); /*0x40acca*/
  *(this + 3022) = (*(int (__thiscall **)(int))(*(_DWORD *)v24 + 12))(v24) + 16; /*0x40acdb*/
  v25 = sub_4200D6(); /*0x40ace9*/
  if ( !v25 ) /*0x40acf7*/
    sub_4010C0(-2147467259); /*0x40acfe*/
  *(this + 3023) = (*(int (__thiscall **)(int))(*(_DWORD *)v25 + 12))(v25) + 16; /*0x40ad0f*/
  *(this + 2981) = -1; /*0x40ad1e*/
  *(this + 2982) = 0; /*0x40ad24*/
  *(this + 2984) = -1; /*0x40ad2a*/
  *(this + 2983) = 0; /*0x40ad30*/
  *(this + 2985) = 0; /*0x40ad36*/
  StringResourceHandle = AfxFindStringResourceHandle(0x9Eu); /*0x40ad3c*/
  if ( StringResourceHandle ) /*0x40ad43*/
    sub_402E30(this + 3001, StringResourceHandle, 0x9Eu); /*0x40ad51*/
  v27 = AfxFindStringResourceHandle(0xA4u); /*0x40ad5b*/
  if ( v27 ) /*0x40ad62*/
    sub_402E30(this + 3002, v27, 0xA4u); /*0x40ad70*/
  v28 = AfxFindStringResourceHandle(0xA7u); /*0x40ad7a*/
  if ( v28 ) /*0x40ad81*/
    sub_402E30(this + 3003, v28, 0xA7u); /*0x40ad8f*/
  v29 = AfxFindStringResourceHandle(0xA8u); /*0x40ad99*/
  if ( v29 ) /*0x40ada0*/
    sub_402E30(this + 3004, v29, 0xA8u); /*0x40adae*/
  v30 = AfxFindStringResourceHandle(0xA9u); /*0x40adb8*/
  if ( v30 ) /*0x40adbf*/
    sub_402E30(this + 3005, v30, 0xA9u); /*0x40adcd*/
  v31 = AfxFindStringResourceHandle(0xAAu); /*0x40add7*/
  if ( v31 ) /*0x40adde*/
    sub_402E30(this + 3006, v31, 0xAAu); /*0x40adec*/
  v32 = AfxFindStringResourceHandle(0xABu); /*0x40adf6*/
  if ( v32 ) /*0x40adfd*/
    sub_402E30(this + 3007, v32, 0xABu); /*0x40ae0b*/
  v33 = AfxFindStringResourceHandle(0xAFu); /*0x40ae15*/
  if ( v33 ) /*0x40ae1c*/
    sub_402E30(this + 3008, v33, 0xAFu); /*0x40ae2a*/
  v34 = AfxFindStringResourceHandle(0xAEu); /*0x40ae34*/
  if ( v34 ) /*0x40ae3b*/
    sub_402E30(this + 3009, v34, 0xAEu); /*0x40ae49*/
  v35 = AfxFindStringResourceHandle(0xB1u); /*0x40ae53*/
  if ( v35 ) /*0x40ae5a*/
    sub_402E30(this + 3010, v35, 0xB1u); /*0x40ae68*/
  v36 = AfxFindStringResourceHandle(0xB2u); /*0x40ae72*/
  if ( v36 ) /*0x40ae79*/
    sub_402E30(this + 3011, v36, 0xB2u); /*0x40ae87*/
  v37 = AfxFindStringResourceHandle(0xB0u); /*0x40ae91*/
  if ( v37 ) /*0x40ae98*/
    sub_402E30(this + 3012, v37, 0xB0u); /*0x40aea6*/
  v38 = AfxFindStringResourceHandle(0xACu); /*0x40aeb0*/
  if ( v38 ) /*0x40aeb7*/
    sub_402E30(this + 3013, v38, 0xACu); /*0x40aec5*/
  v39 = AfxFindStringResourceHandle(0xADu); /*0x40aecf*/
  if ( v39 ) /*0x40aed6*/
    sub_402E30(this + 3014, v39, 0xADu); /*0x40aee4*/
  v40 = AfxFindStringResourceHandle(0xB5u); /*0x40aeee*/
  if ( v40 ) /*0x40aef5*/
    sub_402E30(this + 3015, v40, 0xB5u); /*0x40af03*/
  v41 = AfxFindStringResourceHandle(0xA5u); /*0x40af0d*/
  if ( v41 ) /*0x40af14*/
    sub_402E30(this + 3016, v41, 0xA5u); /*0x40af22*/
  v42 = AfxFindStringResourceHandle(0xB6u); /*0x40af2c*/
  if ( v42 ) /*0x40af33*/
    sub_402E30(this + 3017, v42, 0xB6u); /*0x40af41*/
  v43 = AfxFindStringResourceHandle(0xB7u); /*0x40af4b*/
  if ( v43 ) /*0x40af52*/
    sub_402E30(this + 3018, v43, 0xB7u); /*0x40af60*/
  v44 = AfxFindStringResourceHandle(0xC1u); /*0x40af6a*/
  if ( v44 ) /*0x40af71*/
    sub_402E30(this + 3019, v44, 0xC1u); /*0x40af7f*/
  v45 = AfxFindStringResourceHandle(0xC2u); /*0x40af89*/
  if ( v45 ) /*0x40af90*/
    sub_402E30(this + 3020, v45, 0xC2u); /*0x40af9e*/
  v46 = AfxFindStringResourceHandle(0xC6u); /*0x40afa8*/
  if ( v46 ) /*0x40afaf*/
    sub_402E30(this + 3021, v46, 0xC6u); /*0x40afbd*/
  v47 = AfxFindStringResourceHandle(0xBEu); /*0x40afc7*/
  if ( v47 ) /*0x40afce*/
    sub_402E30(this + 3022, v47, 0xBEu); /*0x40afd8*/
  v48 = AfxFindStringResourceHandle(0xD3u); /*0x40afe2*/
  if ( v48 ) /*0x40afe9*/
    sub_402E30(this + 3023, v48, 0xD3u); /*0x40aff3*/
  return this; /*0x40affa*/
}