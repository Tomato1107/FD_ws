// rea decompile_all
// name: sub_4143E0
// address: 0x4143e0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_4143E0(CWnd *this)
{
  HDC v2; // edi
  _BYTE v3[4]; // [esp+Ch] [ebp-64h] BYREF
  HDC hdcDest; // [esp+10h] [ebp-60h]
  int v5; // [esp+6Ch] [ebp-4h]

  CPaintDC::CPaintDC((CPaintDC *)v3, this); /*0x414417*/
  v2 = (HDC)((char *)this + 108); /*0x41441c*/
  v5 = 0; /*0x414422*/
  sub_4141E0((int)this, (CWnd *)((char *)this + 108)); /*0x41442a*/
  CDC::SetMapMode((CDC *)v3, 2); /*0x414435*/
  CDC::SetStretchBltMode((CDC *)v3, 4); /*0x414440*/
  if ( this != (CWnd *)-108 ) /*0x414457*/
    v2 = (HDC)*((_DWORD *)this + 28); /*0x414459*/
  StretchBlt( /*0x414473*/
    hdcDest,
    0,
    0,
    *((_DWORD *)this + 146),
    -*((_DWORD *)this + 145),
    v2,
    0,
    0,
    *((_DWORD *)this + 146),
    *((_DWORD *)this + 145),
    0xCC0020u);
  CWnd::OnPaint(this); /*0x41447b*/
  v5 = -1; /*0x414484*/
  CPaintDC::~CPaintDC((CPaintDC *)v3); /*0x41448c*/
}