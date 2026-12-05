// rea decompile_all
// name: sub_4010E0
// address: 0x4010e0
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

_WORD *__cdecl sub_4010E0(HMODULE hModule, HRSRC hResInfo, char a3)
{
  _WORD *result; // eax
  _WORD *v4; // esi
  unsigned int v5; // eax
  int v6; // ecx

  result = LoadResource(hModule, hResInfo); /*0x4010ec*/
  if ( result )
  {
    v4 = LockResource(result); /*0x401101*/
    if ( !v4 ) /*0x401105*/
      return 0; /*0x401105*/
    v5 = (unsigned int)v4 + SizeofResource(hModule, hResInfo); /*0x401113*/
    v6 = a3 & 0xF; /*0x401115*/
    if ( (a3 & 0xF) != 0 ) /*0x401118*/
    {
      while ( (unsigned int)v4 < v5 ) /*0x401122*/
      {
        --v6; /*0x401124*/
        v4 += (unsigned __int16)*v4 + 1; /*0x40112a*/
        if ( !v6 ) /*0x40112e*/
          goto LABEL_6; /*0x40112e*/
      }
      return 0; /*0x401122*/
    }
LABEL_6:
    if ( (unsigned int)v4 >= v5 ) /*0x401132*/
      return 0; /*0x401139*/
    return *v4 != 0 ? v4 : 0;
  }
  return result; /*0x4010f6*/
}