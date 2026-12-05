// rea decompile_all
// name: sub_40E130
// address: 0x40e130
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __stdcall sub_40E130(UINT uTimerID, UINT uMsg, int *dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
{
  int v5; // esi
  unsigned __int8 *v6; // ecx
  int v7; // ebp
  int v8; // ecx
  int v9; // eax
  int v10; // eax
  volatile signed __int32 *v11; // eax
  int v12; // ebx
  int v13; // ebp
  int v14; // edi
  int v15; // eax
  bool v16; // zf
  int v17; // edi
  int v18; // ecx
  int v19; // edi
  DWORD_PTR v20; // eax
  int *v21; // eax
  char *v22; // eax
  char *v23; // eax
  char *v24; // eax
  char *v25; // eax
  int v26; // ecx
  volatile signed __int32 *v27; // eax
  unsigned __int8 *v28; // eax
  bool v29; // cc
  __int16 v30; // bx
  int *v31; // eax
  char *v32; // eax
  char *v33; // eax
  char *v34; // eax
  char *v35; // eax
  int v36; // ecx
  volatile signed __int32 *v37; // eax
  int v38[6]; // [esp-4h] [ebp-34h] BYREF
  unsigned __int8 *Str1; // [esp+14h] [ebp-1Ch] BYREF
  int v40; // [esp+18h] [ebp-18h]
  int v41; // [esp+1Ch] [ebp-14h]
  int v42; // [esp+20h] [ebp-10h] BYREF
  int v43; // [esp+2Ch] [ebp-4h]

  v5 = (int)dwUser; /*0x40e157*/
  v6 = (unsigned __int8 *)dwUser[52]; /*0x40e161*/
  v7 = dwUser[2986]; /*0x40e167*/
  dwUser = (int *)dwUser[51]; /*0x40e16f*/
  Str1 = v6; /*0x40e173*/
  v8 = *(_DWORD *)(v5 + 216); /*0x40e177*/
  v42 = v7; /*0x40e183*/
  if ( *(_DWORD *)(v5 + 11932) ) /*0x40e187*/
  {
    v38[0] = v5 + 9368; /*0x40e18f*/
    *(_DWORD *)(v5 + 11932) = 0; /*0x40e197*/
    if ( sub_417D90(v5 + 224, v38[0]) ) /*0x40e19d*/
    {
      v9 = sub_409290((_DWORD *)v5, v5 + 224); /*0x40e1a9*/
      *(_DWORD *)(v5 + 11928) = v9; /*0x40e1ae*/
      if ( v9 ) /*0x40e1b6*/
        sub_4099F0((CWnd *)v5, v5 + 224); /*0x40e1bb*/
    }
    else
    {
      *(_DWORD *)(v5 + 11928) = 0; /*0x40e1c2*/
      sub_409240((CWnd *)v5); /*0x40e1c8*/
    }
  }
  if ( !*(_DWORD *)(v5 + 11928) ) /*0x40e1cd*/
    goto LABEL_7; /*0x40e1d3*/
  sub_401200(*(_DWORD *)(v5 + 212)); /*0x40e205*/
  v12 = *(_DWORD *)(v5 + 11952); /*0x40e20a*/
  v16 = v7 == 2; /*0x40e210*/
  v13 = *(_DWORD *)(v5 + 11956); /*0x40e213*/
  if ( v16 ) /*0x40e219*/
  {
    v14 = *(_DWORD *)(v5 + 11948); /*0x40e21f*/
    v15 = *(_DWORD *)(v5 + 11964); /*0x40e22b*/
    v40 = *(_DWORD *)(v5 + 11960); /*0x40e231*/
    v41 = v15; /*0x40e235*/
    if ( v14 ) /*0x40e23b*/
      v14 = (unsigned __int8)sub_415370(*(_BYTE *)(v5 + 11924), *(_WORD *)(v5 + 11976), v5 + 10644, v14); /*0x40e25e*/
    if ( v12 ) /*0x40e263*/
      v12 = (unsigned __int8)sub_415370(*(_BYTE *)(v5 + 11924), *(_WORD *)(v5 + 11980), v5 + 10900, v12); /*0x40e286*/
    if ( v13 ) /*0x40e28b*/
      v13 = (unsigned __int8)sub_415370(*(_BYTE *)(v5 + 11924), *(_WORD *)(v5 + 11984), v5 + 11156, v13); /*0x40e2ae*/
    if ( v40 ) /*0x40e2b7*/
      v40 = (unsigned __int8)sub_415370(*(_BYTE *)(v5 + 11924), *(_WORD *)(v5 + 11988), v5 + 11412, v40); /*0x40e2dd*/
    if ( v41 ) /*0x40e2e7*/
      v41 = (unsigned __int8)sub_415370(*(_BYTE *)(v5 + 11924), *(_WORD *)(v5 + 11992), v5 + 11668, v41); /*0x40e30d*/
    if ( v14 || v12 || v13 ) /*0x40e323*/
      goto LABEL_39; /*0x40e323*/
    v16 = v40 == 0; /*0x40e329*/
  }
  else
  {
    v17 = *(_DWORD *)(v5 + 11968); /*0x40e332*/
    v18 = *(_DWORD *)(v5 + 11964); /*0x40e33e*/
    v41 = *(_DWORD *)(v5 + 11972); /*0x40e344*/
    v40 = v18; /*0x40e348*/
    if ( v17 ) /*0x40e34e*/
      v17 = sub_415DB0(*(unsigned __int8 *)(v5 + 11924), *(unsigned __int8 *)(v5 + 11996), v5 + 9373, v17); /*0x40e371*/
    if ( v41 ) /*0x40e379*/
      v41 = sub_415DB0(*(unsigned __int8 *)(v5 + 11924), *(unsigned __int8 *)(v5 + 12000), v5 + 9627, v41); /*0x40e39c*/
    if ( v12 ) /*0x40e3a2*/
      v12 = sub_415DB0(*(unsigned __int8 *)(v5 + 11924), *(unsigned __int8 *)(v5 + 11980), v5 + 9881, v12); /*0x40e3c5*/
    if ( v13 ) /*0x40e3c9*/
      v13 = sub_415DB0(*(unsigned __int8 *)(v5 + 11924), *(unsigned __int8 *)(v5 + 11984), v5 + 10135, v13); /*0x40e3ec*/
    if ( v40 ) /*0x40e3f4*/
      sub_415DB0(*(unsigned __int8 *)(v5 + 11924), *(unsigned __int8 *)(v5 + 11992), v5 + 10389, v40); /*0x40e412*/
    if ( v12 || v13 ) /*0x40e41d*/
      goto LABEL_39; /*0x40e41d*/
    v16 = v17 == 0; /*0x40e41f*/
  }
  if ( v16 && !v41 ) /*0x40e428*/
  {
    v19 = 0; /*0x40e42a*/
    goto LABEL_40; /*0x40e42c*/
  }
LABEL_39:
  v19 = 1; /*0x40e42e*/
LABEL_40:
  (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(v5 + 212) + 20))(*(_DWORD *)(v5 + 212)); /*0x40e433*/
  if ( !v19 ) /*0x40e442*/
  {
LABEL_7:
    v10 = *(_DWORD *)(v5 + 12004); /*0x40e1d5*/
    v38[0] = v8; /*0x40e1db*/
    dwUser = v38; /*0x40e1df*/
    v11 = sub_4020F0((volatile signed __int32 *)(v10 - 16)); /*0x40e1e6*/
    sub_4098F0(v5, (char *)v11 + 16); /*0x40e1f5*/
    return; /*0x40e1fa*/
  }
  if ( v42 == 1 ) /*0x40e44f*/
  {
    sub_40B010((CWnd *)v5, v5 + 224, *((unsigned __int8 *)dwUser + 5)); /*0x40e467*/
  }
  else
  {
    if ( v42 == 2 ) /*0x40e663*/
    {
      sub_40B4F0((CWnd *)v5, v5 + 224, *(_DWORD *)(v5 + 11928)); /*0x40e679*/
      sub_404510((volatile signed __int32 **)&dwUser, (char *)&byte_453BDA); /*0x40e687*/
      v30 = *(_WORD *)(v5 + 11412); /*0x40e68c*/
      v43 = 0; /*0x40e693*/
      if ( (v30 & 1) != 0 ) /*0x40e69e*/
      {
        v31 = sub_4081D0(&v42, (void **)(v5 + 12012), "\r\n"); /*0x40e6b1*/
        LOBYTE(v43) = 1; /*0x40e6be*/
        sub_4033C0((volatile signed __int32 **)&dwUser, (char **)v31); /*0x40e6c3*/
        LOBYTE(v43) = 0; /*0x40e6cc*/
        sub_402020(&v42); /*0x40e6d1*/
      }
      if ( (v30 & 4) != 0 ) /*0x40e6d9*/
      {
        v32 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12020), "\r\n"); /*0x40e6f4*/
        v38[0] = *((_DWORD *)v32 - 3); /*0x40e6f9*/
        LOBYTE(v43) = 2; /*0x40e6ff*/
        sub_4032A0((int *)&dwUser, v32, v38[0]); /*0x40e704*/
        LOBYTE(v43) = 0; /*0x40e70d*/
        sub_402020(&v42); /*0x40e712*/
      }
      if ( (v30 & 8) != 0 ) /*0x40e71a*/
      {
        v33 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12016), "\r\n"); /*0x40e735*/
        v38[0] = *((_DWORD *)v33 - 3); /*0x40e73a*/
        LOBYTE(v43) = 3; /*0x40e740*/
        sub_4032A0((int *)&dwUser, v33, v38[0]); /*0x40e745*/
        LOBYTE(v43) = 0; /*0x40e74e*/
        sub_402020(&v42); /*0x40e753*/
      }
      if ( (v30 & 0x20) != 0 ) /*0x40e75b*/
      {
        v34 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12024), "\r\n"); /*0x40e776*/
        v38[0] = *((_DWORD *)v34 - 3); /*0x40e77b*/
        LOBYTE(v43) = 4; /*0x40e781*/
        sub_4032A0((int *)&dwUser, v34, v38[0]); /*0x40e786*/
        LOBYTE(v43) = 0; /*0x40e78f*/
        sub_402020(&v42); /*0x40e794*/
      }
      if ( (v30 & 2) != 0 ) /*0x40e79c*/
      {
        v35 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12028), "\r\n"); /*0x40e7b7*/
        v38[0] = *((_DWORD *)v35 - 3); /*0x40e7bc*/
        LOBYTE(v43) = 5; /*0x40e7c2*/
        sub_4032A0((int *)&dwUser, v35, v38[0]); /*0x40e7c7*/
        LOBYTE(v43) = 0; /*0x40e7d0*/
        sub_402020(&v42); /*0x40e7d5*/
      }
      if ( !_mbscmp((const unsigned __int8 *)dwUser, (const unsigned __int8 *)&byte_453BDA) ) /*0x40e7e4*/
        sub_4033C0((volatile signed __int32 **)&dwUser, (char **)(v5 + 12008)); /*0x40e800*/
      v38[0] = v36; /*0x40e809*/
      v42 = (int)v38; /*0x40e80d*/
      v37 = sub_4020F0(dwUser - 4); /*0x40e814*/
      sub_4098F0(v5, (char *)v37 + 16); /*0x40e823*/
      v28 = (unsigned __int8 *)(dwUser - 4); /*0x40e82c*/
      v43 = -1; /*0x40e82f*/
      v29 = _InterlockedDecrement(dwUser - 1) <= 0; /*0x40e842*/
      goto LABEL_56; /*0x40e844*/
    }
    sub_40B010((CWnd *)v5, v5 + 224, *(unsigned __int8 *)(v5 + 9883)); /*0x40e85a*/
    *((_BYTE *)dwUser + 4) = *(_BYTE *)(v5 + 9889); /*0x40e869*/
  }
  sub_404510((volatile signed __int32 **)&Str1, (char *)&byte_453BDA); /*0x40e475*/
  v20 = *((unsigned __int8 *)dwUser + 6); /*0x40e47e*/
  v43 = 6; /*0x40e487*/
  dwUser = (int *)v20; /*0x40e48b*/
  if ( (v20 & 1) != 0 ) /*0x40e491*/
  {
    v21 = sub_4081D0(&v42, (void **)(v5 + 12012), "\r\n"); /*0x40e4a4*/
    LOBYTE(v43) = 7; /*0x40e4b1*/
    sub_4033C0((volatile signed __int32 **)&Str1, (char **)v21); /*0x40e4b6*/
    LOBYTE(v43) = 6; /*0x40e4bf*/
    sub_402020(&v42); /*0x40e4c3*/
    LOBYTE(v20) = (_BYTE)dwUser; /*0x40e4c8*/
  }
  if ( (v20 & 4) != 0 ) /*0x40e4ce*/
  {
    v22 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12020), "\r\n"); /*0x40e4e9*/
    v38[0] = *((_DWORD *)v22 - 3); /*0x40e4ee*/
    LOBYTE(v43) = 8; /*0x40e4f4*/
    sub_4032A0((int *)&Str1, v22, v38[0]); /*0x40e4f9*/
    LOBYTE(v43) = 6; /*0x40e502*/
    sub_402020(&v42); /*0x40e506*/
    LOBYTE(v20) = (_BYTE)dwUser; /*0x40e50b*/
  }
  if ( (v20 & 8) != 0 ) /*0x40e511*/
  {
    v23 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12016), "\r\n"); /*0x40e52c*/
    v38[0] = *((_DWORD *)v23 - 3); /*0x40e531*/
    LOBYTE(v43) = 9; /*0x40e537*/
    sub_4032A0((int *)&Str1, v23, v38[0]); /*0x40e53c*/
    LOBYTE(v43) = 6; /*0x40e545*/
    sub_402020(&v42); /*0x40e549*/
    LOBYTE(v20) = (_BYTE)dwUser; /*0x40e54e*/
  }
  if ( (v20 & 0x20) != 0 ) /*0x40e554*/
  {
    v24 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12024), "\r\n"); /*0x40e56f*/
    v38[0] = *((_DWORD *)v24 - 3); /*0x40e574*/
    LOBYTE(v43) = 10; /*0x40e57a*/
    sub_4032A0((int *)&Str1, v24, v38[0]); /*0x40e57f*/
    LOBYTE(v43) = 6; /*0x40e588*/
    sub_402020(&v42); /*0x40e58c*/
    LOBYTE(v20) = (_BYTE)dwUser; /*0x40e591*/
  }
  if ( (v20 & 2) != 0 ) /*0x40e597*/
  {
    v25 = (char *)*sub_4081D0(&v42, (void **)(v5 + 12028), "\r\n"); /*0x40e5b2*/
    v38[0] = *((_DWORD *)v25 - 3); /*0x40e5b7*/
    LOBYTE(v43) = 11; /*0x40e5bd*/
    sub_4032A0((int *)&Str1, v25, v38[0]); /*0x40e5c2*/
    LOBYTE(v43) = 6; /*0x40e5cb*/
    sub_402020(&v42); /*0x40e5cf*/
  }
  if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x40e5de*/
    sub_4033C0((volatile signed __int32 **)&Str1, (char **)(v5 + 12008)); /*0x40e5fa*/
  v38[0] = v26; /*0x40e603*/
  dwUser = v38; /*0x40e607*/
  v27 = sub_4020F0((volatile signed __int32 *)Str1 - 4); /*0x40e60e*/
  sub_4098F0(v5, (char *)v27 + 16); /*0x40e61d*/
  v28 = Str1 - 16; /*0x40e626*/
  v43 = -1; /*0x40e629*/
  v29 = _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0; /*0x40e63c*/
LABEL_56:
  if ( v29 ) /*0x40e63e*/
    (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v28 + 4))(v28); /*0x40e648*/
}