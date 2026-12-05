// rea decompile_all
// name: sub_414B60
// address: 0x414b60
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_414B60(int this, int a2)
{
  int result; // eax

  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this) = *(_WORD *)a2; /*0x414b73*/
  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this + 2) = *(_WORD *)(a2 + 11); /*0x414b84*/
  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this + 4) = *(_WORD *)(a2 + 4); /*0x414b96*/
  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this + 6) = *(_WORD *)(a2 + 2); /*0x414ba8*/
  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this + 8) = *(_WORD *)(a2 + 13); /*0x414bba*/
  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this + 10) = *(unsigned __int8 *)(a2 + 7); /*0x414bcc*/
  *(_WORD *)(16 * *(_DWORD *)(this + 160) + this + 12) = *(unsigned __int8 *)(a2 + 6); /*0x414bde*/
  *(_WORD *)(16 * (*(_DWORD *)(this + 160))++ + this + 14) = *(unsigned __int8 *)(a2 + 9); /*0x414bf1*/
  if ( *(int *)(this + 160) < 10 ) /*0x414c03*/
    return -1; /*0x414c1a*/
  result = sub_4146F0((__int16 *)this); /*0x414c07*/
  *(_DWORD *)(this + 160) = 0; /*0x414c0c*/
  return result; /*0x414c16*/
}