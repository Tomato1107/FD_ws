// rea decompile_all
// name: sub_402EF0
// address: 0x402ef0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 *__thiscall sub_402EF0(volatile signed __int32 **this, char *Source, int SourceSize)
{
  volatile signed __int32 *result; // eax
  char *v5; // ecx
  unsigned int v6; // ebp
  char *v7; // edi
  volatile signed __int32 *v8; // eax

  if ( !SourceSize ) /*0x402efa*/
    return sub_402040(this); /*0x402efc*/
  v5 = Source; /*0x402f06*/
  if ( !Source ) /*0x402f0c*/
    goto LABEL_4; /*0x402f0c*/
  v6 = *((_DWORD *)*this - 3); /*0x402f1b*/
  v7 = (char *)(Source - (char *)*this); /*0x402f21*/
  if ( ((*((_DWORD *)*this - 2) - SourceSize) | (1 - *((_DWORD *)*this - 1))) < 0 ) /*0x402f32*/
  {
    sub_4020A0((int *)this, SourceSize); /*0x402f37*/
    v5 = Source; /*0x402f3c*/
  }
  v8 = *this; /*0x402f40*/
  if ( (unsigned int)v7 > v6 ) /*0x402f45*/
    memcpy_s((void *const)v8, *((_DWORD *)v8 - 2), v5, SourceSize); /*0x402f5d*/
  else
    memmove_s((void *const)v8, *((_DWORD *)v8 - 2), &v7[(_DWORD)v8], SourceSize); /*0x402f50*/
  if ( SourceSize < 0 || (result = *this, SourceSize > *((_DWORD *)*this - 2)) ) /*0x402f70*/
LABEL_4:
    sub_4010C0(-2147024809); /*0x402f13*/
  *((_DWORD *)result - 3) = SourceSize; /*0x402f72*/
  *((_BYTE *)*this + SourceSize) = 0; /*0x402f77*/
  return result; /*0x402f01*/
}