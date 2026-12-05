// rea decompile_all
// name: sub_4162E0
// address: 0x4162e0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4162E0(
        char *this,
        _BYTE *a2,
        unsigned __int8 a3,
        __int16 a4,
        char a5,
        unsigned __int16 a6,
        unsigned __int16 a7)
{
  __int16 v7; // ax
  char v10; // [esp+8h] [ebp-Ch] BYREF
  char v11; // [esp+9h] [ebp-Bh] BYREF
  char v12; // [esp+Ah] [ebp-Ah] BYREF
  char v13; // [esp+Bh] [ebp-9h] BYREF
  char v14; // [esp+Ch] [ebp-8h] BYREF
  char v15; // [esp+Dh] [ebp-7h] BYREF
  _BYTE v16[2]; // [esp+Eh] [ebp-6h] BYREF

  v7 = a4; /*0x4162ee*/
  if ( a4 < 0 ) /*0x4162fd*/
    v7 = -a4 | 0x8000; /*0x416306*/
  v10 = a5; /*0x416311*/
  sub_415AC0(this, &v11, &v12, v7); /*0x416321*/
  sub_415AC0(this, &v13, &v14, a7); /*0x416338*/
  sub_415AC0(this, &v15, v16, a6); /*0x41634f*/
  return sub_415BC0(this, a2, a3, *(this + 12), &v10, 7u); /*0x41636d*/
}