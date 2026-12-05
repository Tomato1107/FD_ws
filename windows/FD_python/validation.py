"""Packaged executable smoke test; creates own hidden controls, never opens UART."""
import ctypes as C
import hashlib
import json
from pathlib import Path
import time
import win32gui as gui
import win32con as con
from .native import Native
from .win32ui import *

def smoke(output):
    result={'kind':'packaged hidden Win32 control self-test','hardware_verified':False,'screenshots_observed':False,'languages':[]}
    for english in [False,True]:
        app=Native(english); app.info=lambda *args:app.callback_errors.append(str(args))
        try:
            app.create(False)
            controls=[]
            for resource,hwnd in zip([130,131,103,129],[app.main,*app.pages]):
                child=gui.GetWindow(hwnd,con.GW_CHILD); count=0
                while child:
                    count+=1; child=gui.GetWindow(child,con.GW_HWNDNEXT)
                controls.append(count)
            assert controls==[17,72,10,10],controls
            assert get(app.main,1173)=='115200'
            assert get(app.main,1298)=='25'
            assert si(app.pages[0],1261,0x401)==8
            assert si(app.pages[0],1261,0x402)==64
            for page in [1,2,0]:
                si(app.main,1010,0x130c,page)
                hdr=NMHDR(item(app.main,1010),1010,(-551)&0xffffffff)
                send(app.main,con.WM_NOTIFY,1010,C.addressof(hdr))
                assert app.tab==page
            send(app.main,con.WM_TIMER,1)
            assert not app.callback_errors,app.callback_errors
            result['languages'].append({'english':english,'controls':sum(controls),'client':list(gui.GetClientRect(app.main)),'title':gui.GetWindowText(app.main)})
        finally:
            app.busy=False
            if app.main and gui.IsWindow(app.main):
                app.close()
                assert app.worker.finished.wait(3),'Worker failed to stop'
                app.drain()
                assert not gui.IsWindow(app.main),'Window remained after shutdown'
    from .file_dialog import inspect_settings, parameter_settings, firmware_settings
    from .protocol import Protocol
    from . import action_messages
    result['file_dialog_com']=[inspect_settings(save,parameter_settings(protocol)) for protocol in Protocol for save in [False,True]]
    result['file_dialog_com'].append(inspect_settings(False,firmware_settings()))
    assert all(x=={'options':0x4a,'filter_index':1} for x in result['file_dialog_com'])
    assert action_messages.message('backup_success',True)==('Parameter backup successful','Parameter backup',48)
    result['success']=True
    Path(output).write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
    return result


def scan_check(port,baud,output,english=False):
    """Explicit read-only hardware diagnostic through the shipped native handlers."""
    import traceback
    from .native import RATES
    if baud not in RATES: raise ValueError('Unsupported baud rate')
    result={'kind':'packaged own hidden controls + real serial scan','port':port,'baud':baud,
            'parity':'NONE','timeout_ms':25,'desktop_verified':False,'errors':[]}
    # Reserve the report before opening hardware; never overwrite an earlier capture.
    with Path(output).open('x',encoding='utf-8') as report:
        app=Native(english); app.info=lambda *args:result['errors'].append(str(args))
        def wait_idle():
            until=time.monotonic()+60
            while app.busy and time.monotonic()<until:
                gui.PumpWaitingMessages(); time.sleep(.001)
            gui.PumpWaitingMessages()
            if app.busy: raise TimeoutError('Scan UI stayed busy for 60 seconds')
            if result['errors'] or app.callback_errors: raise RuntimeError('Native callback failed')
        try:
            app.create(False)
            result['default_port']=get(app.main,1174)
            if port.upper()=='AUTO':
                port=result['default_port']
                if not port: raise RuntimeError('No automatic serial port selection')
            else: text(app.main,1174,port)
            result['port']=port
            si(app.main,1173,0x14e,RATES.index(baud))
            result['control_settings']={str(i):get(app.main,i) for i in [1174,1173,1177,1298]}
            send(app.main,con.WM_COMMAND,1175,item(app.main,1175));wait_idle()
            if not app.connected: raise RuntimeError('Serial port did not open')
            started=time.monotonic()
            send(app.main,con.WM_COMMAND,1176,item(app.main,1176))
            result['search_list_enabled']=bool(gui.IsWindowEnabled(item(app.main,1172)))
            wait_idle()
            result['scan_seconds']=time.monotonic()-started
            result['devices']=[{'id':d.id,'name':d.name} for d in app.devices]
            result['native_rows']=[]
            for index in range(si(app.main,1172,0x1004)):
                cells=[]
                for col in [0,1]:
                    buffer=C.create_unicode_buffer(256)
                    entry=LVITEM(col=col,text=C.cast(buffer,W.LPWSTR),textMax=256)
                    send(item(app.main,1172),0x1073,index,C.addressof(entry))
                    cells.append(buffer.value)
                result['native_rows'].append(cells)
            expected=[[str(d.id),d.name] for d in app.devices]
            if result['native_rows']!=expected: raise AssertionError('Device list does not display search results')
            result['status']=get(app.main,1178)
            assert result['status']==('Stop' if english else '停止')
            assert result['search_list_enabled']
            assert app.selected is None, 'Search must not auto-select the first ID'
            result['search_button']=get(app.main,1176)
            if app.devices:
                app.select_device_row(0);wait_idle()
                result['selected_status']=get(app.main,1178)
                result['selected_id']=app.selected.id if app.selected else None
                assert result['selected_id']==app.devices[0].id
            result['success']=True
        except Exception:
            result['success']=False;result['traceback']=traceback.format_exc()
        finally:
            app.worker.cancel.set();app.busy=False
            if app.main and gui.IsWindow(app.main):
                app.close()
            else: app.worker.shutdown.set()
            result['worker_stopped']=app.worker.finished.wait(5)
            if app.main and gui.IsWindow(app.main): app.drain()
            result['callback_errors']=app.callback_errors
            result['success']=result.get('success',False) and result['worker_stopped'] and not app.callback_errors
            json.dump(result,report,ensure_ascii=False,indent=2)
        if not result['success']: raise RuntimeError('Scan check failed; see '+str(output))
