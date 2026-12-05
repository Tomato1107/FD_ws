// rea decompile_all
// name: sub_415B00
// address: 0x415b00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415B00(int *this, char a2, char a3, _BYTE *a4, unsigned __int8 a5, char a6)
{
  int v7; // eax
  char v8; // bl
  void (__thiscall *v9)(void *, _BYTE *, int); // edx
  char v10; // bl
  _BYTE *v11; // eax
  int v12; // ecx
  int v14; // [esp-4h] [ebp-1Ch]
  _BYTE v15[8]; // [esp+Ch] [ebp-Ch] BYREF

  v15[0] = -1; /*0x415b1d*/
  v15[1] = -1; /*0x415b21*/
  v15[2] = a2; /*0x415b29*/
  v7 = *this; /*0x415b2d*/
  v15[4] = a6; /*0x415b2f*/
  v8 = 2; /*0x415b33*/
  if ( a4 ) /*0x415b3b*/
  {
    v8 = a5 + 3; /*0x415b45*/
    v15[5] = a3; /*0x415b48*/
    v14 = 6; /*0x415b4c*/
  }
  else
  {
    v14 = 5; /*0x415b50*/
  }
  v9 = *(void (__thiscall **)(void *, _BYTE *, int))(v7 + 4); /*0x415b52*/
  v15[3] = v8; /*0x415b58*/
  v9(this, v15, v14); /*0x415b5c*/
  v10 = a6 + a3 + a2 + v8; /*0x415b6a*/
  if ( a4 && a5 ) /*0x415b74*/
  {
    v11 = a4; /*0x415b76*/
    v12 = a5; /*0x415b78*/
    do /*0x415b86*/
    {
      v10 += *v11++; /*0x415b80*/
      --v12; /*0x415b83*/
    }
    while ( v12 ); /*0x415b86*/
  }
  (*(void (__thiscall **)(int *, _BYTE *, _DWORD))(*this + 4))(this, a4, a5); /*0x415b94*/
  return (*(int (__thiscall **)(int *, _DWORD))*this)(this, (unsigned __int8)~v10); /*0x415ba4*/
}