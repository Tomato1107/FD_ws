// rea decompile_all
// name: sub_415660
// address: 0x415660
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_415660(_DWORD *this)
{
  *this = &CSCComm::`vftable'; /*0x415678*/
  `eh vector constructor iterator'( /*0x41567e*/
    this + 1,
    4u,
    256,
    (void (__thiscall *)(void *))sub_402200,
    (void (__thiscall *)(void *))sub_402020);
  *(this + 262) = -1; /*0x415686*/
  *(this + 257) = -1; /*0x41568c*/
  *(this + 258) = 62; /*0x415692*/
  *(this + 259) = 50; /*0x41569c*/
  *(this + 260) = 115200; /*0x4156a6*/
  *(this + 261) = 0; /*0x4156b0*/
  return this; /*0x4156bc*/
}