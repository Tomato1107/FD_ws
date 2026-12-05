// rea decompile_all
// name: sub_4016F0
// address: 0x4016f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4016F0(int this, int a2)
{
  int v3; // edi
  int v5; // edi

  v3 = *(unsigned __int16 *)(this + 1574) - *(unsigned __int16 *)(this + 1572) + 1; /*0x401704*/
  if ( v3 > 127 ) /*0x401708*/
    LOBYTE(v3) = 127; /*0x40170a*/
  if ( *(_DWORD *)(this + 1600) != -1 ) /*0x401716*/
  {
    sub_401200(*(_DWORD *)(this + 1556)); /*0x401737*/
    v5 = (unsigned __int8)sub_415370(*(_BYTE *)(this + 1600), *(_WORD *)(this + 1572), a2, v3); /*0x401765*/
    (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 1556) + 20))(*(_DWORD *)(this + 1556)); /*0x40176b*/
    if ( v5 ) /*0x40176f*/
      return 1; /*0x401772*/
  }
  CWnd::SetWindowTextA((CWnd *)(this + 788), *(const char **)(this + 872)); /*0x401725*/
  return 0; /*0x40172a*/
}