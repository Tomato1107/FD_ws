// rea decompile_all
// name: sub_4045D0
// address: 0x4045d0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

unsigned __int8 *__thiscall sub_4045D0(int this, __int16 *a2)
{
  int v3; // eax
  unsigned __int8 *v4; // esi
  unsigned __int8 *result; // eax
  int v6; // [esp-4h] [ebp-24h]
  unsigned __int8 *Str1; // [esp+10h] [ebp-10h] BYREF
  int v8; // [esp+1Ch] [ebp-4h]

  v3 = sub_4200D6(); /*0x4045f6*/
  if ( !v3 ) /*0x404604*/
    sub_4010C0(-2147467259); /*0x40460b*/
  Str1 = (unsigned __int8 *)((*(int (__thiscall **)(int))(*(_DWORD *)v3 + 12))(v3) + 16); /*0x40461c*/
  v6 = *a2; /*0x404627*/
  v8 = 0; /*0x404632*/
  sub_403480((int *)&Str1, "%d", v6); /*0x40463a*/
  CWnd::SetWindowTextA((CWnd *)(this + 536), (const char *)Str1); /*0x40464d*/
  sub_413660(*a2); /*0x40465e*/
  sub_403480((int *)&Str1, "%d", a2[1]); /*0x404672*/
  CWnd::SetWindowTextA((CWnd *)(this + 452), (const char *)Str1); /*0x404685*/
  sub_4136A0(a2[1] * *(unsigned __int16 *)(this + 1580) / 10); /*0x4046ac*/
  sub_403480((int *)&Str1, "%d", a2[2]); /*0x4046c0*/
  CWnd::SetWindowTextA((CWnd *)(this + 368), (const char *)Str1); /*0x4046d3*/
  sub_4136D0(a2[2]); /*0x4046df*/
  sub_403480((int *)&Str1, "%d", *(__int16 *)((char *)a2 + 11)); /*0x4046f3*/
  CWnd::SetWindowTextA((CWnd *)(this + 116), (const char *)Str1); /*0x404703*/
  sub_413680(*(__int16 *)((char *)a2 + 11)); /*0x40470f*/
  sub_403480((int *)&Str1, "%d", *(__int16 *)((char *)a2 + 13)); /*0x404723*/
  CWnd::SetWindowTextA((CWnd *)(this + 620), (const char *)Str1); /*0x404736*/
  sub_413730(*(__int16 *)((char *)a2 + 13)); /*0x404742*/
  sub_413700(*(unsigned __int16 *)(this + 1580) * *(__int16 *)((char *)a2 + 15) / 10); /*0x404769*/
  sub_403480((int *)&Str1, "%d.%d V", *((unsigned __int8 *)a2 + 6) / 10, *((unsigned __int8 *)a2 + 6) % 10); /*0x404786*/
  CWnd::SetWindowTextA((CWnd *)(this + 284), (const char *)Str1); /*0x404799*/
  sub_413760(*((unsigned __int8 *)a2 + 6)); /*0x4047a9*/
  sub_403480((int *)&Str1, "%d", *((unsigned __int8 *)a2 + 7)); /*0x4047bd*/
  CWnd::SetWindowTextA((CWnd *)(this + 200), (const char *)Str1); /*0x4047d0*/
  sub_413790(10 * *((unsigned __int8 *)a2 + 7)); /*0x4047e4*/
  sub_403480((int *)&Str1, "%d", *((unsigned __int8 *)a2 + 10)); /*0x4047f8*/
  CWnd::SetWindowTextA((CWnd *)(this + 704), (const char *)Str1); /*0x40480b*/
  sub_402EF0((volatile signed __int32 **)&Str1, (char *)&byte_453BDA, 0); /*0x40481b*/
  if ( (*(_BYTE *)(*(_DWORD *)(this + 1548) + 6) & 1) != 0 ) /*0x40482a*/
    sub_4033C0((volatile signed __int32 **)&Str1, (char **)(this + 880)); /*0x404837*/
  if ( (*(_BYTE *)(*(_DWORD *)(this + 1548) + 6) & 4) != 0 ) /*0x404846*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404852*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x40486e*/
    sub_4032A0((int *)&Str1, *(char **)(this + 888), *(_DWORD *)(*(_DWORD *)(this + 888) - 12)); /*0x404882*/
  }
  if ( (*(_BYTE *)(*(_DWORD *)(this + 1548) + 6) & 8) != 0 ) /*0x404891*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x40489d*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x4048b9*/
    sub_4032A0((int *)&Str1, *(char **)(this + 884), *(_DWORD *)(*(_DWORD *)(this + 884) - 12)); /*0x4048cd*/
  }
  if ( (*(_BYTE *)(*(_DWORD *)(this + 1548) + 6) & 0x20) != 0 ) /*0x4048dc*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x4048e8*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x404904*/
    sub_4032A0((int *)&Str1, *(char **)(this + 892), *(_DWORD *)(*(_DWORD *)(this + 892) - 12)); /*0x404918*/
  }
  if ( (*(_BYTE *)(*(_DWORD *)(this + 1548) + 6) & 2) != 0 ) /*0x404927*/
  {
    if ( _mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404933*/
      sub_4032A0((int *)&Str1, " ", 1); /*0x40494f*/
    sub_4032A0((int *)&Str1, *(char **)(this + 896), *(_DWORD *)(*(_DWORD *)(this + 896) - 12)); /*0x404963*/
  }
  v4 = Str1; /*0x404968*/
  if ( !_mbscmp(Str1, (const unsigned __int8 *)&byte_453BDA) ) /*0x404972*/
  {
    sub_4033C0((volatile signed __int32 **)&Str1, (char **)(this + 876)); /*0x40498e*/
    v4 = Str1; /*0x404993*/
  }
  CWnd::SetWindowTextA((CWnd *)(this + 788), (const char *)v4); /*0x40499e*/
  InvalidateRect(*(HWND *)(this + 956), 0, 0); /*0x4049ae*/
  result = v4 - 16; /*0x4049b4*/
  v8 = -1; /*0x4049b7*/
  if ( _InterlockedDecrement((volatile signed __int32 *)v4 - 1) <= 0 ) /*0x4049cc*/
    return (unsigned __int8 *)(*(int (__thiscall **)(_DWORD, unsigned __int8 *))(**(_DWORD **)result + 4))( /*0x4049d6*/
                                *(_DWORD *)result,
                                v4 - 16);
  return result; /*0x4049d8*/
}