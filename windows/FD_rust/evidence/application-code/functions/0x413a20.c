// rea decompile_all
// name: sub_413A20
// address: 0x413a20
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_413A20(CPlex **this)
{
  *this = (CPlex *)&CPIC::`vftable'; /*0x413a48*/
  sub_413470(this + 138); /*0x413a5c*/
  sub_413470(this + 131); /*0x413a6c*/
  sub_413470(this + 124); /*0x413a7c*/
  sub_413470(this + 117); /*0x413a8c*/
  sub_413470(this + 110); /*0x413a9c*/
  sub_413470(this + 103); /*0x413aac*/
  sub_413470(this + 96); /*0x413abc*/
  sub_413470(this + 89); /*0x413acc*/
  sub_413470(this + 82); /*0x413adc*/
  sub_413470(this + 75); /*0x413aec*/
  sub_413470(this + 68); /*0x413afc*/
  sub_413470(this + 61); /*0x413b0c*/
  sub_413470(this + 54); /*0x413b1c*/
  sub_413470(this + 47); /*0x413b2c*/
  sub_413470(this + 40); /*0x413b3c*/
  sub_413470(this + 33); /*0x413b4c*/
  *(this + 31) = (CPlex *)&CBitmap::`vftable'; /*0x413b59*/
  sub_411330((CGdiObject *)(this + 31)); /*0x413b5f*/
  CDC::~CDC((CDC *)(this + 27)); /*0x413b6c*/
  CWnd::~CWnd((CWnd *)this); /*0x413b7b*/
}