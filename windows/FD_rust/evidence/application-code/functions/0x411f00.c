// rea decompile_all
// name: sub_411F00
// address: 0x411f00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_411F00(unsigned __int16 *this)
{
  _DWORD *v2; // edi
  int v3; // ecx
  int v4; // eax
  _DWORD *v5; // eax
  int v6; // ecx
  int v7; // edx
  size_t v8; // ebx
  int v9; // esi
  int v10; // ecx
  int v11; // edx
  int result; // eax
  int v13; // [esp+8h] [ebp-24h]
  int v14; // [esp+Ch] [ebp-20h]
  int Src; // [esp+18h] [ebp-14h] BYREF
  int v16; // [esp+1Ch] [ebp-10h]
  int v17; // [esp+20h] [ebp-Ch]
  int v18; // [esp+24h] [ebp-8h]

  v2 = (_DWORD *)*((_DWORD *)this + 32770); /*0x411f12*/
  if ( !v2 ) /*0x411f1c*/
    AfxThrowInvalidArgException(); /*0x411f1e*/
  Src = v2[4]; /*0x411f29*/
  v16 = v2[5]; /*0x411f30*/
  v3 = v2[3]; /*0x411f3b*/
  v4 = v2[7]; /*0x411f3e*/
  v17 = v2[6]; /*0x411f41*/
  v18 = v4; /*0x411f47*/
  v13 = v3; /*0x411f4b*/
  *this = 0; /*0x411f4f*/
  v14 = (int)this - v3 + 2; /*0x411f5f*/
  do /*0x411fc3*/
  {
    v5 = v2; /*0x411f64*/
    v6 = v2[4]; /*0x411f66*/
    v7 = v2[5]; /*0x411f69*/
    v8 = v2[2]; /*0x411f6c*/
    v9 = v2[3]; /*0x411f6f*/
    v2 = (_DWORD *)*v2; /*0x411f72*/
    Src = v6; /*0x411f74*/
    v10 = v5[6]; /*0x411f78*/
    v16 = v7; /*0x411f7b*/
    v11 = v5[7]; /*0x411f7f*/
    v17 = v10; /*0x411f82*/
    v18 = v11; /*0x411f9b*/
    memcpy((void *)(v9 + v14), &Src, v8); /*0x411f9f*/
    result = v13; /*0x411fa4*/
    if ( *this < (int)(v9 + v8 - v13) ) /*0x411fb7*/
      *this = v8 + v9 - v13; /*0x411fbd*/
  }
  while ( v2 ); /*0x411fc3*/
  return result; /*0x411fc7*/
}