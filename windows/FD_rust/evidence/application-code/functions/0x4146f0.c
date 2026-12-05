// rea decompile_all
// name: sub_4146F0
// address: 0x4146f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4146F0(__int16 *this)
{
  int v2; // ebx
  int v3; // eax
  char *v4; // ebp
  int v5; // eax
  bool v6; // cc
  __int16 *v8; // esi
  int v9; // edi
  char *v10; // [esp+14h] [ebp-24h] BYREF
  _DWORD v11[5]; // [esp+18h] [ebp-20h] BYREF
  int v12; // [esp+34h] [ebp-4h]

  CStdioFile::CStdioFile((CStdioFile *)v11); /*0x41471d*/
  v2 = 0; /*0x414722*/
  v12 = 0; /*0x414724*/
  v3 = sub_4200D6(); /*0x414728*/
  if ( !v3 ) /*0x414736*/
    sub_4010C0(-2147467259); /*0x41473d*/
  v4 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x41474b*/
  v10 = v4; /*0x41474e*/
  v5 = *((_DWORD *)this + 42) - 16; /*0x41475e*/
  v6 = *(_DWORD *)(v5 + 12) <= 1; /*0x414761*/
  LOBYTE(v12) = 1; /*0x414765*/
  if ( !v6 ) /*0x41476a*/
    sub_401350((_DWORD *)this + 42, *(_DWORD *)(v5 + 4)); /*0x414772*/
  if ( CStdioFile::Open((CStdioFile *)v11, *((const char **)this + 42), 2u, 0) ) /*0x414781*/
  {
    (*(void (__thiscall **)(_DWORD *, _DWORD, _DWORD, int))(v11[0] + 40))(v11, 0, 0, 2); /*0x4147e1*/
    if ( *((int *)this + 40) > 0 ) /*0x4147ea*/
    {
      v8 = this + 6; /*0x4147ec*/
      do /*0x414865*/
      {
        sub_403480( /*0x414828*/
          (int *)&v10,
          "%d,%d,%d,%d,%d,%d,%d,%d,%d,END\n",
          *((_DWORD *)this + 41),
          *(v8 - 6),
          *(v8 - 5),
          *(v8 - 4),
          *(v8 - 3),
          *(v8 - 2),
          *(v8 - 1),
          *v8,
          v8[1]);
        v4 = v10; /*0x41482d*/
        if ( *((int *)v10 - 1) > 1 ) /*0x414838*/
        {
          sub_401350(&v10, *((_DWORD *)v10 - 3)); /*0x414842*/
          v4 = v10; /*0x414847*/
        }
        CStdioFile::WriteString((CStdioFile *)v11, v4); /*0x414850*/
        ++*((_DWORD *)this + 41); /*0x414855*/
        ++v2; /*0x41485b*/
        v8 += 8; /*0x41485c*/
      }
      while ( v2 < *((_DWORD *)this + 40) ); /*0x414865*/
    }
    CStdioFile::Close((CStdioFile *)v11); /*0x41486b*/
    v9 = *((_DWORD *)this + 41); /*0x414870*/
    LOBYTE(v12) = 0; /*0x414879*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v4 - 1) <= 0 ) /*0x41488b*/
      (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v4 - 4) + 4))(*((_DWORD *)v4 - 4), v4 - 16); /*0x414895*/
    v12 = -1; /*0x41489b*/
    CStdioFile::~CStdioFile((CStdioFile *)v11); /*0x4148a3*/
    return v9; /*0x4148a8*/
  }
  else
  {
    LOBYTE(v12) = 0; /*0x41478a*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v4 - 1) <= 0 ) /*0x41479e*/
      (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v4 - 4) + 4))(*((_DWORD *)v4 - 4), v4 - 16); /*0x4147a8*/
    v12 = -1; /*0x4147ae*/
    CStdioFile::~CStdioFile((CStdioFile *)v11); /*0x4147b6*/
    return -1; /*0x4147bb*/
  }
}