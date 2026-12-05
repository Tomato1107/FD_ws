// rea decompile_all
// name: sub_4122C0
// address: 0x4122c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4122C0(int *this, int a2, int a3)
{
  int v3; // ecx
  unsigned __int8 v4; // al
  unsigned __int8 v5; // al
  int v6; // esi
  int v8; // edx
  unsigned __int16 v9; // ax
  __int16 v10; // cx
  unsigned __int16 v11; // bp
  int v12; // esi
  char v13; // cl
  int v14; // eax
  __int16 v15; // dx
  char v16; // bl
  char v17; // al
  int v18; // ecx
  char v19; // [esp+9h] [ebp-33h]
  char v20; // [esp+Ah] [ebp-32h]
  unsigned __int8 v21; // [esp+Bh] [ebp-31h]
  unsigned __int16 v22; // [esp+Ch] [ebp-30h]
  int v24; // [esp+14h] [ebp-28h]
  _DWORD v25[6]; // [esp+18h] [ebp-24h] BYREF
  char String[4]; // [esp+30h] [ebp-Ch] BYREF
  char v27; // [esp+34h] [ebp-8h]

  v20 = 0; /*0x4122db*/
  if ( *(_BYTE *)a2 == 58 && a3 >= 11 ) /*0x4122ed*/
  {
    v3 = 1; /*0x4122ef*/
    while ( 1 ) /*0x4122f8*/
    {
      v4 = *(_BYTE *)(a2 + v3); /*0x4122f8*/
      if ( (v4 < 0x30u || v4 > 0x39u) && (v4 < 0x41u || v4 > 0x46u) && (v4 < 0x61u || v4 > 0x66u) ) /*0x412311*/
        break; /*0x412311*/
      if ( ++v3 >= a3 ) /*0x412316*/
      {
        *(_DWORD *)String = 0; /*0x41231d*/
        v27 = 0; /*0x412321*/
        *(_WORD *)String = *(_WORD *)(a2 + 1); /*0x412330*/
        v5 = strtol(String, 0, 16); /*0x412335*/
        v6 = v5; /*0x41233a*/
        v21 = v5; /*0x41233d*/
        v24 = v5; /*0x41234c*/
        if ( v5 != (a3 - 11) / 2 ) /*0x412352*/
          return -1; /*0x412368*/
        v8 = *(_DWORD *)(a2 + 3); /*0x412381*/
        v27 = 0; /*0x41238e*/
        *(_DWORD *)String = v8; /*0x412397*/
        v9 = strtol(String, 0, 16); /*0x41239b*/
        v10 = *(_WORD *)(a2 + 7); /*0x4123a0*/
        v11 = v9; /*0x4123a4*/
        *(_WORD *)&String[2] = 0; /*0x4123b0*/
        v22 = v9; /*0x4123b5*/
        v27 = 0; /*0x4123b9*/
        *(_WORD *)String = v10; /*0x4123bd*/
        if ( !(unsigned __int8)strtol(String, 0, 16) ) /*0x4123c2*/
        {
          v25[0] = v6; /*0x4123d5*/
          v12 = 9; /*0x4123d9*/
          for ( v25[1] = v11; v12 < a3 - 2; *((_BYTE *)&v25[2] + v14) = v13 ) /*0x4123e7*/
          {
            *(_DWORD *)String = 0; /*0x4123f4*/
            v27 = 0; /*0x4123f8*/
            *(_WORD *)String = *(_WORD *)(a2 + v12); /*0x412407*/
            v13 = strtol(String, 0, 16); /*0x412411*/
            v14 = (v12 - 9) / 2; /*0x412419*/
            v12 += 2; /*0x41241b*/
          }
          v15 = *(_WORD *)(a2 + v12); /*0x412429*/
          *(_WORD *)&String[2] = 0; /*0x412431*/
          v27 = 0; /*0x412436*/
          v16 = 0; /*0x41243e*/
          v19 = 0; /*0x412441*/
          *(_WORD *)String = v15; /*0x412445*/
          v17 = strtol(String, 0, 16); /*0x41244a*/
          v18 = 0; /*0x412456*/
          if ( v24 >= 2 ) /*0x41245b*/
          {
            do /*0x412471*/
            {
              v16 += *((_BYTE *)&v25[2] + v18); /*0x412460*/
              v19 += *((_BYTE *)&v25[2] + v18 + 1); /*0x412468*/
              v18 += 2; /*0x41246c*/
            }
            while ( v18 < v24 - 1 ); /*0x412471*/
          }
          if ( v18 < v24 ) /*0x412475*/
            v20 = *((_BYTE *)&v25[2] + v18); /*0x41247b*/
          if ( -(char)(v20 + v21 + v19 + v16 + HIBYTE(v22) + v22) != v17 ) /*0x4124b3*/
            return -1; /*0x4124ca*/
          sub_4121D0(this + 32769, v25); /*0x4124dc*/
        }
        return 1; /*0x4124eb*/
      }
    }
  }
  return -1; /*0x412355*/
}