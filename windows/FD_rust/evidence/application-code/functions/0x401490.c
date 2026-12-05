// rea decompile_all
// name: sub_401490
// address: 0x401490
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_401490(int this, unsigned __int16 *a2)
{
  unsigned int v3; // edi
  int v5; // eax
  int v6; // ecx
  int v7; // edi
  unsigned __int16 v8; // cx
  unsigned __int16 v9; // ax
  unsigned __int16 v10; // dx
  unsigned __int16 v11; // dx
  unsigned __int16 v12; // cx
  _WORD v13[4]; // [esp+Ch] [ebp-10h] BYREF
  char v14; // [esp+14h] [ebp-8h]
  char v15; // [esp+15h] [ebp-7h]
  unsigned __int16 v16; // [esp+16h] [ebp-6h]
  char v17; // [esp+18h] [ebp-4h]
  char v18; // [esp+19h] [ebp-3h]
  unsigned __int16 v19; // [esp+1Ah] [ebp-2h]

  v3 = *(unsigned __int16 *)(this + 1574) - *(unsigned __int16 *)(this + 1572) + 1; /*0x4014ad*/
  if ( v3 > 0x11 ) /*0x4014b2*/
    LOBYTE(v3) = 17; /*0x4014b4*/
  if ( *(_DWORD *)(this + 1600) == -1 ) /*0x4014be*/
  {
    CWnd::SetWindowTextA((CWnd *)(this + 788), *(const char **)(this + 872)); /*0x4014cd*/
    return 0; /*0x4014d4*/
  }
  else
  {
    sub_401200(*(_DWORD *)(this + 1556)); /*0x4014e4*/
    v5 = *(unsigned __int8 *)(this + 1572); /*0x4014ed*/
    v6 = *(unsigned __int8 *)(this + 1600); /*0x4014f4*/
    if ( *(_DWORD *)(this + 1656) == 1 ) /*0x401502*/
    {
      v7 = sub_415DB0(v6, v5, v13, v3); /*0x401516*/
      if ( v7 ) /*0x40151a*/
      {
        v8 = v13[2]; /*0x401521*/
        v9 = v13[1]; /*0x401526*/
        *a2 = v13[0]; /*0x40152b*/
        v10 = v13[3]; /*0x40152e*/
        a2[1] = v9; /*0x401533*/
        LOBYTE(v9) = v14; /*0x401537*/
        a2[2] = v8; /*0x40153c*/
        LOBYTE(v8) = v15; /*0x401540*/
        *(unsigned __int16 *)((char *)a2 + 11) = v10; /*0x401544*/
        v11 = v16; /*0x401548*/
        *((_BYTE *)a2 + 7) = v9; /*0x40154d*/
        LOBYTE(v9) = v17; /*0x401550*/
        *((_BYTE *)a2 + 6) = v8; /*0x401555*/
        v12 = v19; /*0x401558*/
        *(unsigned __int16 *)((char *)a2 + 13) = v11; /*0x40155d*/
        LOBYTE(v11) = v18; /*0x401561*/
        *((_BYTE *)a2 + 10) = v9; /*0x401565*/
        *(unsigned __int16 *)((char *)a2 + 15) = v12; /*0x401568*/
        *((_BYTE *)a2 + 9) = v11; /*0x40156c*/
      }
    }
    else
    {
      v7 = sub_415DB0(v6, v5, a2, v3); /*0x40157f*/
    }
    (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 1556) + 20))(*(_DWORD *)(this + 1556)); /*0x40158c*/
    if ( v7 ) /*0x401590*/
    {
      if ( *(_BYTE *)(*(_DWORD *)(this + 1548) + 5) ) /*0x4015b6*/
        sub_411DC0(a2); /*0x4015bd*/
      if ( *(_DWORD *)(this + 1656) != 1 ) /*0x4015cb*/
        *a2 = sub_411D70(*a2, 15); /*0x4015db*/
      if ( *(_BYTE *)(*(_DWORD *)(this + 1548) + 5) ) /*0x4015e4*/
        sub_411DC0(a2 + 1); /*0x4015ee*/
      if ( *(_DWORD *)(this + 1656) != 1 ) /*0x4015fc*/
        a2[1] = sub_411D70(a2[1], 15); /*0x40160d*/
      if ( *(_BYTE *)(*(_DWORD *)(this + 1548) + 5) ) /*0x401617*/
        sub_411DC0(a2 + 2); /*0x401621*/
      if ( *(_DWORD *)(this + 1656) != 1 ) /*0x40162f*/
        a2[2] = sub_411D70(a2[2], 10); /*0x401640*/
      if ( *(_BYTE *)(*(_DWORD *)(this + 1548) + 5) ) /*0x40164a*/
        sub_411DC0((char *)a2 + 11); /*0x401654*/
      if ( *(_DWORD *)(this + 1656) != 1 ) /*0x401662*/
        *(unsigned __int16 *)((char *)a2 + 11) = sub_411D70(*(unsigned __int16 *)((char *)a2 + 11), 15); /*0x401673*/
      if ( *(_BYTE *)(*(_DWORD *)(this + 1548) + 5) ) /*0x40167d*/
        sub_411DC0((char *)a2 + 13); /*0x401687*/
      if ( *(_DWORD *)(this + 1656) != 1 ) /*0x401695*/
        *(unsigned __int16 *)((char *)a2 + 13) = sub_411D70(*(unsigned __int16 *)((char *)a2 + 13), 15); /*0x4016a6*/
      if ( *(_BYTE *)(*(_DWORD *)(this + 1548) + 5) ) /*0x4016b0*/
        sub_411DC0((char *)a2 + 15); /*0x4016ba*/
      if ( *(_DWORD *)(this + 1656) != 1 ) /*0x4016c8*/
        *(unsigned __int16 *)((char *)a2 + 15) = sub_411D70(*(unsigned __int16 *)((char *)a2 + 15), 15); /*0x4016d9*/
      return 1; /*0x4016e0*/
    }
    else
    {
      CWnd::SetWindowTextA((CWnd *)(this + 788), *(const char **)(this + 872)); /*0x40159f*/
      return 0; /*0x4015a7*/
    }
  }
}