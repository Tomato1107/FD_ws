// rea decompile_all
// name: sub_405DF0
// address: 0x405df0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_405DF0(_DWORD *this)
{
  int v2; // ecx
  int v3; // ecx
  int v4; // ecx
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
  volatile signed __int32 *v15; // eax
  volatile signed __int32 *v16; // eax
  volatile signed __int32 *v17; // eax

  *this = &CServoMain::`vftable'; /*0x405e18*/
  v2 = *(this + 55); /*0x405e1e*/
  if ( v2 ) /*0x405e2e*/
    (*(void (__thiscall **)(int, int))(*(_DWORD *)v2 + 4))(v2, 1); /*0x405e37*/
  v3 = *(this + 56); /*0x405e39*/
  if ( v3 ) /*0x405e41*/
    (*(void (__thiscall **)(int, int))(*(_DWORD *)v3 + 4))(v3, 1); /*0x405e4a*/
  v4 = *(this + 57); /*0x405e4c*/
  if ( v4 ) /*0x405e54*/
    (*(void (__thiscall **)(int, int))(*(_DWORD *)v4 + 4))(v4, 1); /*0x405e5d*/
  v5 = (volatile signed __int32 *)(*(this + 906) - 16); /*0x405e65*/
  if ( _InterlockedDecrement(v5 + 3) <= 0 ) /*0x405e7a*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v5 + 4))(v5); /*0x405e84*/
  v6 = (volatile signed __int32 *)(*(this + 905) - 16); /*0x405e8c*/
  if ( _InterlockedDecrement(v6 + 3) <= 0 ) /*0x405ea1*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v6 + 4))(v6); /*0x405eab*/
  v7 = (volatile signed __int32 *)(*(this + 904) - 16); /*0x405eb3*/
  if ( _InterlockedDecrement(v7 + 3) <= 0 ) /*0x405ec8*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v7 + 4))(v7); /*0x405ed2*/
  v8 = (volatile signed __int32 *)(*(this + 903) - 16); /*0x405eda*/
  if ( _InterlockedDecrement(v8 + 3) <= 0 ) /*0x405eef*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v8 + 4))(v8); /*0x405ef9*/
  v9 = (volatile signed __int32 *)(*(this + 902) - 16); /*0x405f01*/
  if ( _InterlockedDecrement(v9 + 3) <= 0 ) /*0x405f16*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v9 + 4))(v9); /*0x405f20*/
  v10 = (volatile signed __int32 *)(*(this + 901) - 16); /*0x405f28*/
  if ( _InterlockedDecrement(v10 + 3) <= 0 ) /*0x405f3d*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v10 + 4))(v10); /*0x405f47*/
  v11 = (volatile signed __int32 *)(*(this + 900) - 16); /*0x405f4f*/
  if ( _InterlockedDecrement(v11 + 3) <= 0 ) /*0x405f64*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v11 + 4))(v11); /*0x405f6e*/
  v12 = (volatile signed __int32 *)(*(this + 899) - 16); /*0x405f76*/
  if ( _InterlockedDecrement(v12 + 3) <= 0 ) /*0x405f8b*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v12 + 4))(v12); /*0x405f95*/
  v13 = (volatile signed __int32 *)(*(this + 898) - 16); /*0x405f9d*/
  if ( _InterlockedDecrement(v13 + 3) <= 0 ) /*0x405fb2*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x405fbc*/
  v14 = (volatile signed __int32 *)(*(this + 897) - 16); /*0x405fc4*/
  if ( _InterlockedDecrement(v14 + 3) <= 0 ) /*0x405fd9*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v14 + 4))(v14); /*0x405fe3*/
  v15 = (volatile signed __int32 *)(*(this + 896) - 16); /*0x405feb*/
  if ( _InterlockedDecrement(v15 + 3) <= 0 ) /*0x406000*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v15 + 4))(v15); /*0x40600a*/
  v16 = (volatile signed __int32 *)(*(this + 895) - 16); /*0x406012*/
  if ( _InterlockedDecrement(v16 + 3) <= 0 ) /*0x406027*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v16 + 4))(v16); /*0x406031*/
  v17 = (volatile signed __int32 *)(*(this + 894) - 16); /*0x406039*/
  if ( _InterlockedDecrement(v17 + 3) <= 0 ) /*0x40604e*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v17 + 4))(v17); /*0x406058*/
  sub_4211F0(this + 34); /*0x406065*/
  return sub_42070A(this); /*0x406079*/
}