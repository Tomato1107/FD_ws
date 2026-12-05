"""Review probes: hidden real Win32 controls, scripted worker, no hardware/network."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from unittest.mock import patch
from types import SimpleNamespace
from FD_python.native import Native
from FD_python.tests.test_native import IdleWorker
from FD_python.firmware import FirmwareMode
from FD_python.formats import FirmwareImage
from FD_python.win32ui import item,get,text,si
from queue import Full
import win32gui as gui
import json,tempfile,os,hashlib
results=[]
w=IdleWorker();a=Native(True,w);a.info=lambda *args:None;a.create(False)
try:
 a.connected=True;a.firmware=FirmwareImage(b'valid',FirmwareMode.BUS,True);a.firmware_name='old.bin';a.update_enabled()
 with tempfile.TemporaryDirectory() as tmp:
  invalid=Path(tmp)/'invalid.hex';invalid.write_bytes(b'bad');error=None
  with patch('FD_python.native.file_dialog',return_value=invalid):
   try:a.command(a.pages[2],1122,0)
   except Exception as exc:error=str(exc)
  results.append({'case':'bad_local_firmware_keeps_old','exception':error,'firmware_name':a.firmware_name,'retained_bytes':a.firmware.data.decode() if a.firmware else None,'upgrade_enabled':bool(gui.IsWindowEnabled(item(a.pages[2],1123)))})
 a.selected=SimpleNamespace(id=1,profile=SimpleNamespace(register=lambda address:None));a.testing=True;a.busy=True;a.update_enabled();w.commands.clear()
 stop_enabled=gui.IsWindowEnabled(item(a.pages[2],1260));a.command(a.pages[2],1260,0);a.update_enabled()
 results.append({'case':'stop_test_during_busy','button_was_enabled':bool(stop_enabled),'testing_after_click':a.testing,'cancel_set':w.cancel.is_set(),'commands_posted':list(w.commands),'label_after_click':get(a.pages[2],1260)})
 a.testing=False;a.busy=False;w.commands.clear();d=a.pages[0];text(d,1259,'1234');a.command(d,1260,0)
 results.append({'case':'set_does_not_update_slider','position_text':get(d,1259),'slider_position':si(d,1105,0x400),'posted_target':w.commands[-1][1].position})
 a.sequence=True;a.busy=False;w.commands.clear()
 with patch.object(w,'post',side_effect=Full('queue full')):
  try:a.switch_page(1)
  except Full:pass
 results.append({'case':'page_switch_post_failure','visible_page':a.tab,'sequence_flag':a.sequence,'posted_commands':list(w.commands)})
finally:
 a.busy=False;a.close();a.drain()
original=Path.cwd()
with tempfile.TemporaryDirectory() as tmp:
 os.chdir(tmp);Path('record.txt').mkdir();w=IdleWorker();a=Native(True,w);a.info=lambda *args:None
 try:
  a.create(False);error=None
 except Exception as exc:error=f'{type(exc).__name__}: {exc}'
 finally:
  results.append({'case':'record_path_directory_prevents_startup','error':error,'ready':a.ready})
  if a.main and gui.IsWindow(a.main):gui.DestroyWindow(a.main)
  os.chdir(original)
report={'source_hashes':{f:hashlib.sha256(Path(f).read_bytes()).hexdigest() for f in ['FD_python/native.py','FD_python/win32ui.py','FD_python/graphics.py','FD_python/worker.py']},'results':results,'limits':'Hidden Win32 control probes. No human desktop, UART, device or vendor network exercised.'}
print(json.dumps(report,indent=2))
Path(__file__).with_name('native-review-repro.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
