// rea decompile_all
// name: sub_414FB0
// address: 0x414fb0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_414FB0(_DWORD **this)
{
  unsigned __int8 v2; // al
  char v3; // al
  int v4; // edi
  char v5; // dl
  char v6; // al
  char v7; // cl
  char v8; // al
  bool v9; // cf
  char v10; // cl
  char v11; // dl
  unsigned int v12; // ecx
  unsigned __int8 v13; // al
  unsigned __int16 v14; // bx
  unsigned __int16 v15; // dx
  unsigned __int8 v16; // cl
  char v17; // al
  char v18; // dl
  __int16 v19; // cx
  char v20; // al
  int v21; // eax
  int v22; // ebp
  _BYTE *v23; // ecx
  unsigned __int8 v24; // bl
  __int16 v25; // ax
  void (__thiscall *v26)(_DWORD **); // edx

  if ( !*((_BYTE *)this + 4) ) /*0x414fb3*/
  {
    v2 = *((_BYTE *)this + 72); /*0x414fbd*/
    if ( v2 <= 0xF7u ) /*0x414fc2*/
    {
      *((_BYTE *)this + 6) = v2; /*0x414fca*/
      v3 = *((_BYTE *)this + 73); /*0x414fcd*/
      *((_BYTE *)this + 7) = v3; /*0x414fd0*/
      v4 = (int)*(this + 20); /*0x414fda*/
      *((_BYTE *)this + 70) = 0; /*0x414fdd*/
      switch ( v3 ) /*0x414ff1*/
      {
        case 1: /*0x414ff1*/
        case 2: /*0x414ff1*/
        case 3: /*0x414ff1*/
        case 4: /*0x414ff1*/
          v5 = *((_BYTE *)this + 74); /*0x414ffc*/
          v6 = *((_BYTE *)this + 77); /*0x414fff*/
          *((_BYTE *)this + 8) = *((_BYTE *)this + 75); /*0x415002*/
          v7 = *((_BYTE *)this + 76); /*0x415005*/
          *((_BYTE *)this + 9) = v5; /*0x415009*/
          *((_BYTE *)this + 10) = v6; /*0x41500c*/
          *((_BYTE *)this + 11) = v7; /*0x41500f*/
          *((_BYTE *)this + 70) = 6; /*0x415012*/
          goto LABEL_23; /*0x415016*/
        case 5: /*0x414ff1*/
          v8 = *((_BYTE *)this + 74); /*0x41501e*/
          *((_BYTE *)this + 8) = *((_BYTE *)this + 75); /*0x415024*/
          *((_BYTE *)this + 9) = v8; /*0x415027*/
          v9 = *(_WORD *)v4 != 0; /*0x41502a*/
          *((_BYTE *)this + 11) = 0; /*0x41502d*/
          *((_BYTE *)this + 10) = -v9; /*0x415032*/
          *((_BYTE *)this + 70) = 6; /*0x415035*/
          goto LABEL_23; /*0x415039*/
        case 6: /*0x414ff1*/
          v10 = *((_BYTE *)this + 74); /*0x415042*/
          *((_BYTE *)this + 8) = *((_BYTE *)this + 75); /*0x415045*/
          *((_BYTE *)this + 9) = v10; /*0x415048*/
          *((_BYTE *)this + 10) = *(_BYTE *)(v4 + 1); /*0x41504e*/
          *((_BYTE *)this + 11) = *(_BYTE *)v4; /*0x415054*/
          *((_BYTE *)this + 70) = 6; /*0x415057*/
          goto LABEL_23; /*0x41505b*/
        case 15: /*0x414ff1*/
          v11 = *((_BYTE *)this + 74); /*0x415063*/
          *((_BYTE *)this + 8) = *((_BYTE *)this + 75); /*0x415066*/
          v12 = *((unsigned __int16 *)this + 38); /*0x415069*/
          *((_BYTE *)this + 9) = v11; /*0x41506d*/
          v13 = 2 * (v12 >> 4); /*0x415078*/
          if ( (v12 & 0xF) != 0 ) /*0x415087*/
            ++v13; /*0x415089*/
          *((_BYTE *)this + 12) = v13; /*0x41508e*/
          *((_BYTE *)this + 10) = BYTE1(v12); /*0x415095*/
          v14 = v13; /*0x41509b*/
          *((_BYTE *)this + 11) = *((_BYTE *)this + 76); /*0x41509e*/
          v15 = 0; /*0x4150a3*/
          *((_BYTE *)this + 70) = 7; /*0x4150a5*/
          if ( !v13 ) /*0x4150ac*/
            goto LABEL_23; /*0x4150ac*/
          while ( 1 ) /*0x4150b2*/
          {
            v16 = *((_BYTE *)this + 70); /*0x4150b2*/
            if ( v16 >= 0x40u ) /*0x4150b8*/
              goto LABEL_21; /*0x4150b8*/
            if ( (v15 & 1) != 0 ) /*0x4150d3*/
              v17 = *(_BYTE *)(v4 + 2 * (v15 >> 1)); /*0x4150d7*/
            else
              v17 = *(_BYTE *)(v4 + 2 * (v15 >> 1) + 1); /*0x4150de*/
            *((_BYTE *)this + v16 + 6) = v17; /*0x4150e2*/
            ++*((_BYTE *)this + 70); /*0x4150e6*/
            if ( ++v15 >= v14 ) /*0x4150ed*/
              goto LABEL_23; /*0x4150ed*/
          }
        case 16: /*0x414ff1*/
          v18 = *((_BYTE *)this + 74); /*0x4150f4*/
          *((_BYTE *)this + 8) = *((_BYTE *)this + 75); /*0x4150f7*/
          v19 = *((_WORD *)this + 38); /*0x4150fa*/
          *((_BYTE *)this + 10) = HIBYTE(*((_WORD *)this + 38)); /*0x415103*/
          v20 = *((_BYTE *)this + 76); /*0x415106*/
          *((_BYTE *)this + 11) = v20; /*0x415109*/
          *((_BYTE *)this + 9) = v18; /*0x41510e*/
          *((_BYTE *)this + 12) = 2 * v20; /*0x415111*/
          v21 = 0; /*0x415116*/
          *((_BYTE *)this + 70) = 7; /*0x415118*/
          if ( !v19 ) /*0x41511f*/
            goto LABEL_23; /*0x41511f*/
          break; /*0x41511f*/
        case 17: /*0x414ff1*/
        case 65: /*0x414ff1*/
          *((_BYTE *)this + 70) = 2; /*0x41515c*/
          goto LABEL_23; /*0x41515c*/
        default:
          goto LABEL_23;
      }
      do /*0x41514f*/
      {
        v22 = *((unsigned __int8 *)this + 70); /*0x415121*/
        if ( v22 + 1 >= 64 ) /*0x41512b*/
        {
LABEL_21:
          *((_BYTE *)this + 5) = 5; /*0x415153*/
          return; /*0x41515b*/
        }
        v23 = (_BYTE *)(v4 + 2 * (unsigned __int16)v21); /*0x415130*/
        *((_BYTE *)this + v22 + 6) = v23[1]; /*0x415136*/
        *((_BYTE *)this + (unsigned __int8)++*((_BYTE *)this + 70) + 6) = *v23; /*0x415143*/
        ++*((_BYTE *)this + 70); /*0x415147*/
        ++v21; /*0x41514a*/
      }
      while ( (unsigned __int16)v21 < *((_WORD *)this + 38) ); /*0x41514f*/
LABEL_23:
      v24 = *((_BYTE *)this + 70); /*0x415160*/
      v25 = sub_414E50((unsigned __int8 *)this, v24); /*0x415167*/
      *((_BYTE *)this + v24 + 6) = HIBYTE(v25); /*0x415177*/
      *((_BYTE *)this + (unsigned __int8)++*((_BYTE *)this + 70) + 6) = v25; /*0x415182*/
      v26 = (void (__thiscall *)(_DWORD **))**this; /*0x415188*/
      ++*((_BYTE *)this + 70); /*0x41518a*/
      v26(this); /*0x41518f*/
      ((void (__thiscall *)(_DWORD **, int, _DWORD))(*this)[2])(this, (int)this + 6, *((unsigned __int8 *)this + 70)); /*0x4151a1*/
      ((void (__thiscall *)(_DWORD **))(*this)[1])(this); /*0x4151aa*/
      *((_BYTE *)this + 4) = 1; /*0x4151ae*/
      *((_BYTE *)this + 5) = 0; /*0x4151b2*/
    }
    else
    {
      *((_BYTE *)this + 5) = 4; /*0x414fc4*/
    }
  }
}