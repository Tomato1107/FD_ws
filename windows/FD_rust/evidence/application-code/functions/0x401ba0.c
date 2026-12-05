// rea decompile_all
// name: sub_401BA0
// address: 0x401ba0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_401BA0(CWnd *this, int a2, __int16 a3, __int16 a4, __int16 a5, int a6)
{
  int v7; // eax
  int v8; // eax
  int v9; // edx
  unsigned __int8 v10; // bl
  int v11; // eax
  int v12; // ecx
  _BYTE *v13; // eax
  int v14; // edi
  int v15; // eax
  struct CWnd *DlgItem; // eax
  int v17; // [esp+4h] [ebp-10Ch]
  _BYTE *v18; // [esp+8h] [ebp-108h]
  _BYTE v19[256]; // [esp+Ch] [ebp-104h] BYREF

  if ( *((_DWORD *)this + 400) != -1 ) /*0x401bbe*/
  {
    if ( !a6 ) /*0x401bcd*/
    {
      sub_401200(*((_DWORD *)this + 389)); /*0x401bd9*/
      v7 = *((_DWORD *)this + 414); /*0x401bde*/
      if ( v7 == 1 ) /*0x401be7*/
      {
        sub_4160B0(*((unsigned __int8 *)this + 1600), *((unsigned __int8 *)this + 1582), a2); /*0x401c07*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 389) + 20))(*((_DWORD *)this + 389)); /*0x401c17*/
      }
      else
      {
        if ( v7 == 2 ) /*0x401c28*/
          sub_413040(*((unsigned __int8 *)this + 1600), a2, a3, a5); /*0x401c49*/
        else
          sub_4161A0(*((unsigned __int8 *)this + 1600), a2, a5, a3, a4); /*0x401c87*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 389) + 20))(*((_DWORD *)this + 389)); /*0x401c59*/
      }
      goto LABEL_23; /*0x401c19*/
    }
    if ( a6 != 1 ) /*0x401ca1*/
    {
      if ( a6 == 2 ) /*0x401d71*/
      {
        v15 = *((_DWORD *)this + 414); /*0x401d73*/
        if ( v15 == 1 || v15 == 2 ) /*0x401d81*/
          return; /*0x401d81*/
        sub_401200(*((_DWORD *)this + 389)); /*0x401d89*/
        sub_416240(*((unsigned __int8 *)this + 1600), a2, a5, a3, a4); /*0x401dbc*/
        (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 389) + 20))(*((_DWORD *)this + 389)); /*0x401dcc*/
      }
LABEL_23:
      DlgItem = CWnd::GetDlgItem(this, 1169); /*0x401dce*/
      SendMessageA(*((HWND *)DlgItem + 8), 0xF1u, 1u, 0); /*0x401de7*/
      return; /*0x401de7*/
    }
    v8 = *((_DWORD *)this + 414); /*0x401ca7*/
    if ( v8 != 1 && v8 != 2 ) /*0x401cb9*/
    {
      v9 = *((_DWORD *)this + 402); /*0x401cbf*/
      v10 = 0; /*0x401cc6*/
      LOBYTE(v17) = 0; /*0x401cc8*/
      if ( v9 > 0 ) /*0x401cce*/
      {
        v11 = *((_DWORD *)this + 398); /*0x401cd0*/
        v18 = (_BYTE *)(*((_DWORD *)this + 403) + v11 + 8 * *((_DWORD *)this + 403) + 2); /*0x401ce5*/
        v12 = 0; /*0x401ce9*/
        v13 = (_BYTE *)(v11 + 2); /*0x401ceb*/
        v14 = v9; /*0x401cee*/
        do /*0x401d16*/
        {
          if ( *v18 == *v13 ) /*0x401cf8*/
            v19[v10++] = *(_BYTE *)(*((_DWORD *)this + 398) + v12 + 5); /*0x401d07*/
          v12 += 9; /*0x401d0d*/
          v13 += 9; /*0x401d10*/
          --v14; /*0x401d13*/
        }
        while ( v14 ); /*0x401d16*/
        LOBYTE(v17) = v10; /*0x401d19*/
      }
      sub_401200(*((_DWORD *)this + 389)); /*0x401d24*/
      sub_4162E0(v19, v17, a2, a5, a3, a4); /*0x401d59*/
      (*(void (__thiscall **)(_DWORD))(**((_DWORD **)this + 389) + 20))(*((_DWORD *)this + 389)); /*0x401d69*/
      goto LABEL_23; /*0x401d6c*/
    }
  }
}