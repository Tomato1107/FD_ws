"""Own hidden native controls and production worker; read-only COM5 test."""
import sys,json,time,traceback,ctypes as C
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[3]))
from FD_python.native import Native
from FD_python.win32ui import *
from FD_python import protocol
r={'kind':'own hidden control integration, no desktop automation','port':'COM5','baud':1000000,'writes':[],'errors':[]}
original_write=protocol.Bus.write_raw
def trace(self,data):
    r['writes'].append({'time':time.perf_counter(),'hex':bytes(data).hex()})
    return original_write(self,data)
protocol.Bus.write_raw=trace
app=Native(False);app.info=lambda *args:r['errors'].append(str(args))
def wait_idle(limit=45):
    end=time.monotonic()+limit
    while app.busy and time.monotonic()<end:
        gui.PumpWaitingMessages();time.sleep(.001)
    gui.PumpWaitingMessages()
    assert not app.busy,'UI stayed busy'
try:
    app.create(False)
    text(app.main,1174,'COM5');si(app.main,1173,0x14e,0)
    r['control_settings']={str(i):get(app.main,i) for i in [1174,1173,1177,1298]}
    send(app.main,con.WM_COMMAND,1175,item(app.main,1175));wait_idle()
    r['connected']=app.connected
    assert app.connected,r['errors']
    start=time.monotonic();send(app.main,con.WM_COMMAND,1176,item(app.main,1176));wait_idle()
    r['scan_seconds']=time.monotonic()-start
    r['devices']=[{'id':d.id,'name':d.name} for d in app.devices]
    r['native_list_count']=si(app.main,1172,0x1004)
    r['native_cells']=[]
    for col in [0,1]:
        buffer=C.create_unicode_buffer(256)
        entry=LVITEM(col=col,text=C.cast(buffer,W.LPWSTR),textMax=256)
        send(item(app.main,1172),0x1073,0,C.addressof(entry))
        r['native_cells'].append(buffer.value)
    r['status']=get(app.main,1178)
    r['success']=any(d.id==9 for d in app.devices) and r['native_list_count']>=1 and r['native_cells']==['9','SCS215'] and not r['errors'] and not app.callback_errors
except Exception:
    r['success']=False;r['traceback']=traceback.format_exc()
finally:
    app.worker.cancel.set();app.busy=False
    if app.main:
        app.close();app.worker.finished.wait(5);app.drain()
    r['callback_errors']=app.callback_errors
    Path(sys.argv[1]).write_text(json.dumps(r,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({k:v for k,v in r.items() if k!='writes'},ensure_ascii=False))
sys.exit(0 if r.get('success') else 1)
