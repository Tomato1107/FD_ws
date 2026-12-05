// rea decompile_all
// name: sub_411460
// address: 0x411460
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

HDC *__thiscall sub_411460(HDC *this, HDC a2)
{
  char *v3; // ebp
  bool v4; // zf
  HDC CompatibleDC; // eax
  HBITMAP CompatibleBitmap; // eax
  struct CGdiObject *v7; // eax
  int v8; // edx
  _BYTE v10[8]; // [esp+18h] [ebp-14h] BYREF
  int v11; // [esp+28h] [ebp-4h]

  CDC::CDC((CDC *)this); /*0x41148d*/
  v3 = (char *)(this + 4); /*0x411494*/
  *this = (HDC)&CMemDC::`vftable'; /*0x411497*/
  v11 = 0; /*0x41149d*/
  *(this + 5) = 0; /*0x4114a1*/
  *(this + 4) = (HDC)&CBitmap::`vftable'; /*0x4114a4*/
  *(this + 7) = a2; /*0x4114b1*/
  *(this + 6) = 0; /*0x4114b4*/
  v4 = *((_DWORD *)a2 + 3) == 0; /*0x4114b7*/
  LOBYTE(v11) = 1; /*0x4114ba*/
  *(this + 12) = (HDC)v4; /*0x4114c2*/
  if ( v4 ) /*0x4114c7*/
  {
    (*(void (__thiscall **)(HDC, char *))(*(_DWORD *)a2 + 80))(a2, (char *)this + 32); /*0x4114d4*/
    CompatibleDC = CreateCompatibleDC(*((HDC *)a2 + 1)); /*0x4114da*/
    CDC::Attach((CDC *)this, CompatibleDC); /*0x4114e3*/
    CompatibleBitmap = CreateCompatibleBitmap( /*0x4114f9*/
                         *((HDC *)a2 + 1),
                         (char *)*(this + 10) - (char *)*(this + 8),
                         (char *)*(this + 11) - (char *)*(this + 9));
    CGdiObject::Attach((CGdiObject *)(this + 4), CompatibleBitmap); /*0x411502*/
    if ( this != (HDC *)-16 ) /*0x411509*/
      v3 = (char *)*(this + 5); /*0x41150b*/
    v7 = CDC::SelectGdiObject(*(this + 1), v3); /*0x411513*/
    v8 = (int)*(this + 9); /*0x411518*/
    *(this + 6) = (HDC)v7; /*0x41151b*/
    CDC::SetWindowOrg(this, v10, *(this + 8), v8); /*0x411529*/
  }
  else
  {
    *(this + 3) = (HDC)*((_DWORD *)a2 + 3); /*0x411533*/
    *(this + 1) = (HDC)*((_DWORD *)a2 + 1); /*0x411539*/
    *(this + 2) = (HDC)*((_DWORD *)a2 + 2); /*0x41153f*/
  }
  return this; /*0x411544*/
}