// rea decompile_all
// name: sub_40A0D0
// address: 0x40a0d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40A0D0(unsigned __int8 *Str2, int a2, int a3, int a4, int a5)
{
  int v6; // eax
  volatile signed __int32 *v7; // eax
  int v10; // eax
  int v11; // ecx
  volatile signed __int32 *v12; // eax
  int v13; // eax
  int v14; // ecx
  volatile signed __int32 *v15; // eax
  int v16; // ebp
  int v17; // ecx
  int v18; // eax
  volatile signed __int32 *v19; // eax
  int v21; // ecx
  int v22; // eax
  volatile signed __int32 *v23; // eax
  int v24; // ecx
  int v25; // eax
  volatile signed __int32 *v26; // eax
  int v27; // edi
  _DWORD v28[5]; // [esp-4h] [ebp-20h] BYREF
  int v29; // [esp+10h] [ebp-Ch]
  _DWORD *v30; // [esp+14h] [ebp-8h]
  _DWORD *v31; // [esp+18h] [ebp-4h]
  int v32; // [esp+20h] [ebp+4h]

  v6 = *((_DWORD *)Str2 + 3021); /*0x40a0d9*/
  v28[0] = Str2; /*0x40a0df*/
  v30 = v28; /*0x40a0e3*/
  v7 = sub_4020F0((volatile signed __int32 *)(v6 - 16)); /*0x40a0ea*/
  if ( a2 == sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v7 + 16) /*0x40a119*/
    && sub_4054C0(*((int **)Str2 + 50), (unsigned __int8)a4) )
  {
    return -1; /*0x40a122*/
  }
  v32 = 0; /*0x40a135*/
  sub_401200(*((_DWORD *)Str2 + 53)); /*0x40a13d*/
  v10 = *((_DWORD *)Str2 + 3015); /*0x40a142*/
  v28[0] = v11; /*0x40a148*/
  v30 = v28; /*0x40a14c*/
  v12 = sub_4020F0((volatile signed __int32 *)(v10 - 16)); /*0x40a153*/
  v29 = sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v12 + 16); /*0x40a169*/
  v13 = *((_DWORD *)Str2 + 3016); /*0x40a16d*/
  v28[0] = v14; /*0x40a173*/
  v30 = v28; /*0x40a177*/
  v15 = sub_4020F0((volatile signed __int32 *)(v13 - 16)); /*0x40a17e*/
  v16 = sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v15 + 16); /*0x40a1a2*/
  v30 = (_DWORD *)sub_415480(500); /*0x40a1a9*/
  if ( v16 != -1 && !sub_416070(*(Str2 + 11924), v16, 0) || a5 && v29 != -1 && !sub_416070(*(Str2 + 11924), v29, 0) ) /*0x40a1f1*/
    goto LABEL_26; /*0x40a1f1*/
  v17 = *((_DWORD *)Str2 + 51); /*0x40a1fe*/
  if ( !*(_BYTE *)(v17 + 4) ) /*0x40a204*/
    Sleep(0x64u); /*0x40a20c*/
  v18 = *((_DWORD *)Str2 + 3018); /*0x40a212*/
  v28[0] = v17; /*0x40a218*/
  v31 = v28; /*0x40a21c*/
  v19 = sub_4020F0((volatile signed __int32 *)(v18 - 16)); /*0x40a223*/
  if ( a2 == sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v19 + 16) ) /*0x40a23f*/
    *(_BYTE *)(*((_DWORD *)Str2 + 51) + 4) = a4; /*0x40a247*/
  v28[0] = a4; /*0x40a24f*/
  if ( !(a3 == 1 ? sub_416070(*(Str2 + 11924), a2, v28[0]) : sub_4160B0(*(Str2 + 11924), a2, v28[0])) )
    goto LABEL_26; /*0x40a27d*/
  v22 = *((_DWORD *)Str2 + 3021); /*0x40a283*/
  v28[0] = v21; /*0x40a289*/
  v23 = sub_4020F0((volatile signed __int32 *)(v22 - 16)); /*0x40a294*/
  if ( a2 == sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v23 + 16) ) /*0x40a2ac*/
  {
    sub_406AE0(*((_DWORD **)Str2 + 50), *((_DWORD *)Str2 + 2981), (unsigned __int8)a4); /*0x40a2c1*/
    *((_DWORD *)Str2 + 2981) = (unsigned __int8)a4; /*0x40a2c6*/
  }
  v25 = *((_DWORD *)Str2 + 3017); /*0x40a2cc*/
  v28[0] = v24; /*0x40a2d2*/
  v26 = sub_4020F0((volatile signed __int32 *)(v25 - 16)); /*0x40a2dd*/
  if ( a2 == sub_409960((const unsigned __int8 **)Str2 + 56, (unsigned __int8 *)v26 + 16) ) /*0x40a2f5*/
  {
    sub_406090(*((CWnd **)Str2 + 50), (char *)(a4 & 0xF), (unsigned __int8)a4 >> 4, *((_DWORD *)Str2 + 2986)); /*0x40a313*/
    v30 = *(_DWORD **)(*(_DWORD *)(*((_DWORD *)Str2 + 51) + 8) + 1032); /*0x40a327*/
  }
  if ( a5 ) /*0x40a330*/
  {
    v27 = v29; /*0x40a332*/
    if ( v29 != -1 ) /*0x40a339*/
    {
      if ( !*(_BYTE *)(*((_DWORD *)Str2 + 51) + 4) ) /*0x40a341*/
        Sleep(0x64u); /*0x40a349*/
      if ( !sub_416070(*(Str2 + 11924), v27, 1) ) /*0x40a360*/
LABEL_26:
        v32 = -2; /*0x40a369*/
    }
  }
  sub_415480(v30); /*0x40a37f*/
  (*(void (__thiscall **)(_DWORD))(**((_DWORD **)Str2 + 53) + 20))(*((_DWORD *)Str2 + 53)); /*0x40a391*/
  return v32; /*0x40a125*/
}