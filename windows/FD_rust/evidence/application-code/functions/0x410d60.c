// rea decompile_all
// name: sub_410D60
// address: 0x410d60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned int __cdecl sub_410D60(char **a1)
{
  char *v1; // esi
  char *v2; // edi
  char *v3; // eax
  char *v4; // ecx
  char *v5; // edx
  int v6; // eax
  int v7; // eax
  char *v8; // eax
  char *v9; // esi
  int v10; // edi
  double v11; // st7
  int v12; // eax
  LARGE_INTEGER Frequency; // [esp+14h] [ebp-168h] BYREF
  char *v15; // [esp+1Ch] [ebp-160h]
  int v16; // [esp+20h] [ebp-15Ch]
  int v17; // [esp+24h] [ebp-158h]
  char *v18; // [esp+28h] [ebp-154h]
  int v19; // [esp+2Ch] [ebp-150h]
  char *v20; // [esp+30h] [ebp-14Ch]
  char *v21; // [esp+34h] [ebp-148h]
  int v22; // [esp+38h] [ebp-144h]
  LARGE_INTEGER v23; // [esp+3Ch] [ebp-140h]
  char *v24; // [esp+48h] [ebp-134h]
  char *v25; // [esp+4Ch] [ebp-130h]
  int v26; // [esp+50h] [ebp-12Ch]
  LONGLONG v27; // [esp+54h] [ebp-128h]
  double QuadPart; // [esp+5Ch] [ebp-120h]
  _BYTE v29[260]; // [esp+64h] [ebp-118h] BYREF
  int v30; // [esp+178h] [ebp-4h]

  v22 = (int)a1[140]; /*0x410da9*/
  if ( v22 ) /*0x410daf*/
  {
    v1 = a1[141]; /*0x410db5*/
    v2 = a1[132]; /*0x410dbb*/
    v3 = a1[129]; /*0x410dc1*/
    v4 = a1[130]; /*0x410dc7*/
    v5 = a1[148]; /*0x410dcd*/
    v24 = v1; /*0x410dd3*/
    v25 = v2; /*0x410dd7*/
    v18 = v3; /*0x410ddb*/
    v20 = v4; /*0x410ddf*/
    v21 = v5; /*0x410de3*/
    v6 = sub_4200D6(); /*0x410de7*/
    if ( !v6 ) /*0x410df5*/
      sub_4010C0(-2147467259); /*0x410dfc*/
    v19 = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x410e0d*/
    v7 = *((unsigned __int16 *)a1 + 271) - *((unsigned __int16 *)a1 + 270); /*0x410e1f*/
    v26 = *((unsigned __int16 *)a1 + 270); /*0x410e21*/
    v30 = 0; /*0x410e2b*/
    v17 = v7 + 1; /*0x410e36*/
    QueryPerformanceFrequency(&Frequency); /*0x410e3a*/
    QuadPart = (double)Frequency.QuadPart; /*0x410e44*/
    do /*0x410f6c*/
    {
      if ( v22 > 0 ) /*0x410e56*/
      {
        v8 = &v2[8 * (_DWORD)v1 + (_DWORD)v1]; /*0x410e5f*/
        v15 = v8; /*0x410e62*/
        v9 = v2 + 5; /*0x410e66*/
        v16 = v22; /*0x410e69*/
        do /*0x410f57*/
        {
          if ( *v8 == *(v9 - 5) && v8[3] == *(v9 - 2) && v8[2] == *(v9 - 3) ) /*0x410e8a*/
          {
            QueryPerformanceCounter(&Frequency); /*0x410e95*/
            v23 = Frequency; /*0x410ea8*/
            if ( v21 == (char *)2 ) /*0x410eb4*/
              v10 = (unsigned __int8)sub_415370(*v9, 256, v29, 10); /*0x410ecb*/
            else
              v10 = sub_415DB0((unsigned __int8)*v9, v26, v29, v17); /*0x410ee8*/
            QueryPerformanceCounter(&Frequency); /*0x410eef*/
            v27 = Frequency.QuadPart - v23.QuadPart; /*0x410f05*/
            v11 = (double)(Frequency.QuadPart - v23.QuadPart) * 1000000.0 / QuadPart; /*0x410f17*/
            if ( v10 ) /*0x410f1d*/
              sub_410B90(a1, (unsigned __int8)*v9, (int)v11, v17 + 14); /*0x410f33*/
            else
              sub_410C80(a1, (unsigned __int8)*v9, (int)v11); /*0x410f46*/
            v8 = v15; /*0x410f4b*/
          }
          v9 += 9; /*0x410f4f*/
          --v16; /*0x410f52*/
        }
        while ( v16 ); /*0x410f57*/
        v2 = v25; /*0x410f5d*/
        v1 = v24; /*0x410f61*/
      }
      sub_40FA50((const char **)a1); /*0x410f67*/
    }
    while ( a1[143] ); /*0x410f6c*/
    v12 = v19 - 16; /*0x410f7d*/
    v30 = -1; /*0x410f80*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v19 - 16 + 12)) <= 0 ) /*0x410f98*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v12 + 4))(v12); /*0x410fa2*/
  }
  return 0; /*0x410fa6*/
}