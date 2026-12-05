// rea decompile_all
// name: sub_4144D0
// address: 0x4144d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4144D0(int this, int a2)
{
  int v3; // eax
  const char **v4; // edi
  int v5; // eax
  int v6; // eax
  int v7; // eax
  volatile signed __int32 *v8; // edx
  int v10; // edi
  int v11; // eax
  int v12; // edi
  volatile signed __int32 *v13; // eax
  int v14; // eax
  int v15; // [esp+14h] [ebp-28h] BYREF
  int v16; // [esp+18h] [ebp-24h]
  _BYTE v17[20]; // [esp+1Ch] [ebp-20h] BYREF
  int v18; // [esp+38h] [ebp-4h]

  CStdioFile::CStdioFile((CStdioFile *)v17); /*0x4144fd*/
  v18 = 0; /*0x414504*/
  v3 = sub_4200D6(); /*0x414508*/
  if ( !v3 ) /*0x414516*/
    sub_4010C0(-2147467259); /*0x41451d*/
  v16 = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x41452e*/
  v4 = (const char **)(this + 168); /*0x41453c*/
  v5 = *(_DWORD *)(this + 168) - 16; /*0x414542*/
  LOBYTE(v18) = 1; /*0x414545*/
  if ( a2 ) /*0x41454c*/
  {
    if ( *(int *)(v5 + 12) > 1 ) /*0x414552*/
      sub_401350((_DWORD *)(this + 168), *(_DWORD *)(v5 + 4)); /*0x41455a*/
    v6 = CStdioFile::Open((CStdioFile *)v17, *v4, 0x3002u, 0); /*0x41456c*/
  }
  else
  {
    if ( *(int *)(v5 + 12) > 1 ) /*0x4145bb*/
      sub_401350((_DWORD *)(this + 168), *(_DWORD *)(v5 + 4)); /*0x4145c3*/
    v6 = CStdioFile::Open((CStdioFile *)v17, *v4, 2u, 0); /*0x4145cb*/
  }
  if ( v6 ) /*0x414573*/
  {
    v10 = 0; /*0x4145cd*/
    v11 = sub_4200D6(); /*0x4145cf*/
    if ( !v11 ) /*0x4145dd*/
      sub_4010C0(-2147467259); /*0x4145e4*/
    v15 = (*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16; /*0x4145f5*/
    for ( LOBYTE(v18) = 2; CStdioFile::ReadString(&v15); ++v10 ) /*0x414607*/
      ; /*0x414619*/
    if ( a2 && !v10 && _mbscmp(*(const unsigned __int8 **)(this + 172), (const unsigned __int8 *)&byte_453BDA) ) /*0x414637*/
      CStdioFile::WriteString((CStdioFile *)v17, *(const char **)(this + 172)); /*0x414653*/
    CStdioFile::Close((CStdioFile *)v17); /*0x41465c*/
    if ( v10 ) /*0x414663*/
      v12 = v10 - 1; /*0x414669*/
    else
      v12 = 0; /*0x414665*/
    v13 = (volatile signed __int32 *)(v15 - 16); /*0x41466e*/
    *(_DWORD *)(this + 164) = v12; /*0x414671*/
    LOBYTE(v18) = 1; /*0x414677*/
    if ( _InterlockedDecrement(v13 + 3) <= 0 ) /*0x414689*/
      (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x414693*/
    v14 = v16 - 16; /*0x414699*/
    LOBYTE(v18) = 0; /*0x41469c*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v16 - 16 + 12)) <= 0 ) /*0x4146ad*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v14 + 4))(v14); /*0x4146b7*/
    v18 = -1; /*0x4146bd*/
    CStdioFile::~CStdioFile((CStdioFile *)v17); /*0x4146c5*/
    return v12; /*0x4146ca*/
  }
  else
  {
    v7 = v16 - 16; /*0x414579*/
    v8 = (volatile signed __int32 *)(v16 - 16 + 12); /*0x41457f*/
    LOBYTE(v18) = 0; /*0x414582*/
    *(_DWORD *)(this + 164) = 0; /*0x414586*/
    if ( _InterlockedDecrement(v8) <= 0 ) /*0x414593*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v7 + 4))(v7); /*0x41459d*/
    v18 = -1; /*0x4145a3*/
    CStdioFile::~CStdioFile((CStdioFile *)v17); /*0x4145ab*/
    return 0; /*0x4145b0*/
  }
}