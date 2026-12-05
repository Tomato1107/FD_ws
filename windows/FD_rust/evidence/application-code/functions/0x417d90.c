// rea decompile_all
// name: sub_417D90
// address: 0x417d90
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_417D90(int this, volatile signed __int32 **a2, _BYTE *a3)
{
  int v4; // eax
  const unsigned __int8 *v5; // eax
  const char *v6; // eax
  bool v7; // bl
  int v8; // eax
  volatile signed __int32 *v9; // eax
  int v12; // eax
  volatile signed __int32 *v13; // eax
  volatile signed __int32 *v14; // eax
  volatile signed __int32 *v15; // eax
  unsigned __int8 *v16; // eax
  unsigned __int8 *Str1; // [esp+14h] [ebp-34h] BYREF
  volatile signed __int32 *v18; // [esp+18h] [ebp-30h] BYREF
  int v19; // [esp+1Ch] [ebp-2Ch]
  int v20; // [esp+20h] [ebp-28h] BYREF
  int v21; // [esp+24h] [ebp-24h]
  _BYTE v22[20]; // [esp+28h] [ebp-20h] BYREF
  int v23; // [esp+44h] [ebp-4h]

  v19 = 0; /*0x417dbf*/
  CStdioFile::CStdioFile((CStdioFile *)v22); /*0x417dc3*/
  v23 = 0; /*0x417dc8*/
  v4 = sub_4200D6(); /*0x417dcc*/
  if ( !v4 ) /*0x417dda*/
    sub_4010C0(-2147467259); /*0x417de1*/
  Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x417df2*/
  LOBYTE(v23) = 1; /*0x417dfb*/
  *(_DWORD *)(this + 4) = -1; /*0x417e00*/
  v21 = this + 44; /*0x417e07*/
  sub_401200(this + 44); /*0x417e0b*/
  sub_404510(&v18, (char *)&byte_453BDA); /*0x417e19*/
  v5 = *(const unsigned __int8 **)(this + 88); /*0x417e1e*/
  LOBYTE(v23) = 2; /*0x417e28*/
  if ( !v5 ) /*0x417e2f*/
    sub_4010C0(-2147467259); /*0x417e36*/
  if ( !_mbscmp(*(const unsigned __int8 **)this, v5) ) /*0x417e3f*/
    sub_4033C0(&v18, (char **)(this + 76)); /*0x417e58*/
  if ( !*(_DWORD *)(this + 92) ) /*0x417e5d*/
    sub_4010C0(-2147467259); /*0x417e70*/
  if ( !_mbscmp(*(const unsigned __int8 **)this, *(const unsigned __int8 **)(this + 92)) ) /*0x417e79*/
    sub_4033C0(&v18, (char **)(this + 80)); /*0x417e92*/
  if ( !*(_DWORD *)(this + 96) ) /*0x417e97*/
    sub_4010C0(-2147467259); /*0x417eaa*/
  if ( !_mbscmp(*(const unsigned __int8 **)this, *(const unsigned __int8 **)(this + 96)) ) /*0x417eb3*/
    sub_4033C0(&v18, (char **)(this + 84)); /*0x417ecc*/
  v6 = (const char *)*sub_406B30(&v20, (void **)&v18, (void **)this); /*0x417ee4*/
  LOBYTE(v23) = 3; /*0x417eed*/
  v7 = CStdioFile::Open((CStdioFile *)v22, v6, 0, 0) == 0; /*0x417efd*/
  v8 = v20 - 16; /*0x417f00*/
  LOBYTE(v23) = 2; /*0x417f03*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v20 - 16 + 12)) <= 0 ) /*0x417f15*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v8 + 4))(v8); /*0x417f1f*/
  if ( v7 ) /*0x417f23*/
  {
    (*(void (__thiscall **)(int))(*(_DWORD *)(this + 44) + 20))(this + 44); /*0x417f2c*/
    v9 = v18 - 4; /*0x417f32*/
    LOBYTE(v23) = 1; /*0x417f35*/
    if ( _InterlockedDecrement(v18 - 1) <= 0 ) /*0x417f47*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v9 + 4))(v9); /*0x417f51*/
    LOBYTE(v23) = 0; /*0x417f5a*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x417f6c*/
      (*(void (__stdcall **)(unsigned __int8 *))(**((_DWORD **)Str1 - 4) + 4))(Str1 - 16); /*0x417f76*/
    v23 = -1; /*0x417f7c*/
    CStdioFile::~CStdioFile((CStdioFile *)v22); /*0x417f84*/
    return 0; /*0x417f89*/
  }
  else
  {
    while ( CStdioFile::ReadString(&Str1) ) /*0x417f99*/
    {
      if ( _mbscmp(Str1, &byte_455A48) ) /*0x417fba*/
      {
        if ( _mbscmp(Str1, &byte_455A3C) ) /*0x417fe1*/
        {
          v12 = *(_DWORD *)(this + 4); /*0x418008*/
          if ( v12 ) /*0x41800d*/
          {
            if ( v12 == 1 ) /*0x41804f*/
            {
              v14 = sub_4020F0((volatile signed __int32 *)Str1 - 4); /*0x418061*/
              sub_416E10((unsigned __int8 *)v14 + 16, a2); /*0x418070*/
              if ( !_mbscmp((const unsigned __int8 *)*a2, "NULL") ) /*0x41807e*/
                break; /*0x41807e*/
              a2 += 9; /*0x418094*/
              if ( ++v19 > 254 ) /*0x4180a0*/
                break; /*0x4180a0*/
            }
          }
          else
          {
            v13 = sub_4020F0((volatile signed __int32 *)Str1 - 4); /*0x41801e*/
            if ( sub_416B30((_BYTE *)this, (unsigned __int8 *)v13 + 16) == 4 && sub_416380((_BYTE *)this, a3) ) /*0x41803a*/
              *(_DWORD *)(this + 4) = 1; /*0x418043*/
          }
        }
        else
        {
          if ( *(_DWORD *)(this + 4) == 1 ) /*0x417ff6*/
            break; /*0x417ff6*/
          *(_DWORD *)(this + 4) = -1; /*0x417ffc*/
        }
      }
      else
      {
        *(_DWORD *)(this + 4) = 0; /*0x417fcb*/
      }
    }
    CStdioFile::Close((CStdioFile *)v22); /*0x4180b8*/
    (*(void (__thiscall **)(int))(*(_DWORD *)v21 + 20))(v21); /*0x4180ca*/
    v15 = v18 - 4; /*0x4180d0*/
    LOBYTE(v23) = 1; /*0x4180d3*/
    if ( _InterlockedDecrement(v18 - 1) <= 0 ) /*0x4180e5*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v15 + 4))(v15); /*0x4180ef*/
    v16 = Str1 - 16; /*0x4180f5*/
    LOBYTE(v23) = 0; /*0x4180f8*/
    if ( _InterlockedDecrement((volatile signed __int32 *)Str1 - 1) <= 0 ) /*0x41810a*/
      (*(void (__stdcall **)(unsigned __int8 *))(**(_DWORD **)v16 + 4))(v16); /*0x418114*/
    v23 = -1; /*0x41811a*/
    CStdioFile::~CStdioFile((CStdioFile *)v22); /*0x418122*/
    return v19; /*0x418127*/
  }
}