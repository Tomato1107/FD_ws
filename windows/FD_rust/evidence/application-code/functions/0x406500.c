// rea decompile_all
// name: sub_406500
// address: 0x406500
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_406500(const char **this)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax
  CWnd *v5; // ebp
  struct CWnd *v6; // edi
  CWnd *v7; // ebx
  char *v8; // eax
  int v9; // eax
  HWND v10; // ecx
  char *v11; // eax
  const CHAR *v12; // ecx
  volatile signed __int32 *v13; // eax
  int v14; // eax
  int v15; // ecx
  char *v16; // eax
  int v17; // eax
  char *result; // eax
  int v19; // [esp-4h] [ebp-48h] BYREF
  char *v20; // [esp+14h] [ebp-30h] BYREF
  char *String; // [esp+18h] [ebp-2Ch] BYREF
  CWnd *v22; // [esp+1Ch] [ebp-28h]
  int v23; // [esp+20h] [ebp-24h] BYREF
  CWnd *DlgItem; // [esp+24h] [ebp-20h]
  int *v25; // [esp+28h] [ebp-1Ch]
  int v26; // [esp+2Ch] [ebp-18h]
  LRESULT v27; // [esp+30h] [ebp-14h]
  int v28; // [esp+34h] [ebp-10h]
  int v29; // [esp+40h] [ebp-4h]

  v2 = sub_4200D6(); /*0x406529*/
  if ( !v2 ) /*0x406537*/
    sub_4010C0(-2147467259); /*0x40653e*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v2 + 12))(v2) + 16); /*0x40654f*/
  v29 = 0; /*0x406553*/
  v3 = sub_4200D6(); /*0x40655b*/
  if ( !v3 ) /*0x406569*/
    sub_4010C0(-2147467259); /*0x406570*/
  v23 = (*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16; /*0x406581*/
  LOBYTE(v29) = 1; /*0x406585*/
  v4 = sub_4200D6(); /*0x40658a*/
  if ( !v4 ) /*0x406598*/
    sub_4010C0(-2147467259); /*0x40659f*/
  v20 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x4065b0*/
  LOBYTE(v29) = 2; /*0x4065bb*/
  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1175); /*0x4065cc*/
  v5 = CWnd::GetDlgItem((CWnd *)this, 1173); /*0x4065dc*/
  v6 = CWnd::GetDlgItem((CWnd *)this, 1177); /*0x4065ea*/
  v22 = CWnd::GetDlgItem((CWnd *)this, 1174); /*0x4065f8*/
  v7 = CWnd::GetDlgItem((CWnd *)this, 1298); /*0x406608*/
  CWnd::GetWindowTextA(&String); /*0x40660a*/
  CWnd::GetWindowTextA(&v20); /*0x406616*/
  v8 = String; /*0x40661b*/
  if ( *((int *)String - 1) > 1 ) /*0x406623*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x40662d*/
    v8 = String; /*0x406632*/
  }
  v9 = atoi(v8); /*0x406637*/
  v10 = (HWND)*((_DWORD *)v6 + 8); /*0x40663c*/
  v28 = v9; /*0x40664c*/
  v27 = SendMessageA(v10, 0x147u, 0, 0); /*0x406656*/
  v11 = v20; /*0x40665a*/
  if ( *((int *)v20 - 1) > 1 ) /*0x406662*/
  {
    sub_401350(&v20, *((_DWORD *)v20 - 3)); /*0x40666c*/
    v11 = v20; /*0x406671*/
  }
  v26 = atoi(v11); /*0x40667f*/
  CWnd::GetWindowTextA(&v23); /*0x40668b*/
  if ( *(this + 890) ) /*0x406690*/
  {
    v15 = (int)*(this + 59); /*0x406729*/
    *(this + 890) = 0; /*0x40672f*/
    sub_415460(*(_DWORD *)(v15 + 8)); /*0x40673c*/
    CWnd::SetWindowTextA(DlgItem, *(this + 896)); /*0x40674c*/
    CWnd::EnableWindow(v5, 1); /*0x406755*/
    CWnd::EnableWindow(v22, 1); /*0x406760*/
    CWnd::EnableWindow(v6, 1); /*0x406769*/
    v19 = 1; /*0x40676e*/
  }
  else
  {
    v19 = (int)v12; /*0x4066a1*/
    v25 = &v19; /*0x4066a9*/
    v13 = sub_4020F0((volatile signed __int32 *)(v23 - 16)); /*0x4066ae*/
    *v25 = (int)(v13 + 4); /*0x4066ba*/
    v14 = sub_415790((LPCSTR)v19); /*0x4066c8*/
    *(this + 890) = (const char *)v14; /*0x4066cd*/
    if ( !v14 ) /*0x4066d5*/
      goto LABEL_16; /*0x4066d5*/
    sub_415530(v28, v27, v26); /*0x4066f3*/
    CWnd::SetWindowTextA(DlgItem, *(this + 897)); /*0x406703*/
    CWnd::EnableWindow(v5, 0); /*0x40670c*/
    CWnd::EnableWindow(v22, 0); /*0x406717*/
    CWnd::EnableWindow(v6, 0); /*0x406720*/
    v19 = 0; /*0x406725*/
  }
  CWnd::EnableWindow(v7, v19); /*0x406772*/
LABEL_16:
  v16 = v20 - 16; /*0x406777*/
  LOBYTE(v29) = 1; /*0x40677e*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v20 - 1) <= 0 ) /*0x406790*/
    (*(void (__stdcall **)(char *))(**(_DWORD **)v16 + 4))(v16); /*0x40679a*/
  v17 = v23 - 16; /*0x4067a0*/
  LOBYTE(v29) = 0; /*0x4067a3*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v23 - 16 + 12)) <= 0 ) /*0x4067b5*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v17 + 4))(v17); /*0x4067bf*/
  result = String - 16; /*0x4067c5*/
  v29 = -1; /*0x4067c8*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x4067dd*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x4067e7*/
  return result; /*0x4067e9*/
}