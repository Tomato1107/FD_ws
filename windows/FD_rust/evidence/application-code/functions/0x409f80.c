// rea decompile_all
// name: sub_409F80
// address: 0x409f80
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409F80(unsigned __int8 *Str2, int a2, int a3, int a4)
{
  int v5; // eax
  volatile signed __int32 *v6; // eax
  int v7; // ebx
  int v8; // eax
  int v9; // ecx
  volatile signed __int32 *v10; // eax
  int v11; // edi
  int v12; // edi
  int v13; // eax
  int v14; // edi
  _DWORD v16[5]; // [esp-4h] [ebp-18h] BYREF
  _DWORD *v17; // [esp+10h] [ebp-4h]

  v5 = *((_DWORD *)Str2 + 3015); /*0x409f87*/
  v16[0] = Str2; /*0x409f8d*/
  v17 = v16; /*0x409f91*/
  v6 = sub_4020F0((volatile signed __int32 *)(v5 - 16)); /*0x409f98*/
  v7 = sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v6 + 16); /*0x409fb3*/
  v8 = *((_DWORD *)Str2 + 3016); /*0x409fb5*/
  v16[0] = v9; /*0x409fbb*/
  v17 = v16; /*0x409fbf*/
  v10 = sub_4020F0((volatile signed __int32 *)(v8 - 16)); /*0x409fc6*/
  v11 = sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v10 + 16); /*0x409fdc*/
  v17 = (_DWORD *)sub_415480(500); /*0x409ff1*/
  if ( v7 == -1 /*0x40a033*/
    || v11 == -1
    || (v12 = sub_416070(*(Str2 + 11924), v11, 0), v13 = sub_416070(*(Str2 + 11924), v7, 0), v12) && v13 )
  {
    if ( !*(_BYTE *)(*((_DWORD *)Str2 + 51) + 4) ) /*0x40a03b*/
      Sleep(0x64u); /*0x40a049*/
    v14 = sub_415FF0(*(Str2 + 11924), a2, a4, a3); /*0x40a06d*/
    if ( v14 && v7 != -1 ) /*0x40a076*/
    {
      if ( !*(_BYTE *)(*((_DWORD *)Str2 + 51) + 4) ) /*0x40a07e*/
        Sleep(0x64u); /*0x40a086*/
      v14 = sub_416070(*(Str2 + 11924), v7, 1); /*0x40a09e*/
    }
  }
  else
  {
    v14 = a3; /*0x40a0a2*/
  }
  sub_415480(v17); /*0x40a0b4*/
  return v14; /*0x40a0bb*/
}