// rea decompile_all
// name: sub_4164D0
// address: 0x4164d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_4164D0(_DWORD *this, int a2, int a3)
{
  int v3; // ebx
  int v4; // esi
  int v5; // edx
  int v6; // eax
  int v7; // edi
  rsize_t v8; // ebp
  errno_t v9; // eax
  _DWORD *v11; // [esp+Ch] [ebp-4h]

  v3 = a2; /*0x4164d2*/
  v11 = this; /*0x4164d8*/
  if ( a2 < 0 ) /*0x4164de*/
    v3 = 0; /*0x4164e0*/
  v4 = a3; /*0x4164e2*/
  if ( a3 < 0 ) /*0x4164e8*/
    v4 = 0; /*0x4164ea*/
  v5 = *this; /*0x4164ec*/
  v6 = *(_DWORD *)(*this - 12); /*0x4164ee*/
  if ( 0x7FFFFFFF - v4 < v3 ) /*0x4164fa*/
    goto LABEL_15; /*0x4164fa*/
  if ( v3 + v4 > v6 ) /*0x416501*/
    v4 = v6 - v3; /*0x416505*/
  if ( v4 > 0 ) /*0x416509*/
  {
    v7 = *(_DWORD *)(*this - 12) - v4; /*0x416512*/
    v8 = v6 - v3 - v4 + 1; /*0x416519*/
    if ( *(int *)(v5 - 4) > 1 ) /*0x41651b*/
    {
      sub_401350(this, *(_DWORD *)(v5 - 12)); /*0x416521*/
      this = v11; /*0x416526*/
    }
    v9 = memmove_s((void *const)(*this + v3), v8, (const void *const)(*this + v3 + v4), v8); /*0x416535*/
    sub_408C40(v9); /*0x41653b*/
    if ( v7 >= 0 ) /*0x416546*/
    {
      this = v11; /*0x416548*/
      if ( v7 <= *(_DWORD *)(*v11 - 8) ) /*0x416551*/
      {
        *(_DWORD *)(*v11 - 12) = v7; /*0x416553*/
        *(_BYTE *)(v7 + *v11) = 0; /*0x416558*/
        return *(_DWORD *)(*this - 12); /*0x416558*/
      }
    }
LABEL_15:
    sub_4010C0(-2147024809); /*0x416568*/
  }
  return *(_DWORD *)(*this - 12); /*0x416561*/
}