// rea decompile_all
// name: sub_401350
// address: 0x401350
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_401350(_DWORD *this, int a2)
{
  int v2; // ebx
  volatile signed __int32 *v3; // esi
  int (__thiscall ***v4)(_DWORD, int, int); // eax
  int v5; // ebp
  int v6; // edi
  int result; // eax

  v2 = *(_DWORD *)(*this - 12); /*0x401356*/
  v3 = (volatile signed __int32 *)(*this - 16); /*0x401359*/
  v4 = (int (__thiscall ***)(_DWORD, int, int))(*(int (__thiscall **)(volatile signed __int32))(**(_DWORD **)v3 + 16))(*v3); /*0x401368*/
  v5 = a2; /*0x40136c*/
  v6 = (**v4)(v4, a2, 1); /*0x401379*/
  if ( !v6 ) /*0x40137d*/
    sub_401340(); /*0x40137f*/
  if ( v2 < a2 ) /*0x401386*/
    v5 = v2; /*0x401388*/
  memcpy_s((void *const)(v6 + 16), v5 + 1, (const void *const)(v3 + 4), v5 + 1); /*0x401397*/
  *(_DWORD *)(v6 + 4) = v2; /*0x40139f*/
  result = _InterlockedDecrement(v3 + 3); /*0x4013ac*/
  if ( result <= 0 ) /*0x4013af*/
    result = (*(int (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v3 + 4))(v3); /*0x4013b9*/
  *this = v6 + 16; /*0x4013c1*/
  return result; /*0x4013bf*/
}