// rea decompile_all
// name: sub_408A20
// address: 0x408a20
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_408A20(int *this, char *Source)
{
  char *v2; // edi
  _DWORD *v4; // eax
  int v5; // ecx
  int v7; // [esp+8h] [ebp-4h] BYREF

  v2 = Source; /*0x408a23*/
  v4 = (_DWORD *)sub_408170(this, (int)Source, &v7, (unsigned int *)&Source); /*0x408a36*/
  if ( !v4 ) /*0x408a3d*/
  {
    if ( !*(this + 1) ) /*0x408a3f*/
    {
      sub_408060((int)this, *(this + 2), 1); /*0x408a4c*/
      if ( !*(this + 1) ) /*0x408a51*/
        AfxThrowInvalidArgException(); /*0x408a57*/
    }
    v4 = sub_408950((int)this, v2); /*0x408a5f*/
    v4[3] = Source; /*0x408a68*/
    v5 = v7; /*0x408a6e*/
    v4[2] = *(_DWORD *)(*(this + 1) + 4 * v7); /*0x408a75*/
    *(_DWORD *)(*(this + 1) + 4 * v5) = v4; /*0x408a7b*/
  }
  return v4 + 1; /*0x408a7e*/
}