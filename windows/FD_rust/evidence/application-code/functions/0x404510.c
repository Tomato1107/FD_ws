// rea decompile_all
// name: sub_404510
// address: 0x404510
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

volatile signed __int32 **__thiscall sub_404510(volatile signed __int32 **this, char *Source)
{
  int v3; // eax
  HMODULE StringResourceHandle; // eax
  int v5; // eax

  v3 = sub_4200D6(); /*0x404539*/
  if ( !v3 ) /*0x404547*/
    sub_4010C0(-2147467259); /*0x40454e*/
  *this = (volatile signed __int32 *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x40455f*/
  if ( !Source ) /*0x40456f*/
  {
    v5 = 0; /*0x404591*/
LABEL_9:
    sub_402EF0(this, Source, v5); /*0x4045a9*/
    return this; /*0x4045ad*/
  }
  if ( ((unsigned int)Source & 0xFFFF0000) != 0 ) /*0x404577*/
  {
    v5 = strlen(Source); /*0x404597*/
    goto LABEL_9; /*0x404597*/
  }
  StringResourceHandle = AfxFindStringResourceHandle((unsigned __int16)Source); /*0x40457d*/
  if ( StringResourceHandle ) /*0x404584*/
    sub_402E30((int *)this, StringResourceHandle, (unsigned __int16)Source); /*0x40458a*/
  return this; /*0x4045b4*/
}