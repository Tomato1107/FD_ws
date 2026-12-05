// rea decompile_all
// name: sub_403D10
// address: 0x403d10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_403D10(HWND *this, HWND a2, HWND a3, HWND a4, HWND a5, HWND a6)
{
  CWnd *DlgItem; // ebx
  HWND *v8; // edi
  int v9; // eax
  char *v10; // ebp
  int v11; // eax
  CWnd *v12; // ebx
  char *v13; // eax
  int v14; // eax
  int v15; // edi
  char *v16; // eax
  volatile signed __int32 *v17; // eax
  char *result; // eax
  HWND v19; // [esp-Ch] [ebp-38h]
  char *v20; // [esp+14h] [ebp-18h] BYREF
  char *String; // [esp+18h] [ebp-14h] BYREF
  CWnd *v22; // [esp+1Ch] [ebp-10h]
  int v23; // [esp+28h] [ebp-4h]

  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1259); /*0x403d4a*/
  v8 = (HWND *)CWnd::GetDlgItem((CWnd *)this, 1105); /*0x403d58*/
  v22 = CWnd::GetDlgItem((CWnd *)this, 1283); /*0x403d5f*/
  v9 = sub_4200D6(); /*0x403d63*/
  if ( !v9 ) /*0x403d71*/
    sub_4010C0(-2147467259); /*0x403d78*/
  v10 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v9 + 12))(v9) + 16); /*0x403d86*/
  v20 = v10; /*0x403d89*/
  v23 = 0; /*0x403da8*/
  if ( !sub_4189A0((int)a3 + 8 * (_DWORD)a4 + (_DWORD)a4, this + 391) ) /*0x403db7*/
  {
    *(this + 402) = 0; /*0x403f96*/
    *(this + 400) = HWND_MESSAGE|0x2; /*0x403fa0*/
    goto LABEL_21; /*0x403fa0*/
  }
  if ( a6 != (HWND)2 && a6 != (HWND)1 ) /*0x403dc9*/
    *((_BYTE *)*(this + 387) + 12) = *((_BYTE *)this + 1576); /*0x403dd7*/
  *((_BYTE *)*(this + 387) + 13) = *((_BYTE *)this + 1584); /*0x403de6*/
  CSliderCtrl::SetRange((CSliderCtrl *)v8, 0, 4095 / *((unsigned __int16 *)this + 789), 0); /*0x403dff*/
  SendMessageA(v8[8], 0x405u, 1u, (4095 / *((unsigned __int16 *)this + 789)) >> 1); /*0x403e21*/
  sub_403480((int *)&v20, "%d", (4095 / *((unsigned __int16 *)this + 789)) >> 1); /*0x403e43*/
  CWnd::SetWindowTextA(DlgItem, v20); /*0x403e52*/
  sub_403480((int *)&v20, "%d", 4095 / *((unsigned __int16 *)this + 789)); /*0x403e71*/
  v11 = sub_4200D6(); /*0x403e79*/
  if ( !v11 ) /*0x403e87*/
    sub_4010C0(-2147467259); /*0x403e8e*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v11 + 12))(v11) + 16); /*0x403e9f*/
  v12 = v22; /*0x403ea3*/
  LOBYTE(v23) = 1; /*0x403eae*/
  CWnd::GetWindowTextA(&String); /*0x403eb3*/
  v13 = String; /*0x403eb8*/
  if ( *((int *)String - 1) > 1 ) /*0x403ec0*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x403eca*/
    v13 = String; /*0x403ecf*/
  }
  v14 = atoi(v13); /*0x403ed4*/
  v10 = v20; /*0x403ed9*/
  v15 = v14; /*0x403ee4*/
  if ( *((int *)v20 - 1) > 1 ) /*0x403ee6*/
  {
    sub_401350(&v20, *((_DWORD *)v20 - 3)); /*0x403ef0*/
    v10 = v20; /*0x403ef5*/
  }
  if ( atoi(v10) == 1023 ) /*0x403f07*/
  {
    if ( v15 <= 1023 ) /*0x403f0b*/
      goto LABEL_18; /*0x403f0b*/
  }
  else if ( v15 >= 1024 ) /*0x403f15*/
  {
    goto LABEL_18; /*0x403f15*/
  }
  CWnd::SetWindowTextA(v12, v10); /*0x403f1a*/
LABEL_18:
  v19 = *(this + 239); /*0x403f1f*/
  *(this + 253) = (HWND)*((unsigned __int16 *)this + 789); /*0x403f31*/
  InvalidateRect(v19, 0, 0); /*0x403f37*/
  *(this + 398) = a3; /*0x403f49*/
  *(this + 402) = a5; /*0x403f53*/
  v16 = String; /*0x403f59*/
  *(this + 400) = a2; /*0x403f5d*/
  v17 = (volatile signed __int32 *)(v16 - 16); /*0x403f67*/
  *(this + 403) = a4; /*0x403f6a*/
  *(this + 414) = a6; /*0x403f70*/
  LOBYTE(v23) = 0; /*0x403f76*/
  if ( _InterlockedDecrement(v17 + 3) <= 0 ) /*0x403f88*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v17 + 4))(v17); /*0x403f92*/
LABEL_21:
  result = v10 - 16; /*0x403faa*/
  v23 = -1; /*0x403fad*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v10 - 1) <= 0 ) /*0x403fc2*/
    return (char *)(*(int (__thiscall **)(_DWORD, char *))(**(_DWORD **)result + 4))(*(_DWORD *)result, v10 - 16); /*0x403fcc*/
  return result; /*0x403fce*/
}