// rea decompile_all
// name: sub_416960
// address: 0x416960
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __stdcall sub_416960(volatile signed __int32 *lpValueName, int ArgList)
{
  LPCSTR v2; // eax
  bool v3; // cc
  int v5; // eax
  BYTE *v6; // esi
  DWORD v7; // edi
  BYTE *lpData; // [esp+Ch] [ebp-14h] BYREF
  HKEY phkResult; // [esp+10h] [ebp-10h] BYREF
  int v10; // [esp+1Ch] [ebp-4h]

  v10 = 0; /*0x41699b*/
  if ( RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\FD\\", 0, 0x2001Fu, &phkResult) /*0x4169bc*/
    && RegCreateKeyA(HKEY_CURRENT_USER, "SoftWare\\FD\\", &phkResult) )
  {
    v2 = (LPCSTR)(lpValueName - 4); /*0x4169ca*/
    v10 = -1; /*0x4169cd*/
    v3 = _InterlockedDecrement(lpValueName - 1) <= 0; /*0x4169e0*/
LABEL_4:
    if ( v3 ) /*0x4169e2*/
      (*(void (__stdcall **)(LPCSTR))(**(_DWORD **)v2 + 4))(v2); /*0x4169ec*/
    return -1; /*0x416a02*/
  }
  v5 = sub_4200D6(); /*0x416a05*/
  if ( !v5 ) /*0x416a13*/
    sub_4010C0(-2147467259); /*0x416a1a*/
  lpData = (BYTE *)((*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16); /*0x416a2b*/
  LOBYTE(v10) = 1; /*0x416a3e*/
  sub_403480((int *)&lpData, "%d", ArgList); /*0x416a43*/
  v6 = lpData; /*0x416a48*/
  v7 = *((_DWORD *)lpData - 3); /*0x416a4c*/
  if ( *((int *)lpData - 1) > 1 ) /*0x416a56*/
  {
    sub_401350(&lpData, *((_DWORD *)lpData - 3)); /*0x416a5f*/
    v6 = lpData; /*0x416a64*/
  }
  if ( RegSetValueExA(phkResult, (LPCSTR)lpValueName, 0, 1u, v6, v7) ) /*0x416a78*/
  {
    LOBYTE(v10) = 0; /*0x416a85*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v6 - 1) <= 0 ) /*0x416a97*/
      (*(void (__thiscall **)(_DWORD, BYTE *))(**((_DWORD **)v6 - 4) + 4))(*((_DWORD *)v6 - 4), v6 - 16); /*0x416aa1*/
    v2 = (LPCSTR)(lpValueName - 4); /*0x416aa7*/
    v10 = -1; /*0x416aaa*/
    v3 = _InterlockedDecrement(lpValueName - 1) <= 0; /*0x416abd*/
    goto LABEL_4; /*0x416abf*/
  }
  RegCloseKey(phkResult); /*0x416ac9*/
  LOBYTE(v10) = 0; /*0x416ad2*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v6 - 1) <= 0 ) /*0x416ae4*/
    (*(void (__thiscall **)(_DWORD, BYTE *))(**((_DWORD **)v6 - 4) + 4))(*((_DWORD *)v6 - 4), v6 - 16); /*0x416aee*/
  v10 = -1; /*0x416af7*/
  if ( _InterlockedDecrement(lpValueName - 1) <= 0 ) /*0x416b0c*/
    (*(void (__stdcall **)(LPCSTR))(**((_DWORD **)lpValueName - 4) + 4))((LPCSTR)lpValueName - 16); /*0x416b16*/
  return 0; /*0x4169f1*/
}