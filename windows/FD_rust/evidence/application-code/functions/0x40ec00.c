// rea decompile_all
// name: sub_40EC00
// address: 0x40ec00
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_40EC00(CWnd *this, int a2, unsigned __int8 a3)
{
  char *v4; // ebp
  int v5; // eax
  int v6; // edi
  bool v7; // zf
  int v8; // eax
  int v9; // eax
  char v11; // [esp-8h] [ebp-74h]
  int v12; // [esp-4h] [ebp-70h]
  char v13; // [esp+13h] [ebp-59h] BYREF
  int v14; // [esp+14h] [ebp-58h]
  int v15; // [esp+18h] [ebp-54h]
  int v16; // [esp+1Ch] [ebp-50h]
  _BYTE v17[72]; // [esp+20h] [ebp-4Ch] BYREF

  v15 = *(_DWORD *)(*((_DWORD *)this + 129) + 8); /*0x40ec21*/
  v4 = (char *)this + 200; /*0x40ec25*/
  v13 = 1; /*0x40ec34*/
  sub_411160(0); /*0x40ec38*/
  v16 = sub_40EAF0((int)this); /*0x40ec44*/
  if ( (*((_DWORD *)this + 147) != 1 || *((_DWORD *)this + 145) == 1) && sub_40EA10(this, a3, a2) == -1 /*0x40ec9a*/
    || sub_40EA10(this, 1u, (int)&v13) == -1 )
  {
LABEL_4:
    if ( *((_DWORD *)this + 150) ) /*0x40ec6a*/
      CWnd::MessageBoxA(this, byte_454AC4, byte_454AD4, 0x10u); /*0x40ec85*/
    else
      CWnd::MessageBoxA(this, "Firmware upgrade failed", "Firmware upgrade", 0x10u); /*0x40ed20*/
  }
  else
  {
    v5 = *((_DWORD *)this + 146); /*0x40ec9c*/
    LOBYTE(v14) = 1; /*0x40eca4*/
    v6 = 1; /*0x40eca8*/
    if ( v5 >= 1 ) /*0x40ecaa*/
    {
      v7 = v5 == 1; /*0x40ecac*/
      do /*0x40ed12*/
      {
        v12 = *((_DWORD *)this + 145); /*0x40ecbd*/
        v11 = *((_DWORD *)this + 144); /*0x40ecc2*/
        v13 = 2 * !v7 + 4; /*0x40eccb*/
        sub_40E930(this, v17, v6, v14, v13, v11, v12); /*0x40ecd8*/
        LOBYTE(v14) = v14 + 1; /*0x40ecdd*/
        v8 = sub_40EA10(this, 0x46u, (int)v17); /*0x40ecea*/
        if ( v8 == 6 ) /*0x40ecf2*/
        {
          sub_411200(v4); /*0x40ecf6*/
        }
        else
        {
          if ( v8 != 21 ) /*0x40ed00*/
            goto LABEL_4; /*0x40ed00*/
          --v6; /*0x40ed06*/
        }
        v9 = *((_DWORD *)this + 146); /*0x40ed08*/
        v7 = ++v6 == v9; /*0x40ed10*/
      }
      while ( v6 <= v9 ); /*0x40ed12*/
    }
  }
  CWnd::EnableWindow((CWnd *)((char *)this + 116), 1); /*0x40ed29*/
  return sub_415640(v16, *(_DWORD *)(v15 + 1044)); /*0x40ed43*/
}