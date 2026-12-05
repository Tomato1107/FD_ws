// rea decompile_all
// name: sub_40EA10
// address: 0x40ea10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40EA10(_DWORD *this, unsigned __int8 a2, int a3)
{
  _DWORD *v4; // eax
  int v5; // edi
  int result; // eax
  char v7; // [esp+11h] [ebp-Dh] BYREF
  _BYTE v8[8]; // [esp+12h] [ebp-Ch] BYREF

  v4 = (_DWORD *)*(this + 129); /*0x40ea2d*/
  v5 = v4[2]; /*0x40ea34*/
  if ( *(this + 147) != 1 || *(this + 145) == 1 ) /*0x40ea40*/
  {
    sub_415450(v4[2]); /*0x40eaa3*/
    (**(void (__thiscall ***)(int, int, _DWORD))v5)(v5, a3, a2); /*0x40eab5*/
    if ( (*(int (__thiscall **)(int, char *, int))(*(_DWORD *)v5 + 4))(v5, &v7, 1) <= 0 ) /*0x40eac9*/
      return -1; /*0x40eac9*/
    LOBYTE(result) = v7; /*0x40eacb*/
  }
  else
  {
    (*(void (**)(void))(*v4 + 12))(); /*0x40ea49*/
    (*(void (__thiscall **)(_DWORD, int, _DWORD))(*(_DWORD *)*(this + 129) + 4))(*(this + 129), a3, a2); /*0x40ea5d*/
    (*(void (__thiscall **)(_DWORD))(*(_DWORD *)*(this + 129) + 16))(*(this + 129)); /*0x40ea6a*/
    if ( (*(unsigned __int8 (__thiscall **)(_DWORD, _BYTE *, int))(*(_DWORD *)*(this + 129) + 8))(*(this + 129), v8, 7) != 7 ) /*0x40ea82*/
      return -1; /*0x40ea98*/
    LOBYTE(result) = v8[5]; /*0x40ea9b*/
  }
  return (unsigned __int8)result; /*0x40ea84*/
}