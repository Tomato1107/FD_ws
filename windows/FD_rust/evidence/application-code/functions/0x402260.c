// rea decompile_all
// name: sub_402260
// address: 0x402260
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_402260(_DWORD *this)
{
  volatile signed __int32 *v2; // eax
  volatile signed __int32 *v3; // eax
  volatile signed __int32 *v4; // eax
  volatile signed __int32 *v5; // eax
  volatile signed __int32 *v6; // eax
  volatile signed __int32 *v7; // eax
  volatile signed __int32 *v8; // eax
  volatile signed __int32 *v9; // eax
  volatile signed __int32 *v10; // eax
  volatile signed __int32 *v11; // eax
  volatile signed __int32 *v12; // eax
  volatile signed __int32 *v13; // eax
  volatile signed __int32 *v14; // eax

  *this = &CRobotDlg::`vftable'; /*0x402288*/
  sub_413A20((CWnd *)(this + 231)); /*0x40229c*/
  v2 = (volatile signed __int32 *)(*(this + 230) - 16); /*0x4022a7*/
  if ( _InterlockedDecrement(v2 + 3) <= 0 ) /*0x4022bc*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v2 + 4))(v2); /*0x4022c6*/
  v3 = (volatile signed __int32 *)(*(this + 229) - 16); /*0x4022ce*/
  if ( _InterlockedDecrement(v3 + 3) <= 0 ) /*0x4022e3*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v3 + 4))(v3); /*0x4022ed*/
  v4 = (volatile signed __int32 *)(*(this + 228) - 16); /*0x4022f5*/
  if ( _InterlockedDecrement(v4 + 3) <= 0 ) /*0x40230a*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v4 + 4))(v4); /*0x402314*/
  v5 = (volatile signed __int32 *)(*(this + 227) - 16); /*0x40231c*/
  if ( _InterlockedDecrement(v5 + 3) <= 0 ) /*0x402331*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v5 + 4))(v5); /*0x40233b*/
  v6 = (volatile signed __int32 *)(*(this + 226) - 16); /*0x402343*/
  if ( _InterlockedDecrement(v6 + 3) <= 0 ) /*0x402358*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v6 + 4))(v6); /*0x402362*/
  v7 = (volatile signed __int32 *)(*(this + 225) - 16); /*0x40236a*/
  if ( _InterlockedDecrement(v7 + 3) <= 0 ) /*0x40237f*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v7 + 4))(v7); /*0x402389*/
  v8 = (volatile signed __int32 *)(*(this + 224) - 16); /*0x402391*/
  if ( _InterlockedDecrement(v8 + 3) <= 0 ) /*0x4023a6*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v8 + 4))(v8); /*0x4023b0*/
  v9 = (volatile signed __int32 *)(*(this + 223) - 16); /*0x4023b8*/
  if ( _InterlockedDecrement(v9 + 3) <= 0 ) /*0x4023cd*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v9 + 4))(v9); /*0x4023d7*/
  v10 = (volatile signed __int32 *)(*(this + 222) - 16); /*0x4023df*/
  if ( _InterlockedDecrement(v10 + 3) <= 0 ) /*0x4023f4*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v10 + 4))(v10); /*0x4023fe*/
  v11 = (volatile signed __int32 *)(*(this + 221) - 16); /*0x402406*/
  if ( _InterlockedDecrement(v11 + 3) <= 0 ) /*0x40241b*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v11 + 4))(v11); /*0x402425*/
  v12 = (volatile signed __int32 *)(*(this + 220) - 16); /*0x40242d*/
  if ( _InterlockedDecrement(v12 + 3) <= 0 ) /*0x402442*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v12 + 4))(v12); /*0x40244c*/
  v13 = (volatile signed __int32 *)(*(this + 219) - 16); /*0x402454*/
  if ( _InterlockedDecrement(v13 + 3) <= 0 ) /*0x402469*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x402473*/
  v14 = (volatile signed __int32 *)(*(this + 218) - 16); /*0x40247b*/
  if ( _InterlockedDecrement(v14 + 3) <= 0 ) /*0x402490*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v14 + 4))(v14); /*0x40249a*/
  sub_41F89C(); /*0x4024a7*/
  sub_41F89C(); /*0x4024b7*/
  sub_41F89C(); /*0x4024c7*/
  sub_41F89C(); /*0x4024d7*/
  sub_41F89C(); /*0x4024e7*/
  sub_41F89C(); /*0x4024f7*/
  sub_41F89C(); /*0x402507*/
  sub_41F89C(); /*0x402517*/
  sub_41F89C(); /*0x402524*/
  return sub_42070A(this); /*0x402538*/
}