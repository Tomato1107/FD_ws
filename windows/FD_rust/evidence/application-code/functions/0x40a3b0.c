// rea decompile_all
// name: sub_40A3B0
// address: 0x40a3b0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_40A3B0(CWnd *this)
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

  if ( *((_DWORD *)this + 2981) != -1 ) /*0x40a3c0*/
  {
    v2 = *((_DWORD *)this + 53); /*0x40a3cd*/
    if ( *((_DWORD *)this + 2986) == 2 ) /*0x40a3d3*/
    {
      sub_401200(v2); /*0x40a3d9*/
      v3 = sub_415480(500); /*0x40a3ff*/
      v4 = sub_413130(*((unsigned __int8 *)this + 11924)); /*0x40a410*/
      sub_415480(v3); /*0x40a412*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 53) + 20))(*((_DWORD *)this + 53)); /*0x40a422*/
      if ( !v4 ) /*0x40a426*/
      {
LABEL_4:
        v5 = *((_DWORD *)this + 55) == 0; /*0x40a428*/
        v15[0] = 16; /*0x40a431*/
        if ( v5 ) /*0x40a433*/
          CWnd::MessageBoxA(this, "Parameter backup failed", "Parameter backup", v15[0]); /*0x40a456*/
        else
          CWnd::MessageBoxA(this, &byte_454608, &byte_454618, v15[0]); /*0x40a43f*/
        return; /*0x40a44b*/
      }
    }
    else
    {
      sub_401200(v2); /*0x40a48b*/
      v16 = sub_415480(500); /*0x40a4a3*/
      v6 = *((_DWORD *)this + 3015); /*0x40a4a7*/
      v15[0] = v7; /*0x40a4ad*/
      v17 = v15; /*0x40a4b1*/
      v8 = sub_4020F0((volatile signed __int32 *)(v6 - 16)); /*0x40a4b8*/
      v9 = sub_409960((const unsigned __int8 **)this + 56, (unsigned __int8 *)v8 + 16); /*0x40a4d3*/
      v10 = *((_DWORD *)this + 3016); /*0x40a4d5*/
      v15[0] = v11; /*0x40a4db*/
      v17 = v15; /*0x40a4df*/
      v12 = sub_4020F0((volatile signed __int32 *)(v10 - 16)); /*0x40a4e6*/
      v13 = sub_409960((const unsigned __int8 **)this + 56, (unsigned __int8 *)v12 + 16); /*0x40a4f6*/
      if ( v13 != -1 ) /*0x40a4fe*/
        sub_416070(*((unsigned __int8 *)this + 11924), v13, 0); /*0x40a511*/
      if ( v9 != -1 ) /*0x40a519*/
        sub_416070(*((unsigned __int8 *)this + 11924), v9, 0); /*0x40a52c*/
      v14 = sub_415FB0(*((unsigned __int8 *)this + 11924)); /*0x40a552*/
      sub_415480(v16); /*0x40a554*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 53) + 20))(*((_DWORD *)this + 53)); /*0x40a564*/
      if ( !v14 && *(_BYTE *)(*((_DWORD *)this + 51) + 4) ) /*0x40a574*/
        goto LABEL_4; /*0x40a578*/
    }
    v5 = *((_DWORD *)this + 55) == 0; /*0x40a463*/
    v15[0] = 48; /*0x40a46a*/
    if ( v5 ) /*0x40a46e*/
      CWnd::MessageBoxA(this, "Parameter backup successful", "Parameter backup", v15[0]); /*0x40a58d*/
    else
      CWnd::MessageBoxA(this, &byte_4545CC, &byte_454618, v15[0]); /*0x40a47e*/
  }
}