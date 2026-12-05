// rea decompile_all
// name: sub_4125A0
// address: 0x4125a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void **__thiscall sub_4125A0(
        void **this,
        void *Source,
        signed int DestinationSize,
        int (__stdcall ***a4)(signed int, int))
{
  int v5; // eax
  void *v6; // eax

  if ( !a4 ) /*0x4125a9*/
    sub_4010C0(-2147467259); /*0x4125b0*/
  if ( !Source && DestinationSize ) /*0x4125c5*/
    goto LABEL_5; /*0x4125c5*/
  v5 = (**a4)(DestinationSize, 1); /*0x4125d8*/
  if ( !v5 ) /*0x4125dc*/
    sub_401340(); /*0x4125de*/
  v6 = (void *)(v5 + 16); /*0x4125e3*/
  *this = v6; /*0x4125e6*/
  if ( DestinationSize < 0 || DestinationSize > *((_DWORD *)v6 - 2) ) /*0x4125ef*/
LABEL_5:
    sub_4010C0(-2147024809); /*0x4125cc*/
  *((_DWORD *)v6 - 3) = DestinationSize; /*0x4125f1*/
  *((_BYTE *)*this + DestinationSize) = 0; /*0x4125f8*/
  memcpy_s(*this, DestinationSize, Source, DestinationSize); /*0x412600*/
  return this; /*0x41260c*/
}