// rea decompile_all
// name: sub_409290
// address: 0x409290
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409290(_DWORD *this, int a2)
{
  const char *v4; // ebp
  int v5; // ebx
  const char *v6; // ebp
  int v7; // ebx
  const char *v8; // ebp
  int v9; // ebx
  const char *v10; // ebp
  int v11; // ebx
  const char *v12; // ebp
  int v13; // ebx
  const char *v14; // ebp
  int v15; // ebx
  const char *v16; // ebp
  int v17; // ebx

  *(this + 2987) = 0; /*0x40929c*/
  *(this + 2988) = 0; /*0x4092a2*/
  *(this + 2989) = 0; /*0x4092a8*/
  *(this + 2992) = 0; /*0x4092ae*/
  *(this + 2993) = 0; /*0x4092b4*/
  *(this + 2990) = 0; /*0x4092ba*/
  *(this + 2991) = 0; /*0x4092c0*/
  while ( _mbscmp(*(const unsigned __int8 **)a2, "NULL") ) /*0x4092d8*/
  {
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "INFO") ) /*0x4092e7*/
    {
      if ( !*(this + 2987) ) /*0x4092f3*/
        *(this + 2994) = atoi(*(const char **)a2); /*0x409306*/
      v4 = *(const char **)(a2 + 8); /*0x40930e*/
      v5 = atoi(*(const char **)a2) - *(this + 2994); /*0x409319*/
      *(this + 2987) = v5 + atoi(v4); /*0x40932a*/
    }
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "EPROM") ) /*0x409339*/
    {
      if ( !*(this + 2988) ) /*0x409345*/
        *(this + 2995) = atoi(*(const char **)a2); /*0x409358*/
      v6 = *(const char **)(a2 + 8); /*0x409360*/
      v7 = atoi(*(const char **)a2) - *(this + 2995); /*0x40936b*/
      *(this + 2988) = v7 + atoi(v6); /*0x40937c*/
    }
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "EPROM1") ) /*0x40938b*/
    {
      if ( !*(this + 2992) ) /*0x409397*/
        *(this + 2999) = atoi(*(const char **)a2); /*0x4093aa*/
      v8 = *(const char **)(a2 + 8); /*0x4093b2*/
      v9 = atoi(*(const char **)a2) - *(this + 2999); /*0x4093bd*/
      *(this + 2992) = v9 + atoi(v8); /*0x4093ce*/
    }
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "SRAM") ) /*0x4093dd*/
    {
      if ( !*(this + 2989) ) /*0x4093e9*/
        *(this + 2996) = atoi(*(const char **)a2); /*0x4093fc*/
      v10 = *(const char **)(a2 + 8); /*0x409404*/
      v11 = atoi(*(const char **)a2) - *(this + 2996); /*0x40940f*/
      *(this + 2989) = v11 + atoi(v10); /*0x409420*/
    }
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "SRAM1") ) /*0x40942f*/
    {
      if ( !*(this + 2993) ) /*0x40943b*/
        *(this + 3000) = atoi(*(const char **)a2); /*0x40944e*/
      v12 = *(const char **)(a2 + 8); /*0x409456*/
      v13 = atoi(*(const char **)a2) - *(this + 3000); /*0x409461*/
      *(this + 2993) = v13 + atoi(v12); /*0x409472*/
    }
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "RONLY") ) /*0x409481*/
    {
      if ( !*(this + 2990) ) /*0x40948d*/
        *(this + 2997) = atoi(*(const char **)a2); /*0x4094a0*/
      v14 = *(const char **)(a2 + 8); /*0x4094a8*/
      v15 = atoi(*(const char **)a2) - *(this + 2997); /*0x4094b3*/
      *(this + 2990) = v15 + atoi(v14); /*0x4094c4*/
    }
    if ( !_mbscmp(*(const unsigned __int8 **)(a2 + 20), "DEFAULT") ) /*0x4094d3*/
    {
      if ( !*(this + 2991) ) /*0x4094df*/
        *(this + 2998) = atoi(*(const char **)a2); /*0x4094f2*/
      v16 = *(const char **)(a2 + 8); /*0x4094fa*/
      v17 = atoi(*(const char **)a2) - *(this + 2998); /*0x409505*/
      *(this + 2991) = v17 + atoi(v16); /*0x409516*/
    }
    a2 += 36; /*0x40951c*/
  }
  return *(this + 2987) /*0x409550*/
       + *(this + 2989)
       + *(this + 2991)
       + *(this + 2993)
       + *(this + 2988)
       + *(this + 2990)
       + *(this + 2992);
}