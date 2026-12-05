// rea decompile_all
// name: sub_415530
// address: 0x415530
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

DWORD __thiscall sub_415530(int this, DWORD a2, int a3, int a4)
{
  void *v5; // eax
  DWORD BaudRate; // ebx
  void *v8; // [esp-14h] [ebp-34h]
  struct _DCB DCB; // [esp+4h] [ebp-1Ch] BYREF

  v5 = *(void **)(this + 1048); /*0x415536*/
  if ( v5 == (void *)-1 ) /*0x41553f*/
    return a2; /*0x415549*/
  SetupComm(v5, 0x400u, 0x400u); /*0x41555a*/
  sub_415480((_DWORD *)this, a4 + 0x157C00 / a2); /*0x415576*/
  GetCommState(*(HANDLE *)(this + 1048), &DCB); /*0x415587*/
  BaudRate = DCB.BaudRate; /*0x415591*/
  if ( !DCB.BaudRate ) /*0x415595*/
    BaudRate = *(_DWORD *)(this + 1040); /*0x415597*/
  DCB.BaudRate = a2; /*0x4155a9*/
  DCB.ByteSize = 8; /*0x4155ad*/
  *(_DWORD *)(this + 1044) = DCB.Parity; /*0x4155b2*/
  if ( !a3 ) /*0x4155b8*/
    goto LABEL_10; /*0x4155b8*/
  if ( a3 == 1 ) /*0x4155bd*/
  {
    DCB.Parity = 1; /*0x4155cb*/
    goto LABEL_11; /*0x4155d0*/
  }
  if ( a3 != 2 ) /*0x4155c2*/
  {
LABEL_10:
    DCB.Parity = 0; /*0x4155d2*/
    goto LABEL_11; /*0x4155d2*/
  }
  DCB.Parity = 2; /*0x4155c4*/
LABEL_11:
  v8 = *(void **)(this + 1048); /*0x4155d7*/
  DCB.StopBits = 0; /*0x4155f1*/
  *((_DWORD *)&DCB + 2) = *((_DWORD *)&DCB + 2) & 0xFFFFCFCF | 0x1010; /*0x4155f6*/
  SetCommState(v8, &DCB); /*0x4155fa*/
  PurgeComm(*(HANDLE *)(this + 1048), 0xCu); /*0x415609*/
  *(_DWORD *)(this + 1040) = a2; /*0x415613*/
  *(_DWORD *)(this + 1036) = a4; /*0x415619*/
  sub_4154D0((HANDLE *)this, 0); /*0x41561f*/
  sub_415500((HANDLE *)this, 1); /*0x415628*/
  return BaudRate; /*0x415545*/
}