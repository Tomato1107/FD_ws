// rea decompile_all
// name: sub_402E30
// address: 0x402e30
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_402E30(int *this, HMODULE hModule, unsigned int a3)
{
  HRSRC ResourceA; // eax
  _WORD *v5; // eax
  unsigned __int16 *v6; // edi
  int v8; // esi

  ResourceA = FindResourceA(hModule, (LPCSTR)(unsigned __int16)((a3 >> 4) + 1), (LPCSTR)6); /*0x402e4a*/
  if ( !ResourceA ) /*0x402e52*/
    return 0; /*0x402e52*/
  v5 = sub_4010E0(hModule, ResourceA, a3); /*0x402e57*/
  v6 = v5; /*0x402e5c*/
  if ( !v5 ) /*0x402e63*/
    return 0; /*0x402e67*/
  v8 = WideCharToMultiByte(3u, 0, v5 + 1, (unsigned __int16)*v5, 0, 0, 0, 0); /*0x402e88*/
  if ( ((*(_DWORD *)(*this - 16 + 8) - v8) | (1 - *(_DWORD *)(*this - 16 + 12))) < 0 ) /*0x402e9e*/
    sub_4020A0(this, v8); /*0x402ea3*/
  WideCharToMultiByte(3u, 0, v6 + 1, *v6, (LPSTR)*this, v8, 0, 0); /*0x402eb9*/
  if ( v8 < 0 || v8 > *(_DWORD *)(*this - 8) ) /*0x402ec9*/
    sub_4010C0(-2147024809); /*0x402ee4*/
  *(_DWORD *)(*this - 12) = v8; /*0x402ecb*/
  *(_BYTE *)(v8 + *this) = 0; /*0x402ed1*/
  return 1; /*0x402e65*/
}