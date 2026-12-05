// rea decompile_all
// name: sub_415950
// address: 0x415950
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_415950(_DWORD *this)
{
  DWORD v1; // ebx
  LSTATUS v3; // eax
  LSTATUS v4; // edi
  char **v5; // eax
  volatile signed __int32 **v6; // ecx
  volatile signed __int32 *v7; // eax
  DWORD cbData; // [esp+10h] [ebp-5Ch] BYREF
  DWORD cchValueName; // [esp+14h] [ebp-58h] BYREF
  HKEY phkResult; // [esp+18h] [ebp-54h] BYREF
  volatile signed __int32 *v12; // [esp+1Ch] [ebp-50h] BYREF
  DWORD Type; // [esp+20h] [ebp-4Ch] BYREF
  BYTE Data[28]; // [esp+24h] [ebp-48h] BYREF
  CHAR ValueName[28]; // [esp+40h] [ebp-2Ch] BYREF
  int v16; // [esp+68h] [ebp-4h]

  cchValueName = 25; /*0x415986*/
  cbData = 25; /*0x41598a*/
  v1 = 0; /*0x415998*/
  if ( !RegOpenKeyExA(HKEY_LOCAL_MACHINE, "HARDWARE\\DEVICEMAP\\SERIALCOMM\\", 0, 0x20019u, &phkResult) ) /*0x4159a7*/
  {
    *(this + 257) = 0; /*0x4159b5*/
    do /*0x415a65*/
    {
      v3 = RegEnumValueA(phkResult, v1, ValueName, &cchValueName, 0, &Type, Data, &cbData); /*0x4159e1*/
      v4 = v3; /*0x4159e7*/
      ++v1; /*0x4159e9*/
      if ( !v3 || v3 == 234 ) /*0x4159f4*/
      {
        v5 = (char **)sub_4158B0(&v12, (char *)Data); /*0x4159ff*/
        v6 = (volatile signed __int32 **)(this + *(this + 257) + 1); /*0x415a0a*/
        v16 = 0; /*0x415a0f*/
        sub_4033C0(v6, v5); /*0x415a17*/
        v7 = v12 - 4; /*0x415a20*/
        v16 = -1; /*0x415a23*/
        if ( _InterlockedDecrement(v12 - 1) <= 0 ) /*0x415a38*/
          (*(void (__stdcall **)(volatile signed __int32 *))(**(_DWORD **)v7 + 4))(v7); /*0x415a42*/
        ++*(this + 257); /*0x415a44*/
      }
      cchValueName = 25; /*0x415a4f*/
      cbData = 25; /*0x415a53*/
    }
    while ( !v4 || v4 == 234 ); /*0x415a65*/
    RegCloseKey(phkResult); /*0x415a70*/
  }
  return *(this + 257); /*0x415a7c*/
}