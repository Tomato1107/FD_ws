// rea decompile_all
// name: sub_40B7C0
// address: 0x40b7c0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

CWnd *__thiscall sub_40B7C0(int this, unsigned __int8 *a2, CWnd *a3)
{
  CWnd *result; // eax
  unsigned __int8 *v5; // edi
  bool v6; // zf
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  char **ItemText; // eax
  int v12; // eax
  char **v13; // eax
  int v14; // eax
  char **v15; // eax
  int v16; // eax
  char **v17; // eax
  int v18; // eax
  unsigned __int8 *v19; // ebx
  const unsigned __int8 *v20; // esi
  const char *v21; // ebp
  char *v22; // ebp
  char *v23; // edi
  WPARAM v24; // [esp-8h] [ebp-40h]
  struct CWnd *DlgItem; // [esp+14h] [ebp-24h]
  unsigned __int8 *Str1; // [esp+18h] [ebp-20h] BYREF
  char *v27; // [esp+1Ch] [ebp-1Ch] BYREF
  char *v28; // [esp+20h] [ebp-18h] BYREF
  int v29; // [esp+24h] [ebp-14h] BYREF
  CWnd *v30; // [esp+28h] [ebp-10h]
  int v31; // [esp+34h] [ebp-4h]

  *(_DWORD *)a3 = 0; /*0x40b7f2*/
  CWnd::GetDlgItem((CWnd *)this, 1276); /*0x40b7f8*/
  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1277); /*0x40b812*/
  v30 = CWnd::GetDlgItem((CWnd *)this, 1280); /*0x40b822*/
  result = CWnd::GetDlgItem((CWnd *)this, 1278); /*0x40b826*/
  v5 = a2; /*0x40b82b*/
  v6 = *((_DWORD *)a2 + 3) == -1; /*0x40b82f*/
  a3 = result; /*0x40b833*/
  if ( !v6 ) /*0x40b837*/
  {
    v7 = sub_4200D6(); /*0x40b83d*/
    if ( !v7 ) /*0x40b84b*/
      sub_4010C0(-2147467259); /*0x40b852*/
    v27 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16); /*0x40b863*/
    v31 = 0; /*0x40b867*/
    v8 = sub_4200D6(); /*0x40b86f*/
    if ( !v8 ) /*0x40b87d*/
      sub_4010C0(-2147467259); /*0x40b884*/
    Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16); /*0x40b895*/
    LOBYTE(v31) = 1; /*0x40b899*/
    v9 = sub_4200D6(); /*0x40b89e*/
    if ( !v9 ) /*0x40b8ac*/
      sub_4010C0(-2147467259); /*0x40b8b3*/
    v28 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16); /*0x40b8c4*/
    LOBYTE(v31) = 2; /*0x40b8c8*/
    v10 = sub_4200D6(); /*0x40b8cd*/
    if ( !v10 ) /*0x40b8db*/
      sub_4010C0(-2147467259); /*0x40b8e2*/
    a2 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v10 + 12))(v10) + 16); /*0x40b8f3*/
    v24 = *((_DWORD *)v5 + 3); /*0x40b8fc*/
    LOBYTE(v31) = 3; /*0x40b909*/
    ItemText = (char **)CListCtrl::GetItemText((int)&v29, v24, 1); /*0x40b90d*/
    LOBYTE(v31) = 4; /*0x40b917*/
    sub_4033C0((volatile signed __int32 **)&v28, ItemText); /*0x40b91c*/
    v12 = v29 - 16; /*0x40b925*/
    LOBYTE(v31) = 3; /*0x40b928*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v29 - 16 + 12)) <= 0 ) /*0x40b939*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v12 + 4))(v12); /*0x40b943*/
    v13 = (char **)CListCtrl::GetItemText((int)&v29, *((_DWORD *)v5 + 3), 2); /*0x40b952*/
    LOBYTE(v31) = 5; /*0x40b95c*/
    sub_4033C0((volatile signed __int32 **)&v27, v13); /*0x40b961*/
    v14 = v29 - 16; /*0x40b96a*/
    LOBYTE(v31) = 3; /*0x40b96d*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v29 - 16 + 12)) <= 0 ) /*0x40b97e*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v14 + 4))(v14); /*0x40b988*/
    v15 = (char **)CListCtrl::GetItemText((int)&v29, *((_DWORD *)v5 + 3), 3); /*0x40b996*/
    LOBYTE(v31) = 6; /*0x40b9a0*/
    sub_4033C0((volatile signed __int32 **)&a2, v15); /*0x40b9a5*/
    v16 = v29 - 16; /*0x40b9ae*/
    LOBYTE(v31) = 3; /*0x40b9b1*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v29 - 16 + 12)) <= 0 ) /*0x40b9c2*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v16 + 4))(v16); /*0x40b9cc*/
    v17 = (char **)CListCtrl::GetItemText((int)&v29, *((_DWORD *)v5 + 3), 4); /*0x40b9db*/
    LOBYTE(v31) = 7; /*0x40b9e5*/
    sub_4033C0((volatile signed __int32 **)&Str1, v17); /*0x40b9ea*/
    v18 = v29 - 16; /*0x40b9f3*/
    LOBYTE(v31) = 3; /*0x40b9f6*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(v29 - 16 + 12)) <= 0 ) /*0x40ba07*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v18 + 4))(v18); /*0x40ba11*/
    if ( !*(_DWORD *)(this + 12088) ) /*0x40ba13*/
      sub_4010C0(-2147467259); /*0x40ba29*/
    v19 = Str1; /*0x40ba2e*/
    if ( _mbscmp(Str1, *(const unsigned __int8 **)(this + 12088)) ) /*0x40ba34*/
    {
      if ( !*(_DWORD *)(this + 12092) ) /*0x40ba54*/
        sub_4010C0(-2147467259); /*0x40ba6a*/
      if ( _mbscmp(v19, *(const unsigned __int8 **)(this + 12092)) && _mbscmp(v19, &byte_4546A8) ) /*0x40ba88*/
      {
        CWnd::EnableWindow(DlgItem, 1); /*0x40ba9f*/
        CWnd::EnableWindow(a3, 1); /*0x40baa6*/
      }
      else
      {
        CWnd::EnableWindow(DlgItem, *(_DWORD *)(this + 11940)); /*0x40bab3*/
        CWnd::EnableWindow(a3, *(_DWORD *)(this + 11940)); /*0x40bac3*/
      }
    }
    else
    {
      CWnd::EnableWindow(DlgItem, 0); /*0x40ba4b*/
      CWnd::EnableWindow(a3, 0); /*0x40ba52*/
    }
    v20 = a2; /*0x40bac8*/
    if ( _mbscmp(a2, "EPROM") /*0x40bb1b*/
      && _mbscmp(v20, "EPROM1")
      && _mbscmp(v20, "DEFAULT")
      && !sub_4021A0((const unsigned __int8 **)&a2, "INFO") )
    {
      v21 = *(const char **)(this + 12056); /*0x40bb27*/
    }
    else
    {
      v21 = *(const char **)(this + 12052); /*0x40bb2f*/
    }
    CWnd::SetWindowTextA(a3, v21); /*0x40bb3a*/
    v22 = v27; /*0x40bb3f*/
    CWnd::SetWindowTextA(DlgItem, v27); /*0x40bb48*/
    v23 = v28; /*0x40bb4d*/
    CWnd::SetWindowTextA(v30, v28); /*0x40bb56*/
    LOBYTE(v31) = 2; /*0x40bb5e*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v20 - 1) <= 0 ) /*0x40bb70*/
      (*(void (__thiscall **)(_DWORD, const unsigned __int8 *))(**((_DWORD **)v20 - 4) + 4))( /*0x40bb7a*/
        *((_DWORD *)v20 - 4),
        v20 - 16);
    LOBYTE(v31) = 1; /*0x40bb7f*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v23 - 1) <= 0 ) /*0x40bb91*/
      (*(void (__thiscall **)(_DWORD, char *))(**((_DWORD **)v23 - 4) + 4))(*((_DWORD *)v23 - 4), v23 - 16); /*0x40bb9b*/
    LOBYTE(v31) = 0; /*0x40bba0*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v19 - 1) <= 0 ) /*0x40bbb2*/
      (*(void (__thiscall **)(_DWORD, unsigned __int8 *))(**((_DWORD **)v19 - 4) + 4))(*((_DWORD *)v19 - 4), v19 - 16); /*0x40bbbc*/
    result = (CWnd *)(v22 - 16); /*0x40bbbe*/
    v31 = -1; /*0x40bbc1*/
    if ( _InterlockedDecrement((volatile signed __int32 *)v22 - 1) <= 0 ) /*0x40bbd6*/
      return (CWnd *)(*(int (__thiscall **)(_DWORD, char *))(**(_DWORD **)result + 4))(*(_DWORD *)result, v22 - 16); /*0x40bbe0*/
  }
  return result; /*0x40bbe2*/
}