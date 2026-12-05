// rea decompile_all
// name: sub_409BB0
// address: 0x409bb0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_409BB0(CWnd *this)
{
  int v2; // ecx
  int v3; // edi
  int v4; // ebx
  bool v5; // zf
  int v6; // eax
  unsigned int v7; // ecx
  volatile signed __int32 *v8; // eax
  int v9; // ebp
  int v10; // eax
  unsigned int v11; // ecx
  volatile signed __int32 *v12; // eax
  int v13; // eax
  int v14; // edi
  unsigned int v15[5]; // [esp-4h] [ebp-1Ch] BYREF
  int v16; // [esp+10h] [ebp-8h]
  unsigned int *v17; // [esp+14h] [ebp-4h]

  if ( *((_DWORD *)this + 2981) != -1 ) /*0x409bc0*/
  {
    v2 = *((_DWORD *)this + 53); /*0x409bcd*/
    if ( *((_DWORD *)this + 2986) == 2 ) /*0x409bd3*/
    {
      sub_401200(v2); /*0x409bd9*/
      v3 = sub_415480(500); /*0x409bff*/
      v4 = sub_4130E0(*((unsigned __int8 *)this + 11924)); /*0x409c10*/
      sub_415480(v3); /*0x409c12*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 53) + 20))(*((_DWORD *)this + 53)); /*0x409c22*/
      if ( !v4 ) /*0x409c26*/
      {
LABEL_4:
        v5 = *((_DWORD *)this + 55) == 0; /*0x409c28*/
        v15[0] = 16; /*0x409c31*/
        if ( v5 ) /*0x409c33*/
          CWnd::MessageBoxA(this, "Parameter recovery failed", "Parameter recovery", v15[0]); /*0x409c56*/
        else
          CWnd::MessageBoxA(this, &byte_454594, &byte_4545A4, v15[0]); /*0x409c3f*/
        return; /*0x409c4b*/
      }
    }
    else
    {
      sub_401200(v2); /*0x409c8b*/
      v16 = sub_415480(500); /*0x409ca3*/
      v6 = *((_DWORD *)this + 3015); /*0x409ca7*/
      v15[0] = v7; /*0x409cad*/
      v17 = v15; /*0x409cb1*/
      v8 = sub_4020F0((volatile signed __int32 *)(v6 - 16)); /*0x409cb8*/
      v9 = sub_409960((const unsigned __int8 **)this + 56, (unsigned __int8 *)v8 + 16); /*0x409cd3*/
      v10 = *((_DWORD *)this + 3016); /*0x409cd5*/
      v15[0] = v11; /*0x409cdb*/
      v17 = v15; /*0x409cdf*/
      v12 = sub_4020F0((volatile signed __int32 *)(v10 - 16)); /*0x409ce6*/
      v13 = sub_409960((const unsigned __int8 **)this + 56, (unsigned __int8 *)v12 + 16); /*0x409cf6*/
      if ( v13 != -1 ) /*0x409cfe*/
        sub_416070(*((unsigned __int8 *)this + 11924), v13, 0); /*0x409d11*/
      if ( v9 != -1 ) /*0x409d19*/
        sub_416070(*((unsigned __int8 *)this + 11924), v9, 0); /*0x409d2c*/
      v14 = sub_415F30(*((unsigned __int8 *)this + 11924)); /*0x409d52*/
      sub_415480(v16); /*0x409d54*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 53) + 20))(*((_DWORD *)this + 53)); /*0x409d64*/
      if ( !v14 && *(_BYTE *)(*((_DWORD *)this + 51) + 4) ) /*0x409d74*/
        goto LABEL_4; /*0x409d78*/
    }
    v5 = *((_DWORD *)this + 55) == 0; /*0x409c63*/
    v15[0] = 48; /*0x409c6a*/
    if ( v5 ) /*0x409c6e*/
      CWnd::MessageBoxA(this, "Parameters recovered successfully", "Parameter recovery", v15[0]); /*0x409d8d*/
    else
      CWnd::MessageBoxA(this, &byte_454554, &byte_4545A4, v15[0]); /*0x409c7e*/
  }
}