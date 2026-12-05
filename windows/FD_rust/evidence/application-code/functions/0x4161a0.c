// rea decompile_all
// name: sub_4161A0
// address: 0x4161a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4161A0(_BYTE *this, int a2, __int16 a3, char a4, unsigned __int16 a5, unsigned __int16 a6)
{
  __int16 v6; // ax
  char v9; // [esp+4h] [ebp-Ch] BYREF
  char v10; // [esp+5h] [ebp-Bh] BYREF
  char v11; // [esp+6h] [ebp-Ah] BYREF
  char v12; // [esp+7h] [ebp-9h] BYREF
  char v13; // [esp+8h] [ebp-8h] BYREF
  char v14; // [esp+9h] [ebp-7h] BYREF
  _BYTE v15[2]; // [esp+Ah] [ebp-6h] BYREF

  v6 = a3; /*0x4161ae*/
  if ( a3 < 0 ) /*0x4161b8*/
    v6 = -a3 | 0x8000; /*0x4161c1*/
  v9 = a4; /*0x4161cc*/
  sub_415AC0(this, &v10, &v11, v6); /*0x4161dc*/
  sub_415AC0(this, &v12, &v13, a6); /*0x4161f3*/
  sub_415AC0(this, &v14, v15, a5); /*0x41620a*/
  return sub_415FF0((int *)this, a2, *(this + 12), &v9, 7u); /*0x416227*/
}