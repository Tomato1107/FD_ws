// rea decompile_all
// name: sub_4167D0
// address: 0x4167d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_4167D0(LPCSTR lpValueName, BYTE *lpData)
{
  BYTE *v2; // eax
  const BYTE *v4; // eax
  DWORD v5; // esi
  BYTE *v6; // eax
  HKEY phkResult; // [esp+8h] [ebp-10h] BYREF
  int v8; // [esp+14h] [ebp-4h]

  v8 = 1; /*0x416808*/
  if ( RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\FD\\", 0, 0x2001Fu, &phkResult) /*0x416829*/
    && RegCreateKeyA(HKEY_CURRENT_USER, "SoftWare\\FD\\", &phkResult) )
  {
    goto LABEL_3; /*0x416829*/
  }
  v4 = lpData; /*0x416896*/
  v5 = *((_DWORD *)lpData - 3); /*0x41689e*/
  if ( *((int *)lpData - 1) > 1 ) /*0x4168a1*/
  {
    sub_401350(&lpData, *((_DWORD *)lpData - 3)); /*0x4168aa*/
    v4 = lpData; /*0x4168af*/
  }
  if ( RegSetValueExA(phkResult, lpValueName, 0, 1u, v4, v5) ) /*0x4168c3*/
  {
LABEL_3:
    LOBYTE(v8) = 0; /*0x41683a*/
    if ( _InterlockedDecrement((volatile signed __int32 *)lpValueName - 1) <= 0 ) /*0x41684c*/
      (*(void (__stdcall **)(LPCSTR))(**((_DWORD **)lpValueName - 4) + 4))(lpValueName - 16); /*0x416856*/
    v2 = lpData - 16; /*0x41685c*/
    v8 = -1; /*0x41685f*/
    if ( _InterlockedDecrement((volatile signed __int32 *)lpData - 1) <= 0 ) /*0x416874*/
      (*(void (__stdcall **)(BYTE *))(**(_DWORD **)v2 + 4))(v2); /*0x41687e*/
    return -1; /*0x416880*/
  }
  else
  {
    RegCloseKey(phkResult); /*0x4168f0*/
    LOBYTE(v8) = 0; /*0x4168fd*/
    if ( _InterlockedDecrement((volatile signed __int32 *)lpValueName - 1) <= 0 ) /*0x41690f*/
      (*(void (__stdcall **)(LPCSTR))(**((_DWORD **)lpValueName - 4) + 4))(lpValueName - 16); /*0x416919*/
    v6 = lpData - 16; /*0x41691f*/
    v8 = -1; /*0x416922*/
    if ( _InterlockedDecrement((volatile signed __int32 *)lpData - 1) <= 0 ) /*0x416937*/
      (*(void (__stdcall **)(BYTE *))(**(_DWORD **)v6 + 4))(v6); /*0x416941*/
    return 0; /*0x416943*/
  }
}