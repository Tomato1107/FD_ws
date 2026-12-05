// rea decompile_all
// name: sub_414A10
// address: 0x414a10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_414A10(char **this, unsigned __int8 *Str1)
{
  const char *v3; // eax
  unsigned __int8 *v4; // eax
  int v6; // esi
  unsigned __int8 *v7; // eax
  _BYTE v8[16]; // [esp+8h] [ebp-1Ch] BYREF
  int v9; // [esp+20h] [ebp-4h]

  v9 = 0; /*0x414a3a*/
  CFile::CFile((CFile *)v8); /*0x414a42*/
  LOBYTE(v9) = 1; /*0x414a51*/
  if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x414a56*/
    sub_4033C0((volatile signed __int32 **)&Str1, this + 42); /*0x414a72*/
  v3 = (const char *)Str1; /*0x414a77*/
  if ( *((int *)Str1 - 1) > 1 ) /*0x414a7f*/
  {
    sub_401350(&Str1, *((_DWORD *)Str1 - 3)); /*0x414a89*/
    v3 = (const char *)Str1; /*0x414a8e*/
  }
  if ( CFile::Open((CFile *)v8, v3, 2u, 0) ) /*0x414a9b*/
  {
    CFile::SetLength((CFile *)v8, 0); /*0x414af3*/
    CFile::Close((CFile *)v8); /*0x414afc*/
    v6 = sub_4144D0((int)this, 0); /*0x414b0e*/
    LOBYTE(v9) = 0; /*0x414b10*/
    CFile::~CFile((CFile *)v8); /*0x414b15*/
    v7 = Str1 - 16; /*0x414b1e*/
    v9 = -1; /*0x414b21*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x414b36*/
      (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v7 + 4))(v7); /*0x414b40*/
    return v6; /*0x414b42*/
  }
  else
  {
    LOBYTE(v9) = 0; /*0x414aa8*/
    CFile::~CFile((CFile *)v8); /*0x414aac*/
    v4 = Str1 - 16; /*0x414ab5*/
    v9 = -1; /*0x414ab8*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x414acd*/
      (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v4 + 4))(v4); /*0x414ad7*/
    return -1; /*0x414ad9*/
  }
}