// rea decompile_all
// name: sub_412770
// address: 0x412770
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void **__thiscall sub_412770(void **this, void **a2, signed int DestinationSize)
{
  signed int v3; // esi
  _DWORD *v5; // eax
  volatile signed __int32 *v6; // ecx
  int v8; // ecx
  int (__stdcall ***v9)(signed int, int); // eax
  int v10; // eax

  v3 = DestinationSize; /*0x412772*/
  if ( DestinationSize < 0 ) /*0x412783*/
    v3 = 0; /*0x412785*/
  v5 = *this; /*0x412787*/
  if ( v3 < *((_DWORD *)*this - 3) ) /*0x41278c*/
  {
    v8 = *(v5 - 4); /*0x4127ab*/
    if ( !v8 || (v9 = (int (__stdcall ***)(signed int, int))(*(int (__thiscall **)(int))(*(_DWORD *)v8 + 16))(v8)) == 0 ) /*0x4127bb*/
    {
      v10 = sub_4200D6(); /*0x4127bd*/
      v9 = (int (__stdcall ***)(signed int, int))(*(int (__thiscall **)(int))(*(_DWORD *)v10 + 16))(v10); /*0x4127c9*/
    }
    sub_4125A0(a2, *this, v3, v9); /*0x4127d6*/
    return a2; /*0x4127dc*/
  }
  else
  {
    v6 = sub_4020F0(v5 - 4); /*0x41279a*/
    *a2 = (void *)(v6 + 4); /*0x4127a4*/
    return a2; /*0x41279c*/
  }
}