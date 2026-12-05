// rea decompile_all
// name: sub_4166F0
// address: 0x4166f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_4166F0(LPCSTR lpValueName)
{
  int v2; // esi
  HKEY phkResult; // [esp+0h] [ebp-20Ch] BYREF
  DWORD cbData; // [esp+4h] [ebp-208h] BYREF
  DWORD Type; // [esp+8h] [ebp-204h] BYREF
  BYTE Data[512]; // [esp+Ch] [ebp-200h] BYREF

  if ( RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\FD\\", 0, 0x20019u, &phkResult) ) /*0x41670b*/
  {
LABEL_4:
    if ( _InterlockedDecrement((volatile signed __int32 *)lpValueName - 1) <= 0 ) /*0x41676e*/
      (*(void (__stdcall **)(LPCSTR))(**((_DWORD **)lpValueName - 4) + 4))(lpValueName - 16); /*0x416778*/
    return -1; /*0x416783*/
  }
  cbData = 80; /*0x416733*/
  Type = 1; /*0x41673b*/
  if ( RegQueryValueExA(phkResult, lpValueName, 0, &Type, Data, &cbData) ) /*0x416743*/
  {
    RegCloseKey(phkResult); /*0x416751*/
    goto LABEL_4; /*0x416751*/
  }
  RegCloseKey(phkResult); /*0x41678b*/
  v2 = atoi((const char *)Data); /*0x41679b*/
  if ( _InterlockedDecrement((volatile signed __int32 *)lpValueName - 1) <= 0 ) /*0x4167b7*/
    (*(void (__stdcall **)(LPCSTR))(**((_DWORD **)lpValueName - 4) + 4))(lpValueName - 16); /*0x4167c1*/
  return v2; /*0x41677d*/
}