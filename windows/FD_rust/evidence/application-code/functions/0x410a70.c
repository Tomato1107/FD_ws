// rea decompile_all
// name: sub_410A70
// address: 0x410a70
// body: unavailable
// body_reason: procedure_info is unavailable, so function body ranges are unknown.
// provider: IDA MCP adapter 1 (ida)
// analysis_profile: 7537dbd446151f12037967004258bb3f855c2c67631875bd6a1a7cd5fd182f92
// limitations: Provider version identifies the REA IDA adapter. IDA engine and upstream distribution versions are unknown unless separately observed; MCP serverInfo is reported independently.; Results describe the current IDA analysis database. Input identity does not prove an unmodified database; patches, annotations, analysis completeness, and database revision remain unknown.; Live results are never replayed from analysis snapshots. Target checks before and after a request do not provide an atomic lock against external GUI changes.; Caller cancellation drains the in-flight MCP request before cleanup; it does not prove that IDA engine work was interrupted.; Headless workers are released through the upstream database lifecycle. Abrupt termination of REA, its proxy, or the supervisor cannot prove worker cleanup; inspect upstream inventory after an interrupted process.; Complete function body ranges, typed references, unresolved indirect calls, referenced data, and basic blocks are unavailable in this adapter. Empty unsupported dossier facets are unknown, not observed absence.
// pseudocode: provider-specific; not original source

int __thiscall sub_410A70(volatile signed __int32 **this, struct tagMSG *a2)
{
  int result; // eax

  if ( a2->message != 256 ) /*0x410a7f*/
    return CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410b46*/
  switch ( a2->wParam ) /*0x410a9b*/
  {
    case 'B': /*0x410a9b*/
      sub_404460( /*0x410aad*/
        this + 127,
        "bus device (*.hex)|*.hex|bus device (*.bin)|*.bin|pwm device (*.fbin)|*.fbin|modbus device (*.mbin)|*.mbin|open "
        "device (*.xbin)|*.xbin||");
      *(this + 147) = 0; /*0x410ab5*/
      result = CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410abf*/
      break; /*0x410ac6*/
    case 'M': /*0x410a9b*/
      sub_404460( /*0x410afb*/
        this + 127,
        "modbus device (*.hex)|*.hex|bus device (*.bin)|*.bin|pwm device (*.fbin)|*.fbin|modbus device (*.mbin)|*.mbin|op"
        "en device (*.xbin)|*.xbin||");
      *(this + 147) = (volatile signed __int32 *)2; /*0x410b03*/
      result = CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410b0d*/
      break; /*0x410b14*/
    case 'R': /*0x410a9b*/
      sub_404460( /*0x410ad4*/
        this + 127,
        "pwm device (*.hex)|*.hex|bus device (*.bin)|*.bin|pwm device (*.fbin)|*.fbin|modbus device (*.mbin)|*.mbin|open "
        "device (*.xbin)|*.xbin||");
      *(this + 147) = (volatile signed __int32 *)1; /*0x410adc*/
      result = CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410ae6*/
      break; /*0x410aed*/
    case 'T': /*0x410a9b*/
      sub_40FA80((CWnd *)this, 116); /*0x410b19*/
      result = CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410b21*/
      break; /*0x410b28*/
    case 'U': /*0x410a9b*/
      sub_40FA80((CWnd *)this, 117); /*0x410b41*/
      return CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410b41*/
    case 'Y': /*0x410a9b*/
      sub_40FA80((CWnd *)this, 121); /*0x410b2d*/
      result = CDialog::PreTranslateMessage((CDialog *)this, a2); /*0x410b35*/
      break; /*0x410b3c*/
    default:
      return CDialog::PreTranslateMessage((CDialog *)this, a2);
  }
  return result; /*0x410ac4*/
}