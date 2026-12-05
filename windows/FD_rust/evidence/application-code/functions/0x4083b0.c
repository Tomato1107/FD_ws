// rea decompile_all
// name: sub_4083B0
// address: 0x4083b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4083B0(void *this)
{
  int *v1; // ebp
  volatile signed __int32 *v2; // eax
  volatile signed __int32 *v3; // ecx
  int v4; // esi
  int v5; // eax
  volatile signed __int32 *v6; // eax
  volatile signed __int32 *v7; // eax
  volatile signed __int32 *v8; // eax
  volatile signed __int32 *v9; // eax
  int v10; // eax
  int v11; // ecx
  volatile signed __int32 *v12; // eax
  int v13; // esi
  _DWORD *v14; // edi
  _DWORD *v15; // ebx
  volatile signed __int32 *v16; // eax
  void **v17; // eax
  int *v18; // eax
  int *v19; // eax
  int *v20; // eax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  volatile signed __int32 *v24; // eax
  void **v25; // eax
  int *v26; // eax
  int *v27; // eax
  int *v28; // eax
  int v29; // eax
  int v30; // eax
  int v31; // eax
  volatile signed __int32 *v32; // eax
  int v33; // ecx
  int v34; // eax
  int v35; // edx
  int v36; // eax
  int v37; // edx
  int v38; // edi
  _DWORD *v39; // edi
  volatile signed __int32 *v41[6]; // [esp-4h] [ebp-58h] BYREF
  int v42; // [esp+14h] [ebp-40h]
  int v43; // [esp+18h] [ebp-3Ch]
  _DWORD *v44; // [esp+1Ch] [ebp-38h]
  int v45; // [esp+20h] [ebp-34h]
  int v46; // [esp+24h] [ebp-30h]
  int v47; // [esp+28h] [ebp-2Ch] BYREF
  int v48; // [esp+2Ch] [ebp-28h] BYREF
  int v49; // [esp+30h] [ebp-24h] BYREF
  volatile signed __int32 **v50; // [esp+34h] [ebp-20h] BYREF
  int v51; // [esp+38h] [ebp-1Ch] BYREF
  int v52; // [esp+3Ch] [ebp-18h] BYREF
  int v53; // [esp+40h] [ebp-14h] BYREF
  volatile signed __int32 *v54; // [esp+44h] [ebp-10h] BYREF
  int v55; // [esp+50h] [ebp-4h]

  v47 = (int)this; /*0x4083d7*/
  v1 = 0; /*0x4083db*/
  AfxEnableControlContainer(0); /*0x4083de*/
  v43 = 1; /*0x4083ea*/
  v2 = (volatile signed __int32 *)operator new(0x68u); /*0x4083ee*/
  v54 = v2; /*0x4083f6*/
  v55 = 0; /*0x4083fa*/
  if ( v2 ) /*0x408400*/
  {
    v4 = sub_416580(v2); /*0x408409*/
    v42 = v4; /*0x40840b*/
  }
  else
  {
    v42 = 0; /*0x408411*/
    v4 = 0; /*0x408415*/
  }
  v41[0] = v3; /*0x408417*/
  v50 = v41; /*0x40841a*/
  v55 = -1; /*0x408426*/
  sub_404510(v41, "Langu"); /*0x40842a*/
  v5 = sub_4166F0((LPCSTR)v41[0]); /*0x408431*/
  if ( v5 == -1 ) /*0x408438*/
  {
    if ( GetUserDefaultLangID() != 2052 ) /*0x408460*/
    {
      SetThreadUILanguage(0x409u); /*0x408467*/
      v43 = 0; /*0x40846d*/
    }
  }
  else if ( v5 == 1 ) /*0x40843c*/
  {
    v43 = 0; /*0x408443*/
    SetThreadUILanguage(0x409u); /*0x408447*/
  }
  sub_416F20(v4); /*0x408473*/
  v6 = (volatile signed __int32 *)operator new(0x20u); /*0x40847a*/
  v54 = v6; /*0x408482*/
  v55 = 1; /*0x408486*/
  if ( v6 ) /*0x40848c*/
    v44 = sub_407F50(v6); /*0x408495*/
  else
    v44 = 0; /*0x40849b*/
  v55 = -1; /*0x4084a1*/
  v7 = (volatile signed __int32 *)operator new(0x10u); /*0x4084a5*/
  v54 = v7; /*0x4084ad*/
  v55 = 2; /*0x4084b1*/
  if ( v7 ) /*0x4084bb*/
    v45 = sub_416110(v7); /*0x4084c4*/
  else
    v45 = 0; /*0x4084ca*/
  v55 = -1; /*0x4084d0*/
  v8 = (volatile signed __int32 *)operator new(0x5Cu); /*0x4084d4*/
  v54 = v8; /*0x4084dc*/
  v55 = 3; /*0x4084e0*/
  if ( v8 ) /*0x4084ea*/
    v46 = sub_412FC0(v8); /*0x4084f3*/
  else
    v46 = 0; /*0x4084f9*/
  v55 = -1; /*0x408502*/
  v9 = (volatile signed __int32 *)operator new(0x41Cu); /*0x408506*/
  v54 = v9; /*0x40850e*/
  v55 = 4; /*0x408512*/
  if ( v9 ) /*0x40851c*/
    v10 = sub_415660(v9); /*0x408520*/
  else
    v10 = 0; /*0x408527*/
  v11 = v46; /*0x40852d*/
  *(_DWORD *)(v45 + 8) = v10; /*0x408531*/
  v41[0] = (volatile signed __int32 *)3628; /*0x408534*/
  v55 = -1; /*0x408539*/
  *(_DWORD *)(v11 + 88) = v10; /*0x40853d*/
  v12 = (volatile signed __int32 *)operator new((size_t)v41[0]); /*0x408540*/
  v54 = v12; /*0x408548*/
  v55 = 5; /*0x40854c*/
  if ( v12 ) /*0x408556*/
    v13 = sub_4074D0((int)v12, 0); /*0x408560*/
  else
    v13 = 0; /*0x408564*/
  v55 = -1; /*0x40856b*/
  v54 = (volatile signed __int32 *)operator new(0x2F40u); /*0x408577*/
  v55 = 6; /*0x40857b*/
  if ( v54 ) /*0x408585*/
    v14 = (_DWORD *)sub_40A830(0); /*0x40858f*/
  else
    v14 = 0; /*0x408593*/
  v55 = -1; /*0x40859a*/
  v54 = (volatile signed __int32 *)operator new(0x6B4u); /*0x4085a6*/
  v55 = 7; /*0x4085aa*/
  if ( v54 ) /*0x4085b4*/
    v15 = (_DWORD *)sub_40F5B0(0); /*0x4085be*/
  else
    v15 = 0; /*0x4085c2*/
  v55 = -1; /*0x4085c9*/
  v16 = (volatile signed __int32 *)operator new(0x680u); /*0x4085d1*/
  v54 = v16; /*0x4085d9*/
  v55 = 8; /*0x4085dd*/
  if ( v16 ) /*0x4085e7*/
    v1 = sub_4034A0((int *)v16, 0); /*0x4085f1*/
  v55 = -1; /*0x4085fb*/
  *(_DWORD *)(v47 + 32) = v13; /*0x408603*/
  if ( !sub_417500(v41[1], v41[2]) ) /*0x408606*/
  {
    v41[0] = (volatile signed __int32 *)"FT SCServo Debug V1.9.8.5"; /*0x408613*/
    if ( v43 ) /*0x40861c*/
    {
      v17 = (void **)sub_404510((volatile signed __int32 **)&v50, (char *)v41[0]); /*0x408626*/
      v55 = 9; /*0x408636*/
      v18 = sub_4081D0(&v49, v17, "("); /*0x40863e*/
      LOBYTE(v55) = 10; /*0x40864e*/
      v19 = sub_4081D0(&v48, (void **)v18, byte_45423C); /*0x408653*/
      LOBYTE(v55) = 11; /*0x408663*/
      v20 = sub_4081D0(&v47, (void **)v19, ")"); /*0x408668*/
      LOBYTE(v55) = 12; /*0x408677*/
      sub_4033C0((volatile signed __int32 **)(v13 + 3624), (char **)v20); /*0x40867c*/
      v21 = v47 - 16; /*0x408685*/
      LOBYTE(v55) = 11; /*0x408688*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v47 - 16 + 12)) <= 0 ) /*0x40869a*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v21 + 4))(v21); /*0x4086a4*/
      v22 = v48 - 16; /*0x4086aa*/
      LOBYTE(v55) = 10; /*0x4086ad*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v48 - 16 + 12)) <= 0 ) /*0x4086bf*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v22 + 4))(v22); /*0x4086c9*/
      v23 = v49 - 16; /*0x4086cf*/
      LOBYTE(v55) = 9; /*0x4086d2*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v49 - 16 + 12)) <= 0 ) /*0x4086e4*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v23 + 4))(v23); /*0x4086ee*/
      v24 = (volatile signed __int32 *)v50; /*0x4086f0*/
    }
    else
    {
      v25 = (void **)sub_404510(&v54, (char *)v41[0]); /*0x4086fd*/
      v55 = 13; /*0x40870d*/
      v26 = sub_4081D0(&v53, v25, "("); /*0x408715*/
      LOBYTE(v55) = 14; /*0x408725*/
      v27 = sub_4081D0(&v52, (void **)v26, "offline"); /*0x40872a*/
      LOBYTE(v55) = 15; /*0x40873a*/
      v28 = sub_4081D0(&v51, (void **)v27, ")"); /*0x40873f*/
      LOBYTE(v55) = 16; /*0x40874e*/
      sub_4033C0((volatile signed __int32 **)(v13 + 3624), (char **)v28); /*0x408753*/
      v29 = v51 - 16; /*0x40875c*/
      LOBYTE(v55) = 15; /*0x40875f*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v51 - 16 + 12)) <= 0 ) /*0x408771*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v29 + 4))(v29); /*0x40877b*/
      v30 = v52 - 16; /*0x408781*/
      LOBYTE(v55) = 14; /*0x408784*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v52 - 16 + 12)) <= 0 ) /*0x408796*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v30 + 4))(v30); /*0x4087a0*/
      v31 = v53 - 16; /*0x4087a6*/
      LOBYTE(v55) = 13; /*0x4087a9*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v53 - 16 + 12)) <= 0 ) /*0x4087bb*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v31 + 4))(v31); /*0x4087c5*/
      v24 = v54; /*0x4087c7*/
    }
    v32 = v24 - 4; /*0x4087cb*/
    v55 = -1; /*0x4087d4*/
    if ( _InterlockedDecrement(v32 + 3) <= 0 ) /*0x4087df*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v32 + 4))(v32); /*0x4087e9*/
  }
  v33 = v45; /*0x4087ef*/
  v34 = v42; /*0x4087f3*/
  *(_DWORD *)(v13 + 244) = v44; /*0x4087f7*/
  *(_DWORD *)(v13 + 3572) = v43; /*0x408801*/
  v35 = v42; /*0x408807*/
  *(_DWORD *)(v13 + 232) = v34; /*0x40880b*/
  v36 = v46; /*0x408811*/
  *(_DWORD *)(v13 + 220) = v14; /*0x408815*/
  *(_DWORD *)(v13 + 236) = v33; /*0x40881b*/
  *(_DWORD *)(v13 + 240) = v36; /*0x408821*/
  *(_DWORD *)(v13 + 224) = v15; /*0x408827*/
  *(_DWORD *)(v13 + 228) = v1; /*0x40882d*/
  v14[54] = v35; /*0x408833*/
  v14[53] = v44; /*0x40883d*/
  v37 = v43; /*0x408843*/
  v14[51] = v33; /*0x408847*/
  v14[55] = v37; /*0x40884d*/
  v14[52] = v36; /*0x408853*/
  v14[50] = v13; /*0x408859*/
  v38 = v42; /*0x40885f*/
  v15[129] = v33; /*0x408863*/
  v15[128] = v38; /*0x408869*/
  v15[150] = v37; /*0x40886f*/
  v15[130] = v36; /*0x408875*/
  v1[386] = v38; /*0x40887b*/
  v39 = v44; /*0x408881*/
  v1[387] = v33; /*0x408885*/
  v1[415] = v37; /*0x40888b*/
  v1[389] = (int)v39; /*0x408891*/
  v1[388] = v36; /*0x408897*/
  (*(void (__thiscall **)(int, int, _DWORD))(*(_DWORD *)v13 + 316))(v13, 130, 0); /*0x4088ae*/
  return 1; /*0x4088b5*/
}