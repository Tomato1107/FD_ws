"""Own hidden Win32 controls: count mutations, never open a serial port."""
from collections import Counter
from types import SimpleNamespace
from unittest.mock import patch
import ctypes as C
import win32gui as gui
import win32con as con
from FD_python.native import Native
from FD_python.win32ui import *
from FD_python.device import Feedback,resolve
from FD_python.catalog import Catalog
from FD_python.protocol import Protocol
from FD_python.tests.test_native import IdleWorker

MUTATIONS={con.WM_SETTEXT,con.WM_ENABLE,0xf1,0x405,0x407,0x408,0x1074,0x1009,0x104d}

def instrument(app):
    counts=Counter();saved=[]
    for parent in [app.main,*app.pages]:
        child=gui.GetWindow(parent,con.GW_CHILD)
        while child:
            original=[None]
            def proc(h,m,w,l,old=original):
                if m in MUTATIONS: counts[m]+=1
                return gui.CallWindowProc(old[0],h,m,w,l)
            previous=gui.SetWindowLong(child,con.GWL_WNDPROC,proc);original[0]=previous
            saved.append((child,previous,proc));child=gui.GetWindow(child,con.GW_HWNDNEXT)
    return counts,saved

def cleanup(app,saved):
    # Keep callback references alive through WM_NCDESTROY.
    app.busy=False;app.close();app.drain()

def test_all_pages_unchanged_timer_states_do_not_mutate_controls():
    for english in [False,True]:
        app=Native(english,IdleWorker());app.info=lambda *args:app.callback_errors.append(str(args));app.create(False)
        counts,saved=instrument(app)
        try:
            for page in [0,1,2]:
                app.switch_page(page)
                for state in ['idle','connected','searching','moving','sweep','step','testing','uploading']:
                    app.connected=state!='idle';app.busy=state in ['searching','moving','uploading']
                    app.selected=resolve(9,[0,5,1,5,35],Catalog.embedded(Protocol.SC,english)) if state!='idle' else None
                    app.searching=state=='searching';app.moving=state=='moving';app.uploading=state=='uploading'
                    app.sequence=(state=='sweep') if state in ['sweep','step'] else None;app.testing=state=='testing'
                    app.update_enabled();counts.clear()
                    with patch.object(app,'invalidate_plot') as plot,patch.object(app,'invalidate_progress') as progress:
                        for _ in range(100):send(app.main,con.WM_TIMER,1)
                        assert not counts,(english,page,state,counts)
                        plot.assert_not_called();progress.assert_not_called()
            assert not app.callback_errors
        finally:cleanup(app,saved)

def test_same_feedback_keeps_history_without_rewriting_text():
    app=Native(False,IdleWorker());app.create(False);counts,saved=instrument(app)
    try:
        f=Feedback([100,100,0,0,0,23,5.2,0],0,0,None)
        app.feedback(f);counts.clear();before=len(app.samples)
        with patch.object(app,'invalidate_plot') as plot:
            for _ in range(10):app.feedback(f)
            assert plot.call_count==10 # Each sample is a new point in time.
        assert len(app.samples)==before+10
        assert not counts,counts
        f.values[0]=101;app.feedback(f)
        assert counts[con.WM_SETTEXT]==1
        assert get(app.pages[0],1168)=='101'
    finally:cleanup(app,saved)

def test_parameter_cells_progress_and_external_changes():
    app=Native(False,IdleWorker());app.create(False);counts,saved=instrument(app)
    try:
        p=app.pages[1];table=item(p,1276)
        row(table,0,['42','目标位置','278','SRAM','读写'])
        app.selected=SimpleNamespace(profile=SimpleNamespace(registers=[SimpleNamespace(address=42)],register=lambda _:None))
        app.values={42:278};counts.clear()
        for _ in range(100):app.update_parameter_values()
        assert not counts,counts
        app.values[42]=279;app.update_parameter_values();assert counts[0x1074]==1
        app.values[42]=279123;app.update_parameter_values()
        app.values[42]=279;app.update_parameter_values();assert counts[0x1074]==3
        app.selected=None;app.connected=True;app.update_enabled();counts.clear()
        gui.SetWindowText(item(app.main,1175),'external');counts.clear();app.update_enabled()
        assert get(app.main,1175)=='关闭' and counts[con.WM_SETTEXT]==1
        counts.clear();enabled(p,1278,True);enabled(p,1278,True);enabled(p,1278,False)
        assert counts[con.WM_ENABLE]==2
        app.worker.events.put(('progress',20,100))
        with patch.object(app,'invalidate_progress') as progress:
            app.drain();assert progress.call_count==1
            for _ in range(100):app.worker.events.put(('progress',20,100))
            app.drain();assert progress.call_count==1
            app.worker.events.put(('progress',21,100));app.drain();assert progress.call_count==2
    finally:cleanup(app,saved)


def test_discovery_appends_rows_without_clearing_previous_ids():
    app=Native(False,IdleWorker());app.create(False);counts,saved=instrument(app)
    try:
        first=resolve(9,[0,5,1,5,35],Catalog.embedded(Protocol.SC,False))
        second=resolve(10,[0,5,1,5,35],Catalog.embedded(Protocol.SC,False))
        for d in [first,second]:app.worker.events.put(('found',Protocol.SC,d))
        app.drain()
        assert si(app.main,1172,0x1004)==2
        assert counts[0x1009]==0 and counts[0x104d]==2
        counts.clear();app.worker.events.put(('found',Protocol.SC,first));app.drain()
        assert si(app.main,1172,0x1004)==2
        assert counts[0x1009]==0 and counts[0x104d]==0
    finally:cleanup(app,saved)


def test_search_progress_selection_and_done_match_original():
    for english in [False,True]:
        worker=IdleWorker();worker.scan_selection=None
        worker.request_scan_selection=lambda ident:setattr(worker,'scan_selection',ident)
        app=Native(english,worker);app.create(False);counts,saved=instrument(app)
        try:
            assert get(app.main,1178)==''
            app.connected=True;app.command(app.main,1176,0)
            assert app.searching and app.busy and gui.IsWindowEnabled(item(app.main,1172))
            assert get(app.main,1176)==('Stop' if english else '停止')
            for actual,count in [(253,0),(0,1),(252,253)]:
                worker.events.put(('scan_progress',actual));app.drain()
                assert get(app.main,1178)==(f'Ping ID:{count} Servo...' if english else f'正在查找 ID:{count} ...')
            first=resolve(9,[0,5,1,5,35],Catalog.embedded(Protocol.SC,english))
            worker.events.put(('found',Protocol.SC,first));app.drain()
            assert app.selected is None
            counts.clear()
            n=NMLISTVIEW();n.hdr=NMHDR(item(app.main,1172),1172,(-2)&0xffffffff);n.row=0
            send(app.main,con.WM_NOTIFY,1172,C.addressof(n))
            assert worker.scan_selection==9
            assert get(app.main,1178)==('Select ID:9' if english else '选中ID:9')
            worker.events.put(('device',Protocol.SC,first));app.drain()
            # Only the parameter table can rebuild; the ID list keeps its row.
            assert si(app.main,1172,0x1004)==1
            worker.events.put(('done',True,'Stop' if english else '停止'));app.drain()
            assert get(app.main,1178)==('Stop' if english else '停止')
            assert get(app.main,1176)==('Search' if english else '搜索')
            assert not app.busy and not app.searching
            # Re-clicking the selected row follows NM_CLICK, even without a state transition.
            send(app.main,con.WM_NOTIFY,1172,C.addressof(n))
            assert worker.commands[-1]==('select',9)
            assert get(app.main,1178)==('Select ID:9' if english else '选中ID:9')
            assert not app.callback_errors
        finally:cleanup(app,saved)


def test_last_scan_click_is_not_lost_before_done():
    worker=IdleWorker();worker.request_scan_selection=lambda ident:None
    app=Native(False,worker);app.create(False)
    try:
        app.connected=True;app.searching=True;app.busy=True
        d=resolve(9,[0,5,1,5,35],Catalog.embedded(Protocol.SC,False))
        worker.events.put(('found',Protocol.SC,d));app.drain()
        app.select_device_row(0)
        worker.events.put(('done',True,'停止'));app.drain()
        assert worker.commands[-1]==('select',9) and app.busy
        assert app.pending_scan_selection is None
    finally:cleanup(app,[])
