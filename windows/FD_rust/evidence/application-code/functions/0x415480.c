// rea decompile_all
// name: sub_415480
// address: 0x415480
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415480(_DWORD *this, DWORD a2)
{
  int v2; // esi
  void *v3; // ecx
  struct _COMMTIMEOUTS CommTimeouts; // [esp+4h] [ebp-14h] BYREF

  v2 = *(this + 258); /*0x415488*/
  *(this + 258) = a2; /*0x41548e*/
  v3 = (void *)*(this + 262); /*0x415494*/
  CommTimeouts.ReadTotalTimeoutConstant = a2; /*0x41549a*/
  CommTimeouts.WriteTotalTimeoutConstant = a2; /*0x41549e*/
  CommTimeouts.ReadIntervalTimeout = 0; /*0x4154aa*/
  CommTimeouts.ReadTotalTimeoutMultiplier = 0; /*0x4154ae*/
  CommTimeouts.WriteTotalTimeoutMultiplier = 0; /*0x4154b2*/
  SetCommTimeouts(v3, &CommTimeouts); /*0x4154b6*/
  return v2; /*0x4154be*/
}