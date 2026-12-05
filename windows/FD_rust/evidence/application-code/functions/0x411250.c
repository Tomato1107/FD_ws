// rea decompile_all
// name: sub_411250
// address: 0x411250
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_411250(int this)
{
  int v2; // eax

  CWnd::CWnd((CWnd *)this); /*0x411253*/
  *(_DWORD *)this = &CTextProgressCtrl::`vftable'; /*0x411258*/
  v2 = sub_4200D6(); /*0x41125e*/
  if ( !v2 ) /*0x411265*/
    sub_4010C0(-2147467259); /*0x41126c*/
  *(_DWORD *)(this + 100) = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x411281*/
  *(_DWORD *)(this + 84) = 0; /*0x41128a*/
  *(_DWORD *)(this + 88) = 1; /*0x411291*/
  *(_DWORD *)(this + 92) = 100; /*0x411294*/
  *(_DWORD *)(this + 96) = 0; /*0x41129b*/
  *(_DWORD *)(this + 104) = 1; /*0x4112a2*/
  sub_402040((volatile signed __int32 **)(this + 100)); /*0x4112a5*/
  *(_DWORD *)(this + 112) = GetSysColor(13); /*0x4112b6*/
  *(_DWORD *)(this + 116) = GetSysColor(5); /*0x4112bd*/
  *(_DWORD *)(this + 120) = GetSysColor(13); /*0x4112c4*/
  *(_DWORD *)(this + 124) = GetSysColor(5); /*0x4112c9*/
  *(_DWORD *)(this + 108) = -1; /*0x4112cd*/
  return this; /*0x4112d6*/
}