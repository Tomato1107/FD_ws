// rea decompile_all
// name: sub_413EB0
// address: 0x413eb0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_413EB0(int this, HDC *a2, int color)
{
  int v4; // ebx
  int v5; // ebp
  HPEN Pen; // eax
  int v8; // eax
  int v9; // eax
  int v10; // ebp
  char *v11; // edx
  void (__thiscall *v12)(HDC *, _DWORD, int, volatile signed __int32 *, int); // eax
  int v13; // ebp
  volatile signed __int32 *v14; // eax
  char *v15; // edx
  int v16; // eax
  void (__thiscall *v17)(HDC *, int, int, volatile signed __int32 *, int); // eax
  volatile signed __int32 *v18; // eax
  int v19; // ebp
  int v20; // ebp
  int v21; // eax
  int v23; // [esp+4h] [ebp-58h]
  int v24; // [esp+8h] [ebp-54h]
  int v25; // [esp+10h] [ebp-4Ch]
  volatile signed __int32 *v26; // [esp+28h] [ebp-34h] BYREF
  volatile signed __int32 *v27; // [esp+2Ch] [ebp-30h] BYREF
  int v28; // [esp+30h] [ebp-2Ch]
  int h; // [esp+34h] [ebp-28h] BYREF
  _DWORD v30[2]; // [esp+38h] [ebp-24h] BYREF
  _DWORD v31[2]; // [esp+40h] [ebp-1Ch] BYREF
  _DWORD v32[2]; // [esp+48h] [ebp-14h] BYREF
  int v33; // [esp+58h] [ebp-4h]
  CDC *v34; // [esp+60h] [ebp+4h]

  v4 = 0; /*0x413ed9*/
  v31[1] = 0; /*0x413edb*/
  v31[0] = &CPen::`vftable'; /*0x413edf*/
  v5 = color; /*0x413ee7*/
  v33 = 0; /*0x413ef0*/
  Pen = CreatePen(1, 1, color); /*0x413ef4*/
  CGdiObject::Attach((CGdiObject *)v31, Pen); /*0x413eff*/
  h = unknown_libname_91(v31); /*0x413f14*/
  v30[1] = 0; /*0x413f18*/
  v30[0] = &CFont::`vftable'; /*0x413f1c*/
  v24 = *(_DWORD *)(this + 592); /*0x413f30*/
  LOBYTE(v33) = 1; /*0x413f35*/
  CFont::CreatePointFont((CFont *)v30, v24, "Arial", (struct CDC *)a2); /*0x413f3a*/
  (*((void (__thiscall **)(HDC *, _DWORD *))*a2 + 10))(a2, v30); /*0x413f4b*/
  (*((void (__thiscall **)(HDC *, int))*a2 + 12))(a2, v5); /*0x413f55*/
  v34 = 0; /*0x413f57*/
  v8 = sub_4200D6(); /*0x413f5b*/
  if ( !v8 ) /*0x413f69*/
    sub_4010C0(-2147467259); /*0x413f70*/
  color = (*(int (__thiscall **)(int))(*(_DWORD *)v8 + 12))(v8) + 16; /*0x413f81*/
  v9 = *(_DWORD *)(this + 580); /*0x413f85*/
  LOBYTE(v33) = 2; /*0x413f8d*/
  if ( v9 > 0 ) /*0x413f92*/
  {
    do /*0x414106*/
    {
      v10 = v9 - *(_DWORD *)(this + 96) - (_DWORD)v34; /*0x413fa3*/
      CDC::MoveTo(a2, v32, 0, v10); /*0x413fab*/
      CDC::LineTo((CDC *)a2, *(_DWORD *)(this + 584), v10); /*0x413fba*/
      sub_403480(&color, "%d", v4 / *(_DWORD *)(this + 88)); /*0x413fd0*/
      v11 = (char *)color; /*0x413fd5*/
      if ( ((1 - *(_DWORD *)(color - 4)) | *(_DWORD *)(color - 8)) < 0 ) /*0x413fe9*/
      {
        sub_4020A0(&color, 0); /*0x413ff1*/
        v11 = (char *)color; /*0x413ff6*/
      }
      sub_404510(&v26, v11); /*0x413fff*/
      v25 = *((_DWORD *)v26 - 3); /*0x41400d*/
      v12 = (void (__thiscall *)(HDC *, _DWORD, int, volatile signed __int32 *, int))*((_DWORD *)*a2 + 23); /*0x41400f*/
      v13 = v10 - 25; /*0x414012*/
      LOBYTE(v33) = 3; /*0x41401a*/
      v12(a2, 0, v13, v26, v25); /*0x41401f*/
      v14 = v26 - 4; /*0x414025*/
      LOBYTE(v33) = 2; /*0x414028*/
      if ( _InterlockedDecrement(v26 - 1) <= 0 ) /*0x41403a*/
        (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v14 + 4))(v14); /*0x414044*/
      sub_403480(&color, "%d", (v4 - 2000) / *(_DWORD *)(this + 92)); /*0x41405b*/
      v15 = (char *)color; /*0x414060*/
      if ( ((1 - *(_DWORD *)(color - 4)) | *(_DWORD *)(color - 8)) < 0 ) /*0x414074*/
      {
        sub_4020A0(&color, 0); /*0x41407c*/
        v15 = (char *)color; /*0x414081*/
      }
      sub_404510(&v27, v15); /*0x41408a*/
      v16 = *(_DWORD *)(this + 584); /*0x414096*/
      v28 = *((_DWORD *)v27 - 3); /*0x41409c*/
      v23 = v16 - 70; /*0x4140ab*/
      v17 = (void (__thiscall *)(HDC *, int, int, volatile signed __int32 *, int))*((_DWORD *)*a2 + 23); /*0x4140ac*/
      LOBYTE(v33) = 4; /*0x4140b1*/
      v17(a2, v23, v13, v27, v28); /*0x4140b6*/
      v18 = v27 - 4; /*0x4140bc*/
      LOBYTE(v33) = 2; /*0x4140bf*/
      if ( _InterlockedDecrement(v27 - 1) <= 0 ) /*0x4140d1*/
        (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v18 + 4))(v18); /*0x4140db*/
      v9 = *(_DWORD *)(this + 580); /*0x4140f4*/
      v4 += 400; /*0x4140fa*/
      v34 = (CDC *)((char *)v34 + (int)(*(float *)(this + 588) * 400.0)); /*0x414102*/
    }
    while ( (int)v34 < v9 ); /*0x414106*/
    v4 = 0; /*0x41410c*/
  }
  v19 = *(_DWORD *)(this + 584); /*0x41410e*/
  if ( v19 > 0 ) /*0x414116*/
  {
    do /*0x414149*/
    {
      v20 = v19 - v4; /*0x41411a*/
      CDC::MoveTo(a2, v32, v20, 0); /*0x414124*/
      CDC::LineTo((CDC *)a2, v20, *(_DWORD *)(this + 580)); /*0x414133*/
      v19 = *(_DWORD *)(this + 584); /*0x41413b*/
      v4 += 10 * *(_DWORD *)(this + 100); /*0x414144*/
    }
    while ( v4 < v19 ); /*0x414149*/
  }
  SelectObject(a2[1], &h); /*0x414154*/
  CGdiObject::DeleteObject((CGdiObject *)v31); /*0x41415e*/
  CGdiObject::DeleteObject((CGdiObject *)v30); /*0x414167*/
  v21 = color - 16; /*0x414170*/
  LOBYTE(v33) = 1; /*0x414173*/
  if ( _InterlockedDecrement((volatile signed __int32 *)(color - 16 + 12)) <= 0 ) /*0x414185*/
    (*(void (__stdcall **)(int))(**(_DWORD **)v21 + 4))(v21); /*0x41418f*/
  LOBYTE(v33) = 0; /*0x414195*/
  v30[0] = &CFont::`vftable'; /*0x41419a*/
  sub_411330((CGdiObject *)v30); /*0x4141a2*/
  v33 = -1; /*0x4141ab*/
  v31[0] = &CPen::`vftable'; /*0x4141b3*/
  return sub_411330((CGdiObject *)v31); /*0x4141c0*/
}