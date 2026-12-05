// rea decompile_all
// name: sub_4032A0
// address: 0x4032a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4032A0(int *this, char *String, int MaxCount)
{
  signed int v4; // esi
  char *v5; // ebx
  rsize_t v6; // ebp
  int v7; // esi
  int v8; // eax
  char *v9; // ebx
  int result; // eax
  unsigned int v11; // [esp+Ch] [ebp-4h]

  v4 = *(_DWORD *)(*this - 12); /*0x4032ac*/
  v5 = &String[-*this]; /*0x4032b1*/
  v11 = v4; /*0x4032b7*/
  if ( MaxCount < 0 ) /*0x4032bd*/
    sub_4010C0(-2147024809); /*0x4032c4*/
  if ( String ) /*0x4032cc*/
    v6 = strnlen(String, MaxCount); /*0x4032dc*/
  else
    v6 = 0; /*0x4032ce*/
  if ( (int)(0x7FFFFFFF - v6) < v4 ) /*0x4032e7*/
    goto LABEL_7; /*0x4032e7*/
  v7 = v6 + v4; /*0x4032fb*/
  if ( ((*(_DWORD *)(*this - 8) - v7) | (1 - *(_DWORD *)(*this - 16 + 12))) < 0 ) /*0x403309*/
    sub_4020A0(this, v7); /*0x40330e*/
  v8 = *this; /*0x403317*/
  v9 = (unsigned int)v5 > v11 ? String : &v5[v8];
  memcpy_s((void *const)(v11 + v8), v6, v9, v6); /*0x40332b*/
  if ( v7 < 0 || v7 > *(_DWORD *)(*this - 8) ) /*0x40333c*/
LABEL_7:
    sub_4010C0(-2147024809); /*0x4032ee*/
  *(_DWORD *)(*this - 12) = v7; /*0x40333e*/
  result = *this; /*0x403341*/
  *(_BYTE *)(v7 + *this) = 0; /*0x403345*/
  return result; /*0x403344*/
}