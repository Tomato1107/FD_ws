// rea decompile_all
// name: sub_407240
// address: 0x407240
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

struct CWnd *__thiscall sub_407240(int this, int a2, char *String)
{
  struct CWnd *result; // eax
  int v5; // edi
  bool v6; // zf
  int v7; // eax
  WPARAM v8; // ecx
  char **ItemText; // eax
  int v10; // eax
  const char *v11; // eax
  HWND v12; // ebp
  volatile signed __int32 *v13; // ebx
  volatile signed __int32 *v14; // eax
  int v15; // eax
  int *v16; // eax
  int v17; // eax
  int v18; // eax
  volatile signed __int32 *v19; // eax
  int v20; // ecx
  WPARAM v21; // ecx
  char *v22; // [esp-Ch] [ebp-34h]
  int v23[7]; // [esp-4h] [ebp-2Ch] BYREF
  int *v24; // [esp+18h] [ebp-10h]
  int v25; // [esp+24h] [ebp-4h]

  v23[0] = 1172; /*0x40726d*/
  *(_DWORD *)String = 0; /*0x407272*/
  result = CWnd::GetDlgItem((CWnd *)this, v23[0]); /*0x407278*/
  v5 = a2; /*0x40727d*/
  v6 = *(_DWORD *)(a2 + 12) == -1; /*0x407281*/
  v23[6] = (int)result; /*0x407287*/
  if ( !v6 ) /*0x40728b*/
  {
    v7 = sub_4200D6(); /*0x407291*/
    if ( !v7 ) /*0x40729f*/
      sub_4010C0(-2147467259); /*0x4072a6*/
    String = (char *)((*(int (__thiscall **)(int))(*(_DWORD *)v7 + 12))(v7) + 16); /*0x4072b7*/
    *(_BYTE *)(*(_DWORD *)(this + 236) + 5) = *(_BYTE *)(*(_DWORD *)(v5 + 12) + this + 8 * *(_DWORD *)(v5 + 12) + 250); /*0x4072cf*/
    *(_BYTE *)(*(_DWORD *)(this + 236) + 4) = *(_BYTE *)(*(_DWORD *)(v5 + 12) + this + 8 * *(_DWORD *)(v5 + 12) + 256); /*0x4072e6*/
    v8 = *(_DWORD *)(v5 + 12); /*0x4072e9*/
    v25 = 0; /*0x4072f6*/
    ItemText = (char **)CListCtrl::GetItemText((int)&a2, v8, 0); /*0x4072fe*/
    sub_4033C0((volatile signed __int32 **)&String, ItemText); /*0x40730d*/
    v10 = a2 - 16; /*0x407316*/
    if ( _InterlockedDecrement((volatile signed __int32 *)(a2 - 16 + 12)) <= 0 ) /*0x40732b*/
      (*(void (__stdcall **)(int))(**(_DWORD **)v10 + 4))(v10); /*0x407335*/
    v11 = String; /*0x407337*/
    if ( *((int *)String - 1) > 1 ) /*0x40733f*/
    {
      sub_401350(&String, *((_DWORD *)String - 3)); /*0x407349*/
      v11 = String; /*0x40734e*/
    }
    v12 = (HWND)atoi(v11); /*0x40735b*/
    v22 = *(char **)(this + 3616); /*0x407364*/
    *(_DWORD *)(this + 3556) = *(_DWORD *)(v5 + 12); /*0x40736a*/
    sub_403480((int *)&String, v22, v12); /*0x407370*/
    v13 = (volatile signed __int32 *)(String - 16); /*0x40737c*/
    v24 = v23; /*0x40737f*/
    v14 = sub_4020F0((volatile signed __int32 *)String - 4); /*0x407386*/
    sub_406200((CWnd *)this, (char *)v14 + 16); /*0x407395*/
    v15 = *(_DWORD *)(this + 4 * *(_DWORD *)(this + 3556) + 2536); /*0x4073a0*/
    if ( v15 == 1 ) /*0x4073aa*/
    {
      v16 = (int *)(*(_DWORD *)(this + 232) + 96); /*0x4073b2*/
    }
    else
    {
      v6 = v15 == 2; /*0x4073b7*/
      v17 = *(_DWORD *)(this + 232); /*0x4073ba*/
      if ( v6 ) /*0x4073c0*/
        v16 = (int *)(v17 + 92); /*0x4073c2*/
      else
        v16 = (int *)(v17 + 88); /*0x4073c7*/
    }
    v18 = *v16; /*0x4073ca*/
    v23[0] = *(_DWORD *)(this + 3556); /*0x4073cc*/
    v24 = v23; /*0x4073d0*/
    v19 = sub_4020F0((volatile signed __int32 *)(v18 - 16)); /*0x4073d7*/
    sub_406BF0(*(volatile signed __int32 ***)(this + 232), (int)(v19 + 4)); /*0x4073ea*/
    sub_403D10( /*0x407413*/
      *(HWND **)(this + 228),
      v12,
      (HWND)(this + 248),
      *(HWND *)(this + 3556),
      *(HWND *)(this + 3552),
      *(HWND *)(this + 4 * *(_DWORD *)(this + 3556) + 2536));
    sub_408F00( /*0x407438*/
      v12,
      *(_DWORD *)(this + 3556) + this + 8 * *(_DWORD *)(this + 3556) + 248,
      *(_DWORD *)(this + 4 * *(_DWORD *)(this + 3556) + 2536));
    v23[0] = v20; /*0x40743d*/
    v21 = *(_DWORD *)(this + 3556); /*0x40743e*/
    v24 = v23; /*0x407446*/
    CListCtrl::GetItemText((int)v23, v21, 1); /*0x407452*/
    sub_40F4D0( /*0x407475*/
      v12,
      this + 248,
      *(_DWORD *)(this + 3556),
      *(_DWORD *)(this + 3552),
      *(_DWORD *)(this + 4 * *(_DWORD *)(this + 3556) + 2536),
      v23[0]);
    if ( *(_DWORD *)(this + 3568) == 1 ) /*0x407481*/
      sub_408F60(0); /*0x40748b*/
    v25 = -1; /*0x407490*/
    result = (struct CWnd *)_InterlockedDecrement(v13 + 3); /*0x4074a2*/
    if ( (int)result <= 0 ) /*0x4074a5*/
      return (struct CWnd *)(*(int (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v13 + 4))(v13); /*0x4074af*/
  }
  return result; /*0x4074b1*/
}