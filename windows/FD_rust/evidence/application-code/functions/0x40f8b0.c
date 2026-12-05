// rea decompile_all
// name: sub_40F8B0
// address: 0x40f8b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40F8B0(_DWORD *this)
{
  volatile signed __int32 *v2; // eax
  volatile signed __int32 *v3; // eax
  volatile signed __int32 *v4; // eax
  volatile signed __int32 *v5; // eax
  volatile signed __int32 *v6; // eax
  volatile signed __int32 *v7; // eax

  v2 = (volatile signed __int32 *)(*(this + 172) - 16); /*0x40f8de*/
  if ( _InterlockedDecrement(v2 + 3) <= 0 ) /*0x40f8f6*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v2 + 4))(v2); /*0x40f900*/
  sub_41F914(this + 151); /*0x40f908*/
  v3 = (volatile signed __int32 *)(*(this + 149) - 16); /*0x40f913*/
  if ( _InterlockedDecrement(v3 + 3) <= 0 ) /*0x40f928*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v3 + 4))(v3); /*0x40f932*/
  v4 = (volatile signed __int32 *)(*(this + 127) - 16); /*0x40f93a*/
  if ( _InterlockedDecrement(v4 + 3) <= 0 ) /*0x40f94f*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v4 + 4))(v4); /*0x40f959*/
  v5 = (volatile signed __int32 *)(*(this + 126) - 16); /*0x40f961*/
  if ( _InterlockedDecrement(v5 + 3) <= 0 ) /*0x40f976*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v5 + 4))(v5); /*0x40f980*/
  v6 = (volatile signed __int32 *)(*(this + 125) - 16); /*0x40f988*/
  if ( _InterlockedDecrement(v6 + 3) <= 0 ) /*0x40f99d*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v6 + 4))(v6); /*0x40f9a7*/
  v7 = (volatile signed __int32 *)(*(this + 124) - 16); /*0x40f9af*/
  if ( _InterlockedDecrement(v7 + 3) <= 0 ) /*0x40f9c4*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v7 + 4))(v7); /*0x40f9ce*/
  sub_41F945(this + 103); /*0x40f9db*/
  sub_41F945(this + 82); /*0x40f9eb*/
  sub_4112E0(this + 50); /*0x40f9fb*/
  sub_41F914(this + 29); /*0x40fa08*/
  return sub_42070A(this); /*0x40fa1c*/
}