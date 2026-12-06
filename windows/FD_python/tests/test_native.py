"""Real Win32 control instantiation. Not a desktop or hardware acceptance test."""
import ctypes as C
import json
from pathlib import Path
from queue import Queue
from threading import Event
from types import SimpleNamespace
import time
import win32gui as gui
import win32con as con
from FD_python.native import Native, status_text, CURVES
from FD_python.win32ui import *
from FD_python import graphics

class IdleWorker:
    def __init__(self):
        self.events=Queue(); self.cancel=Event(); self.shutdown=Event(); self.finished=Event(); self.commands=[]
    def post(self,name,*args):
        self.commands.append((name,*args))
        if name=='shutdown': self.finished.set()

def test_status_and_progress():
    assert status_text(0x2f,False)=='过压/欠压 过热 过流 过载 传感器出错'
    assert status_text(12,True,True)=='Heat\r\nCurrent\r\n'
    assert graphics.progress(300,29,100)==(87,'28%')
    assert graphics.clip(100,100,(-100,-100),(200,200))==((0,0),(99,99))
    assert graphics.clip(100,100,(1,float('nan')),(20,30)) is None

def test_original_resources_and_both_languages():
    root=Path(__file__).resolve().parents[2]
    resources=json.loads((root/'FD_rust/evidence/ui-resources.json').read_text(encoding='utf-8'))
    observations=[]
    for en in [False,True]:
        worker=IdleWorker(); app=Native(en,worker); app.info=lambda *args: app.callback_errors.append(str(args))
        app.create(False)
        try:
            count=0
            for rid,h in zip([130,131,103,129],[app.main,*app.pages]):
                record=next(r for r in resources['dialogs'] if r['id']==rid and r['language']==(1033 if en else 2052))
                raw=(root/f'FD_python/assets/dialog_{rid}_{1033 if en else 2052}.bin').read_bytes()
                import hashlib
                assert hashlib.sha256(raw).hexdigest()==record['sha256']
                child=gui.GetWindow(h,con.GW_CHILD); actual=0
                while child:
                    actual+=1; child=gui.GetWindow(child,con.GW_HWNDNEXT)
                assert actual==record['control_count']
                count+=actual
                for c in record['controls']:
                    if c['id']==0xffffffff: continue
                    control=item(h,c['id']); assert control
                    disabled=(rid,c['id']) in [(131,1225),(103,1277),(103,1278),(129,1123)]
                    assert (not gui.IsWindowEnabled(control))==disabled,(rid,c['id'])
            assert count==109
            assert get(app.main,1173)=='115200'
            assert get(app.main,1298)=='25'
            assert get(app.pages[0],1259)=='2047'
            assert si(app.pages[0],1261,0x401)==8
            assert si(app.pages[0],1261,0x402)==64
            assert si(app.pages[0],1262,0x402)==2000
            assert send(si(app.pages[1],1276,0x101f),0x1200)==5
            for tab in [1,2,0]:
                si(app.main,1010,0x130c,tab)
                hdr=NMHDR(item(app.main,1010),1010,(-551)&0xffffffff)
                send(app.main,con.WM_NOTIFY,1010,C.addressof(hdr))
                assert app.tab==tab
                for i,h in enumerate(app.pages): assert bool(gui.GetWindowLong(h,con.GWL_STYLE)&con.WS_VISIBLE)==(i==tab)
            si(app.pages[0],1242,0xf5)
            assert checked(app.pages[0],1242)
            text(app.pages[0],1288,125)
            app.connected=True; app.selected=SimpleNamespace(); app.busy=True; app.moving=True
            for v in [123,456]:
                si(app.pages[0],1105,0x405,1,v)
                send(app.pages[0],con.WM_HSCROLL,5,item(app.pages[0],1105))
            assert app.pending_motion.position==456
            app.clear_device(); app.busy=False; app.connected=False
            assert app.pending_motion is None
            assert not app.callback_errors,app.callback_errors
            wr=gui.GetWindowRect(app.main); cr=gui.GetClientRect(app.main)
            observations.append({'english':en,'controls':count,'window':[wr[2]-wr[0],wr[3]-wr[1]],'client':list(cr),'evidence':'Real hidden Win32 controls; no screenshot or hardware acceptance'})
        finally:
            app.busy=False; app.close(); app.drain()
            assert not gui.IsWindow(app.main)
    (root/'FD_python/evidence/native-dialog-check.json').write_text(json.dumps(observations,ensure_ascii=False,indent=2),encoding='utf-8')

def test_actual_gdi_drawing_and_cleanup():
    dc=gui.GetDC(0)
    mem=gui.CreateCompatibleDC(dc); bitmap=gui.CreateCompatibleBitmap(dc,600,300); old=gui.SelectObject(mem,bitmap)
    try:
        graphics.draw_plot(mem,(0,0,600,300),[[1000,2000,2100,1900,2200,2000,2100,2400]]*30,[True]*8,0,8,100,-120,1)
        graphics.draw_progress(mem,(0,0,300,30),50,100)
        assert gui.GetPixel(mem,0,0)==gui.GetSysColor(13)
        assert gui.GetPixel(mem,299,29)==gui.GetSysColor(5)
    finally:
        gui.SelectObject(mem,old); gui.DeleteObject(bitmap); gui.DeleteDC(mem); gui.ReleaseDC(0,dc)


def test_ui_async_events_latest_motion_and_shutdown():
    from FD_python.catalog import Catalog
    from FD_python.device import Device, Motion
    from FD_python.protocol import Protocol
    worker=IdleWorker(); app=Native(False,worker); notices=[]
    app.info=lambda *args:notices.append(args); app.online_info=lambda *args:notices.append(('online',*args))
    app.create(False)
    try:
        cat=Catalog.embedded(Protocol.SC,False)
        device=Device(1,[3,0,0,9,3],0,'STS3215',cat.profile_for_endian(3,0,0),cat.debug_profile_for_endian(3,0,0))
        worker.events.put(('opened',)); worker.events.put(('device',Protocol.SC,device)); worker.events.put(('done',True,''))
        send(app.main,con.WM_TIMER,1)
        assert app.connected and app.selected.id==1
        assert si(app.main,1172,0x102c,0,2)==2
        worker.commands.clear()
        app.queue('move',Motion(10,0,0,0),app.mode,[])
        app.pending_motion=Motion(456,0,0,0)
        worker.events.put(('done',True,'')); send(app.main,con.WM_TIMER,1)
        assert worker.commands[-1][0]=='move' and worker.commands[-1][1].position==456
        app.busy=False; app.moving=False
        worker.events.put(('parameter_status',None)); send(app.main,con.WM_TIMER,1)
        assert get(app.pages[1],1031)=='通信超时'
        worker.events.put(('parameter_status',12)); send(app.main,con.WM_TIMER,1)
        assert get(app.pages[1],1031)=='过热\r\n过流\r\n'
        app.queue('online_firmware','')
        worker.events.put(('firmware_message','服务器无返回!'))
        worker.events.put(('done',False,'服务器无返回!')); send(app.main,con.WM_TIMER,1)
        assert app.firmware is None and get(app.pages[2],1266)=='服务器无返回!'
        assert notices[-1]==('online','服务器无返回!',True)
        assert not app.callback_errors
    finally:
        app.busy=False; app.close(); app.drain()

def test_real_worker_shutdown_releases_window():
    from FD_python.worker import Worker
    app=Native(True); app.info=lambda *args:app.callback_errors.append(str(args)); app.create(False)
    send(app.main,con.WM_CLOSE)
    assert app.closing
    assert app.worker.finished.wait(2)
    send(app.main,con.WM_TIMER,1)
    assert not gui.IsWindow(app.main)
    assert not app.callback_errors


def test_review_regressions(tmp_path,monkeypatch):
    from FD_python import native as n
    from FD_python.formats import FirmwareImage
    from FD_python.firmware import FirmwareMode
    from FD_python.catalog import Catalog
    from FD_python.device import Device
    from FD_python.protocol import Protocol
    (tmp_path/'record.txt').mkdir()
    monkeypatch.chdir(tmp_path)
    worker=IdleWorker(); app=Native(True,worker); app.info=lambda *args:app.callback_errors.append(str(args))
    app.create(False)
    try:
        cat=Catalog.embedded(Protocol.SC,True)
        app.connected=True
        app.selected=Device(1,[3,0,0,9,3],0,'STS3215',cat.profile_for_endian(3,0,0),cat.debug_profile_for_endian(3,0,0))
        app.firmware=FirmwareImage(b'old',FirmwareMode.BUS,True,0); app.firmware_name='old.bin'
        bad=tmp_path/'bad.hex'; bad.write_text('invalid')
        monkeypatch.setattr(n,'file_dialog',lambda *a:bad)
        import pytest
        with pytest.raises(ValueError): app.command(app.pages[2],1122,0)
        assert app.firmware is None and not gui.IsWindowEnabled(item(app.pages[2],1123))
        app.testing=True; app.busy=True; app.update_enabled(); worker.commands.clear()
        app.command(app.pages[2],1260,0)
        assert worker.cancel.is_set() and worker.commands==[]
        assert not app.testing
        app.busy=False; text(app.pages[0],1259,'1234')
        app.command(app.pages[0],1260,0)
        assert si(app.pages[0],1105,0x400)==1234
        assert worker.commands[-1][0]=='move'
        assert not app.callback_errors
    finally:
        app.busy=False; app.close(); app.drain()


def test_full_queue_preserves_visible_page_and_activity(monkeypatch):
    from queue import Full
    worker=IdleWorker(); app=Native(True,worker); app.info=lambda *args:None; app.create(False)
    try:
        app.sequence=True
        monkeypatch.setattr(worker,'post',lambda *args:(_ for _ in ()).throw(Full()))
        si(app.main,1010,0x130c,1)
        hdr=NMHDR(item(app.main,1010),1010,(-551)&0xffffffff)
        send(app.main,con.WM_NOTIFY,1010,C.addressof(hdr))
        assert app.tab==0 and app.sequence is True
        assert si(app.main,1010,0x130b)==0
        assert gui.GetWindowLong(app.pages[0],con.GWL_STYLE)&con.WS_VISIBLE
        assert not gui.GetWindowLong(app.pages[1],con.GWL_STYLE)&con.WS_VISIBLE
    finally:
        monkeypatch.undo(); app.busy=False; app.close(); app.drain()


def test_completion_message_drains_pending_motion_without_timer_or_windows():
    from unittest.mock import patch
    from FD_python.native import WORKER_READY
    from FD_python.device import Motion
    worker=IdleWorker(); app=Native(True,worker)
    app.ready=True; app.main=1; app.pages=[2,3,4]
    app.connected=True; app.selected=SimpleNamespace(); app.busy=True; app.moving=True
    app.pending_motion=Motion(456,0,0,0)
    app.sync_ids=lambda: []
    worker.events.put(('done',True,''))
    with patch.object(app,'update_enabled'), patch('FD_python.native.text'):
        assert app.dialog_proc(app.main,WORKER_READY,0,0)==1
    assert len(worker.commands)==1
    assert worker.commands[0][0]=='move' and worker.commands[0][1].position==456
    assert app.pending_motion is None and app.busy and app.moving
    assert not app.dispatching and not app.callback_errors
    # A posted completion arriving inside a modal callback must not reenter drain.
    app.dispatching=True
    with patch.object(app,'drain') as drain:
        assert app.dialog_proc(app.main,WORKER_READY,0,0)==0
        drain.assert_not_called()


def test_scan_check_cli_dispatches_without_starting_gui(monkeypatch):
    from FD_python import native,validation
    calls=[]
    monkeypatch.setattr(native.sys,'argv',['FD_python.exe','--scan-check','COM5','1000000','report.json'])
    monkeypatch.setattr(validation,'scan_check',lambda *args:calls.append(args))
    monkeypatch.setattr(native.Native,'run',lambda *args:(_ for _ in ()).throw(AssertionError('GUI must not start')))
    native.run()
    assert calls==[('COM5',1000000,'report.json',False)]

def test_torque_checkbox_waits_for_readback_and_clears_with_device():
    worker=IdleWorker();app=Native(False,worker);app.info=lambda *args:None;app.create(False)
    try:
        page=app.pages[0]
        assert si(page,1169,0xf0)==2
        worker.events.put(('torque_state',True));app.drain()
        si(page,1169,0xf1,2)
        app.command(page,1169,0)
        assert worker.commands[-1][0:2]==('torque',False)
        assert si(page,1169,0xf0)==1
        worker.events.put(('torque_state',None));app.drain()
        assert si(page,1169,0xf0)==2
        worker.events.put(('torque_state',False));app.drain()
        assert si(page,1169,0xf0)==0
        app.clear_device()
        assert si(page,1169,0xf0)==2 and not app.samples
    finally:
        app.busy=False;app.close();app.drain()
