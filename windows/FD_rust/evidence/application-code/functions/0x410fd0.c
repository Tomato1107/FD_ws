// rea decompile_all
// name: sub_410FD0
// address: 0x410fd0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_410FD0(const char **this)
{
  int v2; // eax
  CWnd *v3; // ecx
  int result; // eax
  int v5; // [esp+Ch] [ebp-10h] BYREF
  int v6; // [esp+18h] [ebp-4h]

  v2 = sub_4200D6(); /*0x410ff5*/
  if ( !v2 ) /*0x411003*/
    sub_4010C0(-2147467259); /*0x41100a*/
  v5 = (*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16; /*0x41101b*/
  v6 = 0; /*0x41102c*/
  CWnd::GetWindowTextA(&v5); /*0x411034*/
  v3 = (CWnd *)(this + 151); /*0x411040*/
  if ( *(this + 143) ) /*0x411039*/
  {
    CWnd::SetWindowTextA(v3, *(this + 125)); /*0x411076*/
    *(this + 143) = 0; /*0x41107b*/
  }
  else
  {
    CWnd::SetWindowTextA(v3, *(this + 124)); /*0x41104b*/
    *(this + 143) = (const char *)1; /*0x41105e*/
    AfxBeginThread((unsigned int (__cdecl *)(void *))sub_410D60, this, 0, 0, 0, 0); /*0x411068*/
  }
  result = v5 - 16; /*0x411089*/
  v6 = -1; /*0x41108c*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v5 - 16 + 12)) <= 0 ) /*0x4110a1*/
    return (*(int (__stdcall **)(int))(**(_DWORD **)result + 4))(result); /*0x4110ab*/
  return result; /*0x4110ad*/
}