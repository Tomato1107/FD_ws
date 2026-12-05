// rea decompile_all
// name: sub_40A5A0
// address: 0x40a5a0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40A5A0(CWnd *this)
{
  int v2; // eax
  int v3; // ecx
  int v4; // edi
  int v5; // ebx
  bool v6; // zf
  int v7; // eax
  unsigned int v8; // ecx
  volatile signed __int32 *v9; // eax
  int v10; // ebp
  int v11; // eax
  unsigned int v12; // ecx
  volatile signed __int32 *v13; // eax
  int v14; // eax
  int v15; // edi
  int v16; // ebx
  int v17; // ebp
  unsigned int v18[5]; // [esp-4h] [ebp-1Ch] BYREF
  int v19; // [esp+10h] [ebp-8h]
  unsigned int *v20; // [esp+14h] [ebp-4h]

  if ( *((_DWORD *)this + 2981) != -1 ) /*0x40a5b0*/
  {
    v2 = *((_DWORD *)this + 2986); /*0x40a5b6*/
    if ( v2 != 1 ) /*0x40a5bf*/
    {
      v3 = *((_DWORD *)this + 53); /*0x40a5c5*/
      if ( v2 == 2 ) /*0x40a5ce*/
      {
        sub_401200(v3); /*0x40a5d4*/
        v4 = sub_415480(500); /*0x40a5fa*/
        v5 = sub_413180(*((unsigned __int8 *)this + 11924)); /*0x40a60b*/
        sub_415480(v4); /*0x40a60d*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 53) + 20))(*((_DWORD *)this + 53)); /*0x40a61d*/
        if ( !v5 ) /*0x40a621*/
        {
LABEL_5:
          v6 = *((_DWORD *)this + 55) == 0; /*0x40a623*/
          v18[0] = 16; /*0x40a62c*/
          if ( v6 ) /*0x40a62e*/
            CWnd::MessageBoxA(this, "Median calibration failed", "Median calibration", v18[0]); /*0x40a651*/
          else
            CWnd::MessageBoxA(this, &byte_454684, &byte_454694, v18[0]); /*0x40a63a*/
          return; /*0x40a646*/
        }
      }
      else
      {
        sub_401200(v3); /*0x40a686*/
        v19 = sub_415480(500); /*0x40a69e*/
        v7 = *((_DWORD *)this + 3015); /*0x40a6a2*/
        v18[0] = v8; /*0x40a6a8*/
        v20 = v18; /*0x40a6ac*/
        v9 = sub_4020F0((volatile signed __int32 *)(v7 - 16)); /*0x40a6b3*/
        v10 = sub_409960((const unsigned __int8 **)this + 56, (unsigned __int8 *)v9 + 16); /*0x40a6ce*/
        v11 = *((_DWORD *)this + 3016); /*0x40a6d0*/
        v18[0] = v12; /*0x40a6d6*/
        v20 = v18; /*0x40a6da*/
        v13 = sub_4020F0((volatile signed __int32 *)(v11 - 16)); /*0x40a6e1*/
        v14 = sub_409960((const unsigned __int8 **)this + 56, (unsigned __int8 *)v13 + 16); /*0x40a6f1*/
        v15 = v14; /*0x40a6f6*/
        if ( v14 != -1 ) /*0x40a6fb*/
          sub_416070(*((unsigned __int8 *)this + 11924), v14, 0); /*0x40a70e*/
        if ( v10 != -1 ) /*0x40a716*/
          sub_416070(*((unsigned __int8 *)this + 11924), v10, 0); /*0x40a729*/
        v16 = sub_415F70(*((unsigned __int8 *)this + 11924)); /*0x40a741*/
        v17 = 1; /*0x40a743*/
        if ( v15 != -1 ) /*0x40a74b*/
          v17 = sub_416070(*((unsigned __int8 *)this + 11924), v15, 128); /*0x40a766*/
        sub_415480(v19); /*0x40a776*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 53) + 20))(*((_DWORD *)this + 53)); /*0x40a786*/
        if ( !v16 && !v17 && *(_BYTE *)(*((_DWORD *)this + 51) + 4) ) /*0x40a79e*/
          goto LABEL_5; /*0x40a7a2*/
      }
      v6 = *((_DWORD *)this + 55) == 0; /*0x40a65e*/
      v18[0] = 48; /*0x40a665*/
      if ( v6 ) /*0x40a669*/
        CWnd::MessageBoxA(this, "Median calibration successfully", "Median calibration", v18[0]); /*0x40a7b7*/
      else
        CWnd::MessageBoxA(this, &byte_454644, &byte_454694, v18[0]); /*0x40a679*/
    }
  }
}