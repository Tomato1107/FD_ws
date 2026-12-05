// rea decompile_all
// name: sub_414DE0
// address: 0x414de0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

char __thiscall sub_414DE0(_BYTE *this)
{
  char v1; // al
  char result; // al

  switch ( *(this + 73) )
  {
    case 1:
    case 2:
      v1 = *(this + 76); /*0x414df8*/
      goto LABEL_3; /*0x414df8*/
    case 3:
    case 4:
      v1 = 2 * *(this + 76); /*0x414e0b*/
LABEL_3:
      result = v1 + 5; /*0x414dfb*/
      if ( (unsigned __int8)result > 0x40u ) /*0x414dff*/
      {
        *(this + 5) = 5; /*0x414e01*/
        result = 0; /*0x414e05*/
      }
      break; /*0x414e05*/
    case 5:
    case 6:
    case 0xF:
    case 0x10:
      result = *(this + 72) != 0 ? 8 : 0;
      break; /*0x414e18*/
    case 0x11:
      result = 8; /*0x414e19*/
      break; /*0x414e1b*/
    default:
      *(this + 5) = 2; /*0x414e1c*/
      result = 0; /*0x414e20*/
      break; /*0x414e20*/
  }
  return result; /*0x414e07*/
}