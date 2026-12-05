// rea decompile_all
// name: sub_411C50
// address: 0x411c50
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_411C50(unsigned __int16 *this, unsigned __int8 *a2, __int16 a3)
{
  __int16 v3; // bp
  int v5; // edx
  char v7; // bl
  __int16 v8; // dx
  unsigned __int16 v9; // ax
  int v10; // esi
  unsigned __int16 v11; // ax
  unsigned __int16 v13; // [esp+8h] [ebp-4h]
  unsigned __int16 v14; // [esp+14h] [ebp+8h]

  v3 = a3; /*0x411c52*/
  v5 = *this; /*0x411c59*/
  v13 = *this; /*0x411c5c*/
  if ( a3 ) /*0x411c63*/
  {
    v7 = *((_BYTE *)this + 6); /*0x411c6e*/
    do /*0x411c80*/
    {
      v8 = *a2; /*0x411c80*/
      --v3; /*0x411c89*/
      if ( !v7 ) /*0x411c91*/
        v8 <<= 8; /*0x411c93*/
      v9 = v8 ^ v13; /*0x411c97*/
      v13 ^= v8; /*0x411c9a*/
      LOWORD(v5) = v13; /*0x411c9f*/
      v10 = 8; /*0x411ca3*/
      do /*0x411cf7*/
      {
        if ( v7 ) /*0x411cb7*/
        {
          v11 = v9 >> 1; /*0x411cc1*/
          v14 = v11; /*0x411cc4*/
          if ( (v13 & 1) != 0 ) /*0x411cc8*/
          {
            v9 = *(this + 2) ^ v11; /*0x411cca*/
            goto LABEL_12; /*0x411cce*/
          }
        }
        else
        {
          v14 = 2 * v5; /*0x411cd6*/
          if ( (v5 & 0x8000) != 0 ) /*0x411ce0*/
          {
            v9 = *(this + 2) ^ (2 * v5); /*0x411ce2*/
            goto LABEL_12; /*0x411ce6*/
          }
        }
        v9 = v14; /*0x411ce8*/
LABEL_12:
        --v10; /*0x411ced*/
        v5 = v9; /*0x411cf0*/
        v13 = v9; /*0x411cf3*/
      }
      while ( v10 ); /*0x411cf7*/
      ++a2; /*0x411cf9*/
    }
    while ( v3 ); /*0x411c80*/
  }
  return v5 ^ *(this + 1); /*0x411d05*/
}