// rea decompile_all
// name: sub_408380
// address: 0x408380
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_408380(void *this)
{
  unsigned int i; // ebx
  _DWORD *j; // esi
  volatile signed __int32 *v4; // eax
  volatile signed __int32 *v5; // eax
  CPlex *v6; // ecx

  *(_DWORD *)this = &CMap<ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>>>,char const *,ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>>>,char const *>::`vftable'; /*0x408380*/
  if ( *((_DWORD *)this + 1) ) /*0x4082b6*/
  {
    for ( i = 0; i < *((_DWORD *)this + 2); ++i ) /*0x4082be*/
    {
      for ( j = *(_DWORD **)(*((_DWORD *)this + 1) + 4 * i); j; j = (_DWORD *)j[2] ) /*0x4082cc*/
      {
        v4 = (volatile signed __int32 *)(j[1] - 16); /*0x4082d3*/
        if ( _InterlockedDecrement(v4 + 3) <= 0 ) /*0x4082e3*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v4 + 4))(v4); /*0x4082ed*/
        v5 = (volatile signed __int32 *)(*j - 16); /*0x4082f1*/
        if ( _InterlockedDecrement(v5 + 3) <= 0 ) /*0x408301*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v5 + 4))(v5); /*0x40830b*/
      }
    }
  }
  operator delete(*((void **)this + 1)); /*0x408320*/
  v6 = (CPlex *)*((_DWORD *)this + 5); /*0x408325*/
  *((_DWORD *)this + 1) = 0; /*0x40832b*/
  *((_DWORD *)this + 3) = 0; /*0x40832e*/
  *((_DWORD *)this + 4) = 0; /*0x408331*/
  CPlex::FreeDataChain(v6); /*0x408334*/
  *((_DWORD *)this + 5) = 0; /*0x408339*/
}