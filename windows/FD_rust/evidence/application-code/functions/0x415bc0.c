// rea decompile_all
// name: sub_415BC0
// address: 0x415bc0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415BC0(void *this, _BYTE *a2, unsigned __int8 a3, char a4, _BYTE *a5, unsigned __int8 a6)
{
  void (__thiscall *v8)(void *, _BYTE *, int); // edx
  char v9; // bl
  int v10; // ecx
  _BYTE *v11; // eax
  int v13; // [esp+14h] [ebp-14h]
  _BYTE v14[8]; // [esp+1Ch] [ebp-Ch] BYREF

  (*(void (__thiscall **)(void *))(*(_DWORD *)this + 12))(this); /*0x415be1*/
  v8 = *(void (__thiscall **)(void *, _BYTE *, int))(*(_DWORD *)this + 4); /*0x415be9*/
  v14[0] = -1; /*0x415bf8*/
  v14[1] = -1; /*0x415bfc*/
  v14[5] = a4; /*0x415c04*/
  v14[6] = a6; /*0x415c0e*/
  v14[2] = -2; /*0x415c18*/
  v14[3] = a3 * (a6 + 1) + 4; /*0x415c1d*/
  v14[4] = -125; /*0x415c21*/
  v8(this, v14, 7); /*0x415c26*/
  v9 = a6 + a4 + a3 * (a6 + 1) + 4 - 127; /*0x415c36*/
  if ( a3 ) /*0x415c3b*/
  {
    v13 = a3; /*0x415c47*/
    do /*0x415c8e*/
    {
      (**(void (__thiscall ***)(void *, _DWORD))this)(this, (unsigned __int8)*a2); /*0x415c5a*/
      (*(void (__thiscall **)(void *, _BYTE *, _DWORD))(*(_DWORD *)this + 4))(this, a5, a6); /*0x415c69*/
      v9 += *a2; /*0x415c6b*/
      if ( a6 ) /*0x415c72*/
      {
        v10 = a6; /*0x415c74*/
        v11 = a5; /*0x415c78*/
        do /*0x415c86*/
        {
          v9 += *v11++; /*0x415c80*/
          --v10; /*0x415c83*/
        }
        while ( v10 ); /*0x415c86*/
      }
      ++a2; /*0x415c88*/
      --v13; /*0x415c89*/
    }
    while ( v13 ); /*0x415c8e*/
  }
  (**(void (__thiscall ***)(void *, _DWORD))this)(this, (unsigned __int8)~v9); /*0x415c9c*/
  return (*(int (__thiscall **)(void *))(*(_DWORD *)this + 16))(this); /*0x415ca7*/
}