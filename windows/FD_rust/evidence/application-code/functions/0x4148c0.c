// rea decompile_all
// name: sub_4148C0
// address: 0x4148c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4148C0(volatile signed __int32 **this, int a2, int a3)
{
  int v4; // esi
  int v5; // eax
  int v6; // eax

  sub_4033C0(this + 42, (char **)&a2); /*0x4148f6*/
  sub_4033C0(this + 43, (char **)&a3); /*0x414906*/
  v4 = sub_4144D0((int)this, 0); /*0x414914*/
  v5 = a2 - 16; /*0x41491a*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a2 - 16 + 12)) <= 0 ) /*0x41492f*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v5 + 4))(v5); /*0x414939*/
  v6 = a3 - 16; /*0x41493f*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(a3 - 16 + 12)) <= 0 ) /*0x414957*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v6 + 4))(v6); /*0x414961*/
  return v4; /*0x414965*/
}