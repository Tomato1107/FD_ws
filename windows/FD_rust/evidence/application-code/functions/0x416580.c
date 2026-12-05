// rea decompile_all
// name: sub_416580
// address: 0x416580
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_DWORD *__thiscall sub_416580(_DWORD *this)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax

  v2 = sub_4200D6(); /*0x4165a8*/
  if ( !v2 ) /*0x4165b6*/
    sub_4010C0(-2147467259); /*0x4165bd*/
  *this = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x4165ce*/
  sub_407F50(this + 11); /*0x4165db*/
  v3 = sub_4200D6(); /*0x4165e0*/
  if ( !v3 ) /*0x4165e7*/
    sub_4010C0(-2147467259); /*0x4165ee*/
  *(this + 19) = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x4165ff*/
  v4 = sub_4200D6(); /*0x416602*/
  if ( !v4 ) /*0x416609*/
    sub_4010C0(-2147467259); /*0x416610*/
  *(this + 20) = (*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16; /*0x416621*/
  v5 = sub_4200D6(); /*0x416624*/
  if ( !v5 ) /*0x41662b*/
    sub_4010C0(-2147467259); /*0x416632*/
  *(this + 21) = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x416643*/
  v6 = sub_4200D6(); /*0x416646*/
  if ( !v6 ) /*0x41664d*/
    sub_4010C0(-2147467259); /*0x416654*/
  *(this + 22) = (*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16; /*0x416665*/
  v7 = sub_4200D6(); /*0x416668*/
  if ( !v7 ) /*0x41666f*/
    sub_4010C0(-2147467259); /*0x416676*/
  *(this + 23) = (*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16; /*0x416687*/
  v8 = sub_4200D6(); /*0x41668a*/
  if ( !v8 ) /*0x416691*/
    sub_4010C0(-2147467259); /*0x416698*/
  *(this + 24) = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x4166a9*/
  v9 = sub_4200D6(); /*0x4166ac*/
  if ( !v9 ) /*0x4166b3*/
    sub_4010C0(-2147467259); /*0x4166ba*/
  *(this + 25) = (*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16; /*0x4166cb*/
  return this; /*0x4166d0*/
}