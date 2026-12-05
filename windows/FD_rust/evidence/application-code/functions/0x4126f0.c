// rea decompile_all
// name: sub_4126F0
// address: 0x4126f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void **__thiscall sub_4126F0(int *this, void **a2, signed int DestinationSize)
{
  signed int v3; // esi
  int v5; // eax
  signed int v6; // edi
  volatile signed __int32 *v7; // ecx
  int v9; // eax
  int (__stdcall ***v10)(signed int, int); // eax
  int v11; // eax

  v3 = DestinationSize; /*0x4126f3*/
  if ( DestinationSize < 0 ) /*0x412704*/
    v3 = 0; /*0x412706*/
  v5 = *this; /*0x412708*/
  v6 = *(_DWORD *)(*this - 12); /*0x41270a*/
  if ( v3 < v6 ) /*0x41270f*/
  {
    v9 = *(_DWORD *)(v5 - 16); /*0x41272f*/
    if ( !v9 || (v10 = (int (__stdcall ***)(signed int, int))(*(int (__thiscall **)(int))(*(_DWORD *)v9 + 16))(v9)) == 0 ) /*0x412741*/
    {
      v11 = sub_4200D6(); /*0x412743*/
      v10 = (int (__stdcall ***)(signed int, int))(*(int (__thiscall **)(int))(*(_DWORD *)v11 + 16))(v11); /*0x41274f*/
    }
    sub_4125A0(a2, (void *)(v6 + *this - v3), v3, v10); /*0x412760*/
    return a2; /*0x412766*/
  }
  else
  {
    v7 = sub_4020F0((volatile signed __int32 *)(v5 - 16)); /*0x41271d*/
    *a2 = (void *)(v7 + 4); /*0x412728*/
    return a2; /*0x41271f*/
  }
}