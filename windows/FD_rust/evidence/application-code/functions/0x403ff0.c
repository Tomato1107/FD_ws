// rea decompile_all
// name: sub_403FF0
// address: 0x403ff0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char *__thiscall sub_403FF0(const char **this)
{
  CWnd *DlgItem; // ebp
  CWnd *v3; // ebx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  char *v7; // edi
  char *v8; // eax
  int v9; // ecx
  volatile signed __int32 *v10; // eax
  int v11; // eax
  int v12; // eax
  volatile signed __int32 *v13; // edi
  int v14; // eax
  char *result; // eax
  _DWORD v16[6]; // [esp-4h] [ebp-3Ch] BYREF
  char *String; // [esp+14h] [ebp-24h] BYREF
  char *v18; // [esp+18h] [ebp-20h] BYREF
  int v19; // [esp+1Ch] [ebp-1Ch] BYREF
  CWnd *v20; // [esp+20h] [ebp-18h]
  struct CWnd *v21; // [esp+24h] [ebp-14h]
  struct CWnd *v22; // [esp+28h] [ebp-10h]
  int v23; // [esp+34h] [ebp-4h]

  DlgItem = CWnd::GetDlgItem((CWnd *)this, 1291); /*0x40402a*/
  v3 = CWnd::GetDlgItem((CWnd *)this, 1293); /*0x404038*/
  v21 = CWnd::GetDlgItem((CWnd *)this, 1290); /*0x404046*/
  v22 = CWnd::GetDlgItem((CWnd *)this, 1292); /*0x404056*/
  v20 = CWnd::GetDlgItem((CWnd *)this, 1295); /*0x40405f*/
  v4 = sub_4200D6(); /*0x404063*/
  if ( !v4 ) /*0x404071*/
    sub_4010C0(-2147467259); /*0x404078*/
  String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v4 + 12))(v4) + 16); /*0x404089*/
  v23 = 0; /*0x40408d*/
  v5 = sub_4200D6(); /*0x404095*/
  if ( !v5 ) /*0x4040a3*/
    sub_4010C0(-2147467259); /*0x4040aa*/
  v19 = (*(int (__thiscall **)(int))(*(_DWORD *)v5 + 12))(v5) + 16; /*0x4040bb*/
  LOBYTE(v23) = 1; /*0x4040bf*/
  v6 = sub_4200D6(); /*0x4040c4*/
  if ( !v6 ) /*0x4040d2*/
    sub_4010C0(-2147467259); /*0x4040d9*/
  v7 = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v6 + 12))(v6) + 16); /*0x4040e7*/
  v18 = v7; /*0x4040ea*/
  LOBYTE(v23) = 2; /*0x4040f7*/
  CWnd::GetWindowTextA(&String); /*0x4040fc*/
  CWnd::GetWindowTextA(&v19); /*0x40410a*/
  v8 = String; /*0x40410f*/
  if ( *((int *)String - 1) > 1 ) /*0x404117*/
  {
    sub_401350(&String, *((_DWORD *)String - 3)); /*0x404121*/
    v8 = String; /*0x404126*/
  }
  *(this + 413) = (const char *)(20 * atoi(v8)); /*0x40413c*/
  *(this + 412) = 0; /*0x404142*/
  if ( *(this + 411) ) /*0x40414a*/
  {
    *(this + 411) = 0; /*0x4041bb*/
    CWnd::SetWindowTextA(DlgItem, *(this + 228)); /*0x4041c8*/
    CWnd::EnableWindow(v3, 1); /*0x4041d1*/
    v12 = sub_4146F0(v16[1], v16[2]); /*0x4041dc*/
    if ( v12 != -1 ) /*0x4041e4*/
    {
      sub_403480((int *)&v18, "%d", v12); /*0x4041f1*/
      v7 = v18; /*0x4041f6*/
      CWnd::SetWindowTextA(v20, v18); /*0x404202*/
    }
  }
  else
  {
    CWnd::SetWindowTextA(DlgItem, *(this + 229)); /*0x404159*/
    CWnd::EnableWindow(v3, 0); /*0x404162*/
    v16[0] = v9; /*0x40416b*/
    v22 = (struct CWnd *)v16; /*0x40416f*/
    v10 = sub_4020F0((volatile signed __int32 *)(v19 - 16)); /*0x404176*/
    v11 = sub_414980(v10 + 4); /*0x404189*/
    sub_403480((int *)&v18, "%d", v11); /*0x404199*/
    v7 = v18; /*0x40419e*/
    CWnd::SetWindowTextA(v20, v18); /*0x4041aa*/
    *(this + 411) = (const char *)1; /*0x4041af*/
  }
  v13 = (volatile signed __int32 *)(v7 - 16); /*0x404207*/
  LOBYTE(v23) = 1; /*0x40420a*/
  if ( _InterlockedDecrement(v13 + 3) <= 0 ) /*0x40421c*/
    (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x404226*/
  v14 = v19 - 16; /*0x40422c*/
  LOBYTE(v23) = 0; /*0x40422f*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(v19 - 16 + 12)) <= 0 ) /*0x404241*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v14 + 4))(v14); /*0x40424b*/
  result = String - 16; /*0x404251*/
  v23 = -1; /*0x404254*/
  if ( _InterlockedDecrement((volatile signed __int32 *)String - 1) <= 0 ) /*0x404269*/
    return (char *)(*(int (__stdcall **)(char *))(**(_DWORD **)result + 4))(result); /*0x404273*/
  return result; /*0x404275*/
}