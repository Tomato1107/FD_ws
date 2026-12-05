// rea decompile_all
// name: sub_412630
// address: 0x412630
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_412630(int *this, char a2)
{
  const unsigned __int8 **v2; // ebp
  int v3; // ebx
  const unsigned __int8 *v4; // esi
  unsigned __int8 *v5; // edi
  unsigned __int8 *v6; // eax
  unsigned int v7; // ecx
  unsigned __int8 *v8; // edx
  unsigned int i; // ebp
  int v10; // esi
  int v11; // ebx
  const unsigned __int8 *v13; // [esp+10h] [ebp-Ch]

  v2 = (const unsigned __int8 **)this; /*0x412635*/
  v3 = *(_DWORD *)(*this - 12); /*0x41263a*/
  if ( ((*(_DWORD *)(*this - 8) - v3) | (1 - *(_DWORD *)(*this - 4))) < 0 ) /*0x412656*/
    sub_4020A0(this, v3); /*0x41265b*/
  v4 = *v2; /*0x412660*/
  v5 = (unsigned __int8 *)*v2; /*0x412666*/
  v13 = &(*v2)[v3]; /*0x412668*/
  if ( *v2 < v13 ) /*0x41266e*/
  {
    do /*0x4126a5*/
    {
      v6 = _mbsinc(v4); /*0x412671*/
      if ( *v4 != a2 ) /*0x41267f*/
      {
        v7 = v6 - v4; /*0x412683*/
        v8 = &v5[v6 - v4]; /*0x412685*/
        for ( i = 0; v5 != v8; ++i ) /*0x41268c*/
        {
          if ( i >= v7 ) /*0x412692*/
            break; /*0x412692*/
          *v5++ = *v4++; /*0x412696*/
        }
      }
      v4 = v6; /*0x41269f*/
    }
    while ( v6 < v13 ); /*0x4126a5*/
    v2 = (const unsigned __int8 **)this; /*0x4126ab*/
  }
  v10 = v4 - v5; /*0x4126af*/
  v11 = v3 - v10; /*0x4126b1*/
  *v5 = 0; /*0x4126b3*/
  if ( v11 < 0 || v11 > *((_DWORD *)*v2 - 2) ) /*0x4126c0*/
    sub_4010C0(-2147024809); /*0x4126dd*/
  *((_DWORD *)*v2 - 3) = v11; /*0x4126c2*/
  (*v2)[v11] = 0; /*0x4126cd*/
  return v10; /*0x4126c8*/
}