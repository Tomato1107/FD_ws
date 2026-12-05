// rea decompile_all
// name: sub_404290
// address: 0x404290
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_404290(CWnd *this)
{
  CWnd *DlgItem; // ebx
  int v3; // eax
  int v4; // eax
  char *v5; // ebp
  int v6; // ecx
  volatile signed __int32 *v7; // eax
  int v8; // eax
  volatile signed __int32 *v9; // eax
  char *v10; // esi
  int result; // eax
  int v12; // [esp-4h] [ebp-30h] BYREF
  int v13; // [esp+14h] [ebp-18h] BYREF
  char *v14[2]; // [esp+18h] [ebp-14h] BYREF
  int v15; // [esp+28h] [ebp-4h]

  CWnd::GetDlgItem(this, 1292); /*0x4042be*/
  DlgItem = CWnd::GetDlgItem(this, 1295); /*0x4042d1*/
  v3 = sub_4200D6(); /*0x4042d3*/
  if ( !v3 ) /*0x4042e1*/
    sub_4010C0(-2147467259); /*0x4042e8*/
  v13 = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x4042f9*/
  v15 = 0; /*0x4042fd*/
  v4 = sub_4200D6(); /*0x404305*/
  if ( !v4 ) /*0x404313*/
    sub_4010C0(-2147467259); /*0x40431a*/
  v5 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x404328*/
  v14[0] = v5; /*0x40432b*/
  LOBYTE(v15) = 1; /*0x404336*/
  CWnd::GetWindowTextA(&v13); /*0x40433b*/
  v12 = v6; /*0x404344*/
  v14[1] = (char *)&v12; /*0x404348*/
  v7 = sub_4020F0((volatile signed __int32 *)(v13 - 16)); /*0x40434f*/
  v8 = sub_414A10((unsigned __int8 *)v7 + 16); /*0x404362*/
  if ( v8 == -1 ) /*0x40436c*/
  {
    v9 = (volatile signed __int32 *)(v5 - 16); /*0x40436e*/
  }
  else
  {
    if ( v8 > 0 ) /*0x404375*/
      --v8; /*0x404377*/
    sub_403480((int *)v14, "%d", v8); /*0x404383*/
    v10 = v14[0]; /*0x404388*/
    CWnd::SetWindowTextA(DlgItem, v14[0]); /*0x404392*/
    v9 = (volatile signed __int32 *)(v10 - 16); /*0x404397*/
  }
  LOBYTE(v15) = 0; /*0x40439f*/
  if ( _InterlockedDecrement(v9 + 3) <= 0 ) /*0x4043ab*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v9 + 4))(v9); /*0x4043b5*/
  result = v13 - 16; /*0x4043bb*/
  v15 = -1; /*0x4043c1*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v13 - 16 + 12)) <= 0 ) /*0x4043cc*/
    return (*(int (__stdcall **)(int))(**(_DWORD **)result + 4))(result); /*0x4043d6*/
  return result; /*0x4043d8*/
}