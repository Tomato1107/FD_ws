// rea decompile_all
// name: sub_4049F0
// address: 0x4049f0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned __int8 *__thiscall sub_4049F0(int this, int a2)
{
  int v3; // eax
  unsigned __int8 *v4; // esi
  unsigned __int8 *result; // eax
  int v6; // [esp-4h] [ebp-24h]
  unsigned __int8 *Str1; // [esp+10h] [ebp-10h] BYREF
  int v8; // [esp+1Ch] [ebp-4h]

  v3 = sub_4200D6(); /*0x404a16*/
  if ( !v3 ) /*0x404a24*/
    sub_4010C0(-2147467259); /*0x404a2b*/
  Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x404a3c*/
  v6 = *(__int16 *)(a2 + 2); /*0x404a48*/
  v8 = 0; /*0x404a53*/
  sub_403480((int *)&Str1, "%d", v6); /*0x404a5b*/
  CWnd::SetWindowTextA((CWnd *)(this + 536), (const char *)Str1); /*0x404a6e*/
  sub_413660(*(_WORD *)(a2 + 2)); /*0x404a80*/
  sub_403480((int *)&Str1, "%d", *(__int16 *)(a2 + 4)); /*0x404a94*/
  CWnd::SetWindowTextA((CWnd *)(this + 452), (const char *)Str1); /*0x404aa7*/
  sub_4136A0(*(__int16 *)(a2 + 4) * *(unsigned __int16 *)(this + 1580) / 10); /*0x404ace*/
  sub_403480((int *)&Str1, "%d", *(__int16 *)(a2 + 6)); /*0x404ae2*/
  CWnd::SetWindowTextA((CWnd *)(this + 368), (const char *)Str1); /*0x404af5*/
  sub_4136D0(*(_WORD *)(a2 + 6)); /*0x404b01*/
  sub_403480((int *)&Str1, "%d", *(__int16 *)(a2 + 16)); /*0x404b15*/
  CWnd::SetWindowTextA((CWnd *)(this + 116), (const char *)Str1); /*0x404b25*/
  sub_413680(*(_WORD *)(a2 + 16)); /*0x404b31*/
  sub_403480((int *)&Str1, "%d", *(__int16 *)(a2 + 14)); /*0x404b45*/
  CWnd::SetWindowTextA((CWnd *)(this + 620), (const char *)Str1); /*0x404b58*/
  sub_413730(*(_WORD *)(a2 + 14)); /*0x404b64*/
  sub_413700(*(unsigned __int16 *)(this + 1580) * *(__int16 *)(a2 + 18) / 10); /*0x404b8b*/
  sub_403480((int *)&Str1, "%d.%d V", *(unsigned __int16 *)(a2 + 8) / 10, *(unsigned __int16 *)(a2 + 8) % 10); /*0x404ba8*/
  CWnd::SetWindowTextA((CWnd *)(this + 284), (const char *)Str1); /*0x404bbb*/
  sub_413760(*(_WORD *)(a2 + 8)); /*0x404bc7*/
  sub_403480((int *)&Str1, "%d", *(unsigned __int16 *)(a2 + 10)); /*0x404bdb*/
  CWnd::SetWindowTextA((CWnd *)(this + 200), (const char *)Str1); /*0x404bee*/
  sub_413790(10 * *(_WORD *)(a2 + 10)); /*0x404c01*/
  sub_403480((int *)&Str1, "%d", *(unsigned __int16 *)(a2 + 12)); /*0x404c15*/
  CWnd::SetWindowTextA((CWnd *)(this + 704), (const char *)Str1); /*0x404c28*/
  sub_402EF0((volatile signed __int32 **)&Str1, (char *)&byte_453BDA, 0); /*0x404c38*/
  if ( (*(_BYTE *)a2 & 1) != 0 ) /*0x404c40*/
    sub_4033C0((volatile signed __int32 **)&Str1, (char **)(this + 880)); /*0x404c4d*/
  if ( (*(_BYTE *)a2 & 4) != 0 ) /*0x404c55*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404c61*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x404c7d*/
    sub_4032A0((int *)&Str1, *(char **)(this + 888), *(_DWORD *)(*(_DWORD *)(this + 888) - 12)); /*0x404c91*/
  }
  if ( (*(_BYTE *)a2 & 8) != 0 ) /*0x404c99*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404ca5*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x404cc1*/
    sub_4032A0((int *)&Str1, *(char **)(this + 884), *(_DWORD *)(*(_DWORD *)(this + 884) - 12)); /*0x404cd5*/
  }
  if ( (*(_BYTE *)a2 & 0x20) != 0 ) /*0x404cdd*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404ce9*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x404d05*/
    sub_4032A0((int *)&Str1, *(char **)(this + 892), *(_DWORD *)(*(_DWORD *)(this + 892) - 12)); /*0x404d19*/
  }
  if ( (*(_BYTE *)a2 & 2) != 0 ) /*0x404d21*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404d2d*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x404d49*/
    sub_4032A0((int *)&Str1, *(char **)(this + 896), *(_DWORD *)(*(_DWORD *)(this + 896) - 12)); /*0x404d5d*/
  }
  v4 = Str1; /*0x404d62*/
  if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404d6c*/
  {
    sub_4033C0((volatile signed __int32 **)&Str1, (char **)(this + 876)); /*0x404d88*/
    v4 = Str1; /*0x404d8d*/
  }
  CWnd::SetWindowTextA((CWnd *)(this + 788), (const char *)v4); /*0x404d98*/
  InvalidateRect(*(HWND *)(this + 956), 0, 0); /*0x404da8*/
  result = v4 - 16; /*0x404dae*/
  v8 = -1; /*0x404db1*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v4 - 1) <= 0 ) /*0x404dc6*/
    return (unsigned __int8 *)(*(int (__thiscall **)(_DWORD, unsigned __int8 *))(**(_DWORD **)result + 4))( /*0x404dd0*/
                                *(_DWORD *)result,
                                v4 - 16);
  return result; /*0x404dd2*/
}