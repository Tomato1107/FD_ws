// rea decompile_all
// name: sub_4127F0
// address: 0x4127f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 **__stdcall sub_4127F0(volatile signed __int32 **a1, DWORD pcchUnescaped)
{
  int v2; // esi
  int v3; // eax
  int v4; // edi
  int *v5; // eax
  int v6; // eax
  char *v7; // eax
  int v9; // [esp+0h] [ebp-44h] BYREF
  _BYTE v10[8]; // [esp+10h] [ebp-34h] BYREF
  HINTERNET hInternet; // [esp+18h] [ebp-2Ch]
  int v12; // [esp+24h] [ebp-20h]
  int v13; // [esp+28h] [ebp-1Ch] BYREF
  int v14; // [esp+2Ch] [ebp-18h]
  void *Buffer[2]; // [esp+30h] [ebp-14h] BYREF
  int v16; // [esp+40h] [ebp-4h]

  Buffer[1] = &v9; /*0x412818*/
  v14 = 0; /*0x41281b*/
  v16 = 1; /*0x41282f*/
  sub_404510(a1, (char *)&byte_453BDA); /*0x412832*/
  v14 = 1; /*0x412847*/
  CInternetSession::CInternetSession((CInternetSession *)v10, "GET", 1u, 1u, 0, 0, 0); /*0x41284a*/
  LOBYTE(v16) = 2; /*0x412859*/
  InternetSetOptionA(hInternet, 0x3Cu, 0, 0); /*0x41285d*/
  Buffer[0] = (void *)3000; /*0x412875*/
  CInternetSession::SetOption((CInternetSession *)v10, 2u, Buffer, 4u, 0); /*0x412878*/
  Buffer[0] = (void *)1000; /*0x41288f*/
  CInternetSession::SetOption((CInternetSession *)v10, 5u, Buffer, 4u, 0); /*0x412892*/
  Buffer[0] = (void *)3000; /*0x4128a4*/
  CInternetSession::SetOption((CInternetSession *)v10, 6u, Buffer, 4u, 0); /*0x4128a7*/
  Buffer[0] = (void *)1000; /*0x4128b9*/
  CInternetSession::SetOption((CInternetSession *)v10, 7u, Buffer, 4u, 0); /*0x4128bc*/
  Buffer[0] = (void *)3000; /*0x4128ce*/
  CInternetSession::SetOption((CInternetSession *)v10, 8u, Buffer, 4u, 0); /*0x4128d1*/
  Buffer[0] = (void *)1; /*0x4128e3*/
  CInternetSession::SetOption((CInternetSession *)v10, 3u, Buffer, 4u, 0); /*0x4128e6*/
  LOBYTE(v16) = 3; /*0x4128f3*/
  v2 = sub_42ABD6(pcchUnescaped, 1u, 1u, 0, 0); /*0x412901*/
  v12 = v2; /*0x412903*/
  v16 = 2; /*0x412906*/
  if ( v2 ) /*0x41290f*/
  {
    LOBYTE(v16) = 5; /*0x412915*/
    v3 = sub_4200D6(); /*0x412919*/
    if ( !v3 ) /*0x412927*/
      sub_4010C0(-2147467259); /*0x41292e*/
    Buffer[0] = (void *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x41294c*/
    LOBYTE(v16) = 6; /*0x41294f*/
    v4 = 0; /*0x412953*/
    while ( (*(int (__thiscall **)(int, void **))(*(_DWORD *)v2 + 88))(v2, Buffer) ) /*0x412964*/
    {
      v5 = sub_406B30(&v13, (void **)a1, Buffer); /*0x412972*/
      LOBYTE(v16) = 7; /*0x41297e*/
      sub_4033C0(a1, (char **)v5); /*0x412982*/
      v6 = v13 - 16; /*0x41298a*/
      LOBYTE(v16) = 6; /*0x41298d*/
      if ( _InterlockedDecrement((volatile signed __int32 *)(v13 - 16 + 12)) <= 0 ) /*0x41299e*/
        (*(void (__stdcall **)(int))(**(_DWORD **)v6 + 4))(v6); /*0x4129a8*/
      ++v4; /*0x4129aa*/
    }
    v7 = (char *)Buffer[0] - 16; /*0x4129b1*/
    LOBYTE(v16) = 5; /*0x4129b4*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Buffer[0] - 1) <= 0 ) /*0x4129c5*/
      (*(void (__stdcall **)(char *))(**(_DWORD **)v7 + 4))(v7); /*0x4129cf*/
    v16 = 2; /*0x4129d1*/
    (*(void (__thiscall **)(int))(*(_DWORD *)v2 + 76))(v2); /*0x412a03*/
    (*(void (__thiscall **)(int, int))(*(_DWORD *)v2 + 4))(v2, 1); /*0x412a0d*/
  }
  CInternetSession::Close((CInternetSession *)v10); /*0x412a19*/
  LOBYTE(v16) = 1; /*0x412a21*/
  sub_42A937(v10); /*0x412a24*/
  LOBYTE(v16) = 0; /*0x412a2f*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(pcchUnescaped - 16 + 12)) <= 0 ) /*0x412a40*/
    (*(void (__stdcall **)(DWORD))(**(_DWORD **)(pcchUnescaped - 16) + 4))(pcchUnescaped - 16); /*0x412a4a*/
  return a1; /*0x412a4f*/
}