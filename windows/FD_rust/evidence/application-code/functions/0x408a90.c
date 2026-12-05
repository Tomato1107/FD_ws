// rea decompile_all
// name: sub_408A90
// address: 0x408a90
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_408A90(_DWORD *this, CArchive *Source)
{
  CArchive *v3; // edi
  unsigned int i; // ebp
  int j; // esi
  unsigned int Count; // ebp
  char *v7; // esi
  volatile signed __int32 **v8; // ecx
  int v9; // edx
  void *v10[2]; // [esp+14h] [ebp-14h] BYREF
  int v11; // [esp+24h] [ebp-4h]

  v3 = Source; /*0x408ab9*/
  if ( (*((_BYTE *)Source + 24) & 1) != 0 ) /*0x408ac4*/
  {
    Count = CArchive::ReadCount(Source); /*0x408b1e*/
    while ( Count ) /*0x408b22*/
    {
      --Count; /*0x408b3b*/
      `eh vector constructor iterator'( /*0x408b3c*/
        v10,
        4u,
        1,
        (void (__thiscall *)(void *))sub_402200,
        (void (__thiscall *)(void *))sub_402020);
      v11 = 0; /*0x408b54*/
      `eh vector constructor iterator'( /*0x408b5c*/
        &Source,
        4u,
        1,
        (void (__thiscall *)(void *))sub_402200,
        (void (__thiscall *)(void *))sub_402020);
      LOBYTE(v11) = 1; /*0x408b69*/
      SerializeElements<ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>>>>(v3, v10, 1); /*0x408b6e*/
      SerializeElements<ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>>>>(v3, &Source, 1); /*0x408b7b*/
      v7 = (char *)Source; /*0x408b84*/
      v8 = (volatile signed __int32 **)sub_408A20(this, (char *)v10[0]); /*0x408b90*/
      if ( v7 ) /*0x408b94*/
      {
        v10[1] = v7 + 1; /*0x408b9f*/
        v9 = strlen(v7); /*0x408baa*/
      }
      else
      {
        v9 = 0; /*0x408b96*/
      }
      sub_402EF0(v8, v7, v9); /*0x408bb0*/
      LOBYTE(v11) = 0; /*0x408bc3*/
      `eh vector destructor iterator'(&Source, 4u, 1, (void (__thiscall *)(void *))sub_402020); /*0x408bc8*/
      v11 = -1; /*0x408bdb*/
      `eh vector destructor iterator'(v10, 4u, 1, (void (__thiscall *)(void *))sub_402020); /*0x408be3*/
    }
  }
  else
  {
    CArchive::WriteCount(Source, *(this + 3)); /*0x408acc*/
    if ( *(this + 3) ) /*0x408ad1*/
    {
      for ( i = 0; i < *(this + 2); ++i ) /*0x408add*/
      {
        for ( j = *(_DWORD *)(*(this + 1) + 4 * i); j; j = *(_DWORD *)(j + 8) ) /*0x408aee*/
        {
          SerializeElements<ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>>>>(v3, j, 1); /*0x408af4*/
          SerializeElements<ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>>>>(v3, j + 4, 1); /*0x408b00*/
        }
      }
    }
  }
}