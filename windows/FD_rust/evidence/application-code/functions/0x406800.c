// rea decompile_all
// name: sub_406800
// address: 0x406800
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __cdecl sub_406800(int *a1, void *Source, rsize_t DestinationSize, void *a4, rsize_t SourceSize)
{
  int v5; // esi
  int v6; // ebp
  int result; // eax

  v5 = DestinationSize + SourceSize; /*0x40680f*/
  if ( (((*(_DWORD *)(*a1 - 8) - (DestinationSize + SourceSize)) | (1 - *(_DWORD *)(*a1 - 16 + 12))) & 0x80000000) != 0 ) /*0x406826*/
    sub_4020A0(a1, DestinationSize + SourceSize); /*0x40682b*/
  v6 = *a1; /*0x406835*/
  memcpy_s((void *const)*a1, DestinationSize, Source, DestinationSize); /*0x40683b*/
  memcpy_s((void *const)(DestinationSize + v6), SourceSize, a4, SourceSize); /*0x40684e*/
  if ( v5 < 0 || (result = *a1, v5 > *(_DWORD *)(*a1 - 8)) ) /*0x406860*/
    sub_4010C0(-2147024809); /*0x406874*/
  *(_DWORD *)(result - 12) = v5; /*0x406862*/
  *(_BYTE *)(v5 + *a1) = 0; /*0x406868*/
  return result; /*0x406867*/
}