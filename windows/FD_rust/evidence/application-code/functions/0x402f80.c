// rea decompile_all
// name: sub_402F80
// address: 0x402f80
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_402F80(int *this, char *Format, va_list ArgList)
{
  int v4; // esi
  int result; // eax

  if ( !Format ) /*0x402f8a*/
    sub_4010C0(-2147024809); /*0x402f91*/
  v4 = vprintf(Format, ArgList); /*0x402fa3*/
  if ( ((*(_DWORD *)(*this - 8) - v4) | (1 - *(_DWORD *)(*this - 16 + 12))) < 0 ) /*0x402fbc*/
    sub_4020A0(this, v4); /*0x402fc1*/
  vsprintf_s((char *const)*this, v4 + 1, Format, ArgList); /*0x402fcf*/
  if ( v4 < 0 || (result = *this, v4 > *(_DWORD *)(*this - 8)) ) /*0x402fe0*/
    sub_4010C0(-2147024809); /*0x402ff7*/
  *(_DWORD *)(result - 12) = v4; /*0x402fe2*/
  *(_BYTE *)(v4 + *this) = 0; /*0x402fe7*/
  return result; /*0x402fed*/
}