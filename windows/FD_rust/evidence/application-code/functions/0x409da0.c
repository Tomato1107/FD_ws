// rea decompile_all
// name: sub_409DA0
// address: 0x409da0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409DA0(int this, int a2, int a3, unsigned __int8 *Str2)
{
  unsigned __int8 *v5; // ecx
  int v7; // eax
  volatile signed __int32 *v8; // eax
  int v9; // ebp
  int v10; // eax
  int v11; // ecx
  volatile signed __int32 *v12; // eax
  int v13; // edi
  int v14; // ebx
  int v15; // edi
  int v16; // eax
  _DWORD v17[5]; // [esp-4h] [ebp-1Ch] BYREF
  int v18; // [esp+10h] [ebp-8h]
  _DWORD *v19; // [esp+14h] [ebp-4h]

  v5 = *(unsigned __int8 **)(this + 11944); /*0x409da8*/
  if ( v5 == (unsigned __int8 *)2 || a3 < (v5 != (unsigned __int8 *)1 ? 9 : 4) )
    return -2; /*0x409db4*/
  if ( v5 == (unsigned __int8 *)1 ) /*0x409dd9*/
  {
    v5 = Str2; /*0x409de1*/
    Str2[3] = *(_BYTE *)(this + 11924); /*0x409de5*/
  }
  else
  {
    Str2[5] = *(_BYTE *)(this + 11924); /*0x409df4*/
  }
  v7 = *(_DWORD *)(this + 12060); /*0x409df7*/
  v17[0] = v5; /*0x409dfd*/
  v19 = v17; /*0x409e01*/
  v18 = 0; /*0x409e08*/
  v8 = sub_4020F0((volatile signed __int32 *)(v7 - 16)); /*0x409e10*/
  v9 = sub_409960((const unsigned __int8 **)(this + 224), (unsigned __int8 *)v8 + 16); /*0x409e2b*/
  v10 = *(_DWORD *)(this + 12064); /*0x409e2d*/
  v17[0] = v11; /*0x409e33*/
  v19 = v17; /*0x409e37*/
  v12 = sub_4020F0((volatile signed __int32 *)(v10 - 16)); /*0x409e3e*/
  v13 = sub_409960((const unsigned __int8 **)(this + 224), (unsigned __int8 *)v12 + 16); /*0x409e61*/
  v14 = sub_415480(500); /*0x409e68*/
  if ( v9 != -1 ) /*0x409e6d*/
  {
    v15 = sub_416070(*(unsigned __int8 *)(this + 11924), v13, 0); /*0x409e8b*/
    v16 = sub_416070(*(unsigned __int8 *)(this + 11924), v9, 0); /*0x409e98*/
    if ( !v15 || !v16 ) /*0x409ea7*/
      goto LABEL_21; /*0x409ea7*/
  }
  if ( !*(_BYTE *)(*(_DWORD *)(this + 204) + 4) ) /*0x409eb3*/
    Sleep(0x64u); /*0x409ebb*/
  if ( *(_DWORD *)(this + 11944) != 1 ) /*0x409ecc*/
    *(_BYTE *)(*(_DWORD *)(this + 204) + 4) = Str2[8]; /*0x409ed7*/
  if ( !sub_415FF0(*(unsigned __int8 *)(this + 11924), a2, Str2, a3) ) /*0x409ef3*/
    goto LABEL_21; /*0x409ef3*/
  if ( *(_DWORD *)(this + 11944) != 1 ) /*0x409f05*/
    sub_406090(*(CWnd **)(this + 200), (char *)(Str2[6] & 0xF), Str2[6] >> 4, *(_DWORD *)(this + 11944)); /*0x409f1c*/
  if ( v9 != -1 ) /*0x409f24*/
  {
    if ( !*(_BYTE *)(*(_DWORD *)(this + 204) + 4) ) /*0x409f2c*/
      Sleep(0x64u); /*0x409f34*/
    if ( !sub_416070(*(unsigned __int8 *)(this + 11924), v9, 1) ) /*0x409f4b*/
LABEL_21:
      v18 = -2; /*0x409f54*/
  }
  sub_415480(v14); /*0x409f66*/
  return v18; /*0x409db9*/
}