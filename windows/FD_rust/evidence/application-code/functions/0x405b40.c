// rea decompile_all
// name: sub_405B40
// address: 0x405b40
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

BOOL __thiscall sub_405B40(int *this, int a2, _DWORD *a3, int a4)
{
  int v4; // esi
  _BYTE *v7; // eax
  char v8; // cl
  int v9; // esi
  _BYTE *v10; // ecx
  char v11; // dl
  int v12; // eax
  _WORD v13[8]; // [esp+8h] [ebp-10h] BYREF

  v4 = a2; /*0x405b44*/
  if ( a2 == -1 ) /*0x405b4e*/
    return 0; /*0x405b57*/
  sub_401200(*(this + 61)); /*0x405b60*/
  if ( a4 != 1 ) /*0x405b6c*/
  {
    if ( a4 != 2 ) /*0x405bae*/
    {
      v9 = sub_415DB0(v4, 0, a3, 5); /*0x405c12*/
      goto LABEL_11; /*0x405c12*/
    }
    if ( (unsigned __int8)sub_415370(v4, 0, v13, 4) == 4 ) /*0x405bc7*/
    {
      v10 = a3; /*0x405bc9*/
      *a3 = -1; /*0x405bd0*/
      v11 = v13[0] % 100; /*0x405bdd*/
      *v10 = v13[0] / 100; /*0x405bdf*/
      v12 = v13[1]; /*0x405be1*/
      v10[1] = v11; /*0x405be6*/
      v9 = 5; /*0x405bec*/
      v10[3] = v12 / 100; /*0x405bf1*/
      v10[4] = v12 % 100; /*0x405bf4*/
      goto LABEL_11; /*0x405bf7*/
    }
LABEL_9:
    v9 = 0; /*0x405bf9*/
    goto LABEL_11; /*0x405bfb*/
  }
  if ( sub_415DB0(v4, 0, &a2, 4) != 4 ) /*0x405b86*/
    goto LABEL_9; /*0x405b86*/
  v7 = a3; /*0x405b88*/
  *a3 = -1; /*0x405b8f*/
  v7[4] = -1; /*0x405b91*/
  *v7 = BYTE2(a2); /*0x405b98*/
  v8 = a2; /*0x405b9a*/
  v7[1] = BYTE1(a2); /*0x405b9e*/
  v7[3] = v8; /*0x405ba1*/
  v9 = 5; /*0x405ba4*/
LABEL_11:
  (*(void (__thiscall **)(_DWORD))(*(_DWORD *)*(this + 61) + 20))(*(this + 61)); /*0x405c14*/
  return v9 == 5; /*0x405b50*/
}