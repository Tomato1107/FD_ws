// rea decompile_all
// name: sub_415790
// address: 0x415790
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415790(_DWORD *this, volatile signed __int32 *lpFileName)
{
  volatile signed __int32 *v3; // eax
  char **v4; // eax
  _DWORD *v5; // eax
  HANDLE FileA; // eax
  LPCSTR v7; // eax
  LPCSTR v9; // eax
  _DWORD *v10; // [esp-4h] [ebp-20h] BYREF
  _DWORD *v11; // [esp+Ch] [ebp-10h] BYREF
  int v12; // [esp+18h] [ebp-4h]

  v10 = this; /*0x4157b9*/
  v11 = &v10; /*0x4157bd*/
  v12 = 0; /*0x4157c4*/
  v3 = sub_4020F0(lpFileName - 4); /*0x4157cc*/
  v4 = (char **)sub_4156C0(&v11, (int)(v3 + 4)); /*0x4157e0*/
  LOBYTE(v12) = 1; /*0x4157ea*/
  sub_4033C0(&lpFileName, v4); /*0x4157ef*/
  v5 = v11 - 4; /*0x4157f8*/
  LOBYTE(v12) = 0; /*0x4157fe*/
  if ( _InterlockedDecrement(v11 - 1) <= 0 ) /*0x41580f*/
    (*(void (__stdcall **)(_DWORD *))(*(_DWORD *)*v5 + 4))(v5); /*0x415819*/
  FileA = CreateFileA((LPCSTR)lpFileName, 0xC0000000, 0, 0, 3u, 0, 0); /*0x41582f*/
  *(this + 262) = FileA; /*0x415835*/
  v12 = -1; /*0x415841*/
  if ( FileA == (HANDLE)-1 ) /*0x415845*/
  {
    v7 = (LPCSTR)(lpFileName - 4); /*0x415847*/
    if ( _InterlockedDecrement(lpFileName - 1) <= 0 ) /*0x415854*/
      (*(void (__stdcall **)(LPCSTR))(**(_DWORD **)v7 + 4))(v7); /*0x41585e*/
    return 0; /*0x415860*/
  }
  else
  {
    v9 = (LPCSTR)(lpFileName - 4); /*0x415876*/
    if ( _InterlockedDecrement(lpFileName - 1) <= 0 ) /*0x415883*/
      (*(void (__stdcall **)(LPCSTR))(**(_DWORD **)v9 + 4))(v9); /*0x41588d*/
    return 1; /*0x41588f*/
  }
}