// rea decompile_all
// name: sub_406280
// address: 0x406280
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_406280(char *a1, char *a2)
{
  unsigned int i; // eax
  _BYTE v4[16]; // [esp+4h] [ebp-430h] BYREF
  _BYTE v5[16]; // [esp+14h] [ebp-420h] BYREF
  _BYTE Buffer[1024]; // [esp+24h] [ebp-410h] BYREF
  int v7; // [esp+430h] [ebp-4h]

  v7 = 1; /*0x4062bb*/
  CFile::CFile((CFile *)v4); /*0x4062c6*/
  LOBYTE(v7) = 2; /*0x4062cf*/
  CFile::CFile((CFile *)v5); /*0x4062d7*/
  LOBYTE(v7) = 3; /*0x4062ec*/
  if ( CFile::Open((CFile *)v4, a1, 0, 0) && CFile::Open((CFile *)v5, a2, 0x1002u, 0) ) /*0x406396*/
  {
    for ( i = CFile::Read((CFile *)v4, Buffer, 0x400u); i; i = CFile::Read((CFile *)v4, Buffer, 0x400u) ) /*0x4063fa*/
      CFile::Write((CFile *)v5, Buffer, i); /*0x40640a*/
    CFile::Close((CFile *)v5); /*0x40642a*/
    CFile::Close((CFile *)v4); /*0x406433*/
    LOBYTE(v7) = 2; /*0x40643c*/
    CFile::~CFile((CFile *)v5); /*0x406444*/
    LOBYTE(v7) = 1; /*0x40644d*/
    CFile::~CFile((CFile *)v4); /*0x406455*/
    LOBYTE(v7) = 0; /*0x406464*/
    if ( _InterlockedDecrement((volatile signed __int32 *)a1 - 1) <= 0 ) /*0x406479*/
      (*(void (__stdcall **)(char *))(**((_DWORD **)a1 - 4) + 4))(a1 - 16); /*0x406483*/
    v7 = -1; /*0x40648f*/
    if ( _InterlockedDecrement((volatile signed __int32 *)a2 - 1) <= 0 ) /*0x4064a7*/
      (*(void (__stdcall **)(char *))(**((_DWORD **)a2 - 4) + 4))(a2 - 16); /*0x4064b1*/
    return 1; /*0x4064b3*/
  }
  else
  {
    LOBYTE(v7) = 2; /*0x406305*/
    CFile::~CFile((CFile *)v5); /*0x40630d*/
    LOBYTE(v7) = 1; /*0x406316*/
    CFile::~CFile((CFile *)v4); /*0x40631e*/
    LOBYTE(v7) = 0; /*0x40632d*/
    if ( _InterlockedDecrement((volatile signed __int32 *)a1 - 1) <= 0 ) /*0x406342*/
      (*(void (__stdcall **)(char *))(**((_DWORD **)a1 - 4) + 4))(a1 - 16); /*0x40634c*/
    v7 = -1; /*0x406358*/
    if ( _InterlockedDecrement((volatile signed __int32 *)a2 - 1) <= 0 ) /*0x406370*/
      (*(void (__stdcall **)(char *))(**((_DWORD **)a2 - 4) + 4))(a2 - 16); /*0x40637a*/
    return 0; /*0x40637c*/
  }
}