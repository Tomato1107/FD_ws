// rea decompile_all
// name: sub_411160
// address: 0x411160
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_411160(int this, int a2)
{
  int v4; // edi
  int v5; // eax
  HWND v6; // [esp-14h] [ebp-28h]
  HWND v7; // [esp-Ch] [ebp-20h]
  struct tagRECT Rect; // [esp+4h] [ebp-10h] BYREF

  if ( !IsWindow(*(HWND *)(this + 32)) ) /*0x41116a*/
    return -1; /*0x411174*/
  v4 = *(_DWORD *)(this + 84); /*0x411186*/
  v7 = *(HWND *)(this + 32); /*0x41118e*/
  *(_DWORD *)(this + 84) = a2; /*0x41118f*/
  GetClientRect(v7, &Rect); /*0x411192*/
  v5 = (int)((double)(*(_DWORD *)(this + 84) - *(_DWORD *)(this + 96)) /*0x4111c9*/
           / (double)(*(_DWORD *)(this + 92) - *(_DWORD *)(this + 96))
           * (double)(Rect.right - Rect.left));
  if ( v5 != *(_DWORD *)(this + 108) ) /*0x4111d1*/
  {
    v6 = *(HWND *)(this + 32); /*0x4111df*/
    *(_DWORD *)(this + 108) = v5; /*0x4111e0*/
    RedrawWindow(v6, 0, 0, 0x105u); /*0x4111e3*/
  }
  return v4; /*0x411177*/
}