// rea decompile_all
// name: sub_409560
// address: 0x409560
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_409560(_DWORD *this)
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
  volatile signed __int32 *v15; // eax
  volatile signed __int32 *v16; // eax
  volatile signed __int32 *v17; // eax
  volatile signed __int32 *v18; // eax
  volatile signed __int32 *v19; // eax
  volatile signed __int32 *v20; // eax
  volatile signed __int32 *v21; // eax
  volatile signed __int32 *v22; // eax
  volatile signed __int32 *v23; // eax
  volatile signed __int32 *v24; // eax

  *this = &CServoPG::`vftable'; /*0x409588*/
  v2 = (volatile signed __int32 *)(*(this + 3023) - 16); /*0x409594*/
  if ( _InterlockedDecrement(v2 + 3) <= 0 ) /*0x4095ac*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v2 + 4))(v2); /*0x4095b6*/
  v3 = (volatile signed __int32 *)(*(this + 3022) - 16); /*0x4095be*/
  if ( _InterlockedDecrement(v3 + 3) <= 0 ) /*0x4095ce*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v3 + 4))(v3); /*0x4095d8*/
  v4 = (volatile signed __int32 *)(*(this + 3021) - 16); /*0x4095e0*/
  if ( _InterlockedDecrement(v4 + 3) <= 0 ) /*0x4095f0*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v4 + 4))(v4); /*0x4095fa*/
  v5 = (volatile signed __int32 *)(*(this + 3020) - 16); /*0x409602*/
  if ( _InterlockedDecrement(v5 + 3) <= 0 ) /*0x409612*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v5 + 4))(v5); /*0x40961c*/
  v6 = (volatile signed __int32 *)(*(this + 3019) - 16); /*0x409624*/
  if ( _InterlockedDecrement(v6 + 3) <= 0 ) /*0x409634*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v6 + 4))(v6); /*0x40963e*/
  v7 = (volatile signed __int32 *)(*(this + 3018) - 16); /*0x409646*/
  if ( _InterlockedDecrement(v7 + 3) <= 0 ) /*0x409656*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v7 + 4))(v7); /*0x409660*/
  v8 = (volatile signed __int32 *)(*(this + 3017) - 16); /*0x409668*/
  if ( _InterlockedDecrement(v8 + 3) <= 0 ) /*0x409678*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v8 + 4))(v8); /*0x409682*/
  v9 = (volatile signed __int32 *)(*(this + 3016) - 16); /*0x40968a*/
  if ( _InterlockedDecrement(v9 + 3) <= 0 ) /*0x40969a*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v9 + 4))(v9); /*0x4096a4*/
  v10 = (volatile signed __int32 *)(*(this + 3015) - 16); /*0x4096ac*/
  if ( _InterlockedDecrement(v10 + 3) <= 0 ) /*0x4096bc*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v10 + 4))(v10); /*0x4096c6*/
  v11 = (volatile signed __int32 *)(*(this + 3014) - 16); /*0x4096ce*/
  if ( _InterlockedDecrement(v11 + 3) <= 0 ) /*0x4096de*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v11 + 4))(v11); /*0x4096e8*/
  v12 = (volatile signed __int32 *)(*(this + 3013) - 16); /*0x4096f0*/
  if ( _InterlockedDecrement(v12 + 3) <= 0 ) /*0x409700*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v12 + 4))(v12); /*0x40970a*/
  v13 = (volatile signed __int32 *)(*(this + 3012) - 16); /*0x409712*/
  if ( _InterlockedDecrement(v13 + 3) <= 0 ) /*0x409722*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x40972c*/
  v14 = (volatile signed __int32 *)(*(this + 3011) - 16); /*0x409734*/
  if ( _InterlockedDecrement(v14 + 3) <= 0 ) /*0x409744*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v14 + 4))(v14); /*0x40974e*/
  v15 = (volatile signed __int32 *)(*(this + 3010) - 16); /*0x409756*/
  if ( _InterlockedDecrement(v15 + 3) <= 0 ) /*0x409766*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v15 + 4))(v15); /*0x409770*/
  v16 = (volatile signed __int32 *)(*(this + 3009) - 16); /*0x409778*/
  if ( _InterlockedDecrement(v16 + 3) <= 0 ) /*0x409788*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v16 + 4))(v16); /*0x409792*/
  v17 = (volatile signed __int32 *)(*(this + 3008) - 16); /*0x40979a*/
  if ( _InterlockedDecrement(v17 + 3) <= 0 ) /*0x4097aa*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v17 + 4))(v17); /*0x4097b4*/
  v18 = (volatile signed __int32 *)(*(this + 3007) - 16); /*0x4097bc*/
  if ( _InterlockedDecrement(v18 + 3) <= 0 ) /*0x4097cc*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v18 + 4))(v18); /*0x4097d6*/
  v19 = (volatile signed __int32 *)(*(this + 3006) - 16); /*0x4097de*/
  if ( _InterlockedDecrement(v19 + 3) <= 0 ) /*0x4097ee*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v19 + 4))(v19); /*0x4097f8*/
  v20 = (volatile signed __int32 *)(*(this + 3005) - 16); /*0x409800*/
  if ( _InterlockedDecrement(v20 + 3) <= 0 ) /*0x409810*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v20 + 4))(v20); /*0x40981a*/
  v21 = (volatile signed __int32 *)(*(this + 3004) - 16); /*0x409822*/
  if ( _InterlockedDecrement(v21 + 3) <= 0 ) /*0x409832*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v21 + 4))(v21); /*0x40983c*/
  v22 = (volatile signed __int32 *)(*(this + 3003) - 16); /*0x409844*/
  if ( _InterlockedDecrement(v22 + 3) <= 0 ) /*0x409854*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v22 + 4))(v22); /*0x40985e*/
  v23 = (volatile signed __int32 *)(*(this + 3002) - 16); /*0x409866*/
  if ( _InterlockedDecrement(v23 + 3) <= 0 ) /*0x409876*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v23 + 4))(v23); /*0x409880*/
  v24 = (volatile signed __int32 *)(*(this + 3001) - 16); /*0x409888*/
  if ( _InterlockedDecrement(v24 + 3) <= 0 ) /*0x409898*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v24 + 4))(v24); /*0x4098a2*/
  `eh vector destructor iterator'(this + 56, 4u, 2286, (void (__thiscall *)(void *))sub_402020); /*0x4098b7*/
  sub_41F945(this + 29); /*0x4098c4*/
  return sub_42070A(this); /*0x4098d8*/
}