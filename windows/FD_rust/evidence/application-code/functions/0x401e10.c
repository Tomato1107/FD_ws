// rea decompile_all
// name: sub_401E10
// address: 0x401e10
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_401E10(int this, char a2, int a3)
{
  int v4; // edx
  int v5; // eax
  int v6; // edi
  unsigned __int8 v7; // cl
  char *v8; // eax
  char v9; // bl
  int v10; // edx
  int v11; // eax
  char v12; // [esp+4h] [ebp-108h]
  _BYTE v13[256]; // [esp+8h] [ebp-104h] BYREF

  if ( *(_DWORD *)(this + 1600) != -1 ) /*0x401e2e*/
  {
    if ( a3 ) /*0x401e3d*/
    {
      if ( a3 == 1 ) /*0x401ee5*/
      {
        v5 = *(_DWORD *)(this + 1656); /*0x401eeb*/
        if ( v5 != 1 && v5 != 2 ) /*0x401efd*/
        {
          v6 = *(_DWORD *)(this + 1608); /*0x401f04*/
          v7 = 0; /*0x401f0a*/
          v12 = 0; /*0x401f0c*/
          if ( v6 > 0 ) /*0x401f12*/
          {
            v8 = (char *)(*(_DWORD *)(this + 1592) + 5); /*0x401f1a*/
            do /*0x401f31*/
            {
              v9 = *v8; /*0x401f20*/
              v10 = v7++; /*0x401f22*/
              v8 += 9; /*0x401f27*/
              --v6; /*0x401f2a*/
              v13[v10] = v9; /*0x401f2d*/
            }
            while ( v6 ); /*0x401f31*/
            v12 = v7; /*0x401f33*/
          }
          sub_401200(*(_DWORD *)(this + 1556)); /*0x401f3e*/
          sub_415BC0(v13, v12, *(_BYTE *)(this + 1584), &a2, 1); /*0x401f65*/
          (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 1556) + 20))(*(_DWORD *)(this + 1556)); /*0x401f75*/
        }
      }
      else if ( a3 == 2 ) /*0x401f93*/
      {
        v11 = *(_DWORD *)(this + 1656); /*0x401f95*/
        if ( v11 != 1 && v11 != 2 ) /*0x401fa3*/
        {
          sub_401200(*(_DWORD *)(this + 1556)); /*0x401fab*/
          sub_416030(*(unsigned __int8 *)(this + 1600), *(unsigned __int8 *)(this + 1584), &a2, 1); /*0x401fd0*/
          (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 1556) + 20))(*(_DWORD *)(this + 1556)); /*0x401fe0*/
        }
      }
    }
    else
    {
      sub_401200(*(_DWORD *)(this + 1556)); /*0x401e49*/
      v4 = *(unsigned __int8 *)(this + 1600); /*0x401e55*/
      if ( *(_DWORD *)(this + 1656) == 2 ) /*0x401e5c*/
        sub_4152D0(v4, 129, a2); /*0x401e77*/
      else
        sub_416070(v4, *(unsigned __int8 *)(this + 1584), a2); /*0x401eb8*/
      (*(void (__thiscall **)(_DWORD))(**(_DWORD **)(this + 1556) + 20))(*(_DWORD *)(this + 1556)); /*0x401e87*/
    }
  }
}