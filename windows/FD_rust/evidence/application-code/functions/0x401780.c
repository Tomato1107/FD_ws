// rea decompile_all
// name: sub_401780
// address: 0x401780
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_401780(HWND this, struct CDataExchange *a2)
{
  DDX_Control(a2, 0x4E2u, this + 231); /*0x401795*/
  DDX_Control(a2, 0x4DFu, this + 29); /*0x4017a4*/
  DDX_Control(a2, 0x48Du, this + 50); /*0x4017b6*/
  DDX_Control(a2, 0x48Eu, this + 71); /*0x4017c8*/
  DDX_Control(a2, 0x48Fu, this + 92); /*0x4017da*/
  DDX_Control(a2, 0x435u, this + 113); /*0x4017ec*/
  DDX_Control(a2, 0x490u, this + 134); /*0x4017fe*/
  DDX_Control(a2, 0x492u, this + 155); /*0x401810*/
  DDX_Control(a2, 0x494u, this + 176); /*0x401822*/
  DDX_Control(a2, 0x495u, this + 197); /*0x401834*/
}