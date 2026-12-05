// rea decompile_all
// name: sub_415220
// address: 0x415220
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

void __thiscall sub_415220(unsigned __int8 *this)
{
  char v2; // bl
  unsigned __int8 v3; // al
  char v4; // al
  char v5; // [esp+8h] [ebp-4h]

  v2 = sub_414DE0(this); /*0x41522a*/
  v5 = v2; /*0x41522c*/
  if ( v2 ) /*0x415232*/
  {
    v3 = (*(int (__thiscall **)(unsigned __int8 *, unsigned __int8 *, char))(*(_DWORD *)this + 12))(this, this + 6, v5); /*0x415244*/
    *(this + 70) = v3; /*0x415246*/
    if ( v3 == v2 ) /*0x41524b*/
    {
      v4 = sub_414EA0(this); /*0x41525b*/
      if ( v4 ) /*0x415262*/
      {
        *(this + 5) = v4; /*0x415264*/
        *(this + 4) = 0; /*0x415267*/
      }
      else
      {
        switch ( *(this + 7) ) /*0x415279*/
        {
          case 1u: /*0x415279*/
          case 2u: /*0x415279*/
            sub_414F10((int)this); /*0x415282*/
            *(this + 4) = 0; /*0x415287*/
            break; /*0x41528e*/
          case 3u: /*0x415279*/
          case 4u: /*0x415279*/
            sub_414F70((int)this); /*0x415291*/
            goto LABEL_9; /*0x415291*/
          default:
            goto LABEL_9;
        }
      }
    }
    else
    {
      *(this + 5) = 1; /*0x41524d*/
      *(this + 4) = 0; /*0x415251*/
    }
  }
  else
  {
LABEL_9:
    *(this + 4) = 0; /*0x415296*/
  }
}