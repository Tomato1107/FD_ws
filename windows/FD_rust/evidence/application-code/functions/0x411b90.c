// rea decompile_all
// name: sub_411B90
// address: 0x411b90
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_411B90(int this, int a2, unsigned __int8 *Str2)
{
  int v4; // ebp
  const unsigned __int8 *v5; // eax
  int v7; // eax

  v4 = CWnd::Default((CWnd *)this); /*0x411ba2*/
  v5 = *(const unsigned __int8 **)(this + 100); /*0x411ba4*/
  if ( !Str2 ) /*0x411ba8*/
  {
    if ( !*((_DWORD *)v5 - 3) ) /*0x411baa*/
      return v4; /*0x411bb5*/
    goto LABEL_5; /*0x411bad*/
  }
  if ( _mbscmp(v5, Str2) ) /*0x411bba*/
  {
LABEL_5:
    if ( Str2 ) /*0x411bc8*/
      v7 = strlen((const char *)Str2); /*0x411bd0*/
    else
      v7 = 0; /*0x411bca*/
    sub_402EF0((volatile signed __int32 **)(this + 100), (char *)Str2, v7); /*0x411be0*/
    InvalidateRect(*(HWND *)(this + 32), 0, 1); /*0x411bed*/
  }
  return v4; /*0x411baf*/
}