#!/usr/bin/env python3
"""Operate the installed application through X11 input, and retain rendered evidence."""
import argparse, json, os, subprocess, time
from pathlib import Path

os.environ['DISPLAY']=':0'
os.environ['XAUTHORITY']='/run/user/1000/gdm/Xauthority'
os.environ['XDG_RUNTIME_DIR']='/run/user/1000'
os.environ['DBUS_SESSION_BUS_ADDRESS']='unix:path=/run/user/1000/bus'
def run(*args):
    return subprocess.check_output([str(a) for a in args],stderr=subprocess.STDOUT,text=True).strip()
def window():
    return run('xdotool','search','--onlyvisible','--class','^fd-ubuntu$').splitlines()[-1]
def shot(name,root=False):
    folder=Path('/home/fdtest/evidence');folder.mkdir(exist_ok=True)
    path=folder/(name+'.png')
    run('import','-window','root' if root else window(),path)
    result=run('tesseract',path,'stdout','-l','eng+chi_sim','--psm','3')
    (folder/(name+'.txt')).write_text(result)
    print(result)
def action(a):
    op=a[0]
    if op=='activate':
        run('xdotool','windowactivate','--sync',window())
    elif op=='click':
        run('xdotool','mousemove','--window',window(),a[1],a[2])
        time.sleep(.3)
        run('xdotool','click','1')
    elif op=='field':
        run('xdotool','mousemove','--window',window(),a[1],a[2])
        time.sleep(.3)
        run('xdotool','click','--repeat','2','--delay','100','1')
        run('xdotool','key','--clearmodifiers','ctrl+a')
        run('xdotool','type','--clearmodifiers','--delay','25',a[3])
        run('xdotool','key','Return')
    elif op=='type': run('xdotool','type','--clearmodifiers','--delay','25',a[1])
    elif op=='paste':
        code="import gi,sys;gi.require_version('Gtk','3.0');from gi.repository import Gtk,Gdk,GLib;c=Gtk.Clipboard.get(Gdk.SELECTION_CLIPBOARD);c.set_text(sys.argv[1],-1);GLib.timeout_add_seconds(8,Gtk.main_quit);Gtk.main()"
        subprocess.Popen(['python3','-c',code,a[1]],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        time.sleep(.4)
        run('xdotool','key','--clearmodifiers','ctrl+v')
    elif op=='key': run('xdotool','key','--clearmodifiers',*a[1:])
    elif op=='sleep': time.sleep(a[1])
    elif op=='shot': shot(a[1],len(a)>2 and a[2])
    elif op=='controls':
        temp=Path('/home/fdtest/peer/controls.tmp');temp.write_text(json.dumps(a[1]));temp.replace(temp.with_name('controls.json'))
    elif op=='resize': run('xdotool','windowsize',window(),a[1],a[2])
    elif op=='mark':
        path=Path('/home/fdtest/ui-marks.json')
        marks=json.loads(path.read_text()) if path.exists() else {}
        marks[a[1]]=len(Path('/home/fdtest/peer/wire.jsonl').read_text().splitlines())
        path.write_text(json.dumps(marks))
    elif op=='assert_write':
        marks=json.loads(Path('/home/fdtest/ui-marks.json').read_text())
        events=[json.loads(s) for s in Path('/home/fdtest/peer/wire.jsonl').read_text().splitlines()[marks[a[1]]:]]
        found=[e for e in events if e['kind']=='write' and all(e.get(k)==v for k,v in a[2].items())]
        assert found, ('Missing actual wire write',a)
        print('PASS actual wire write',a[2],flush=True)
    elif op=='assert_no_write':
        marks=json.loads(Path('/home/fdtest/ui-marks.json').read_text())
        events=[json.loads(s) for s in Path('/home/fdtest/peer/wire.jsonl').read_text().splitlines()[marks[a[1]]:]]
        assert not any(e['kind']=='write' for e in events),('Unexpected write',a)
        print('PASS no write',a[1],flush=True)
    elif op=='assert_kind':
        marks=json.loads(Path('/home/fdtest/ui-marks.json').read_text())
        events=[json.loads(s) for s in Path('/home/fdtest/peer/wire.jsonl').read_text().splitlines()[marks[a[1]]:]]
        found=[e for e in events if e['kind']==a[2]]
        assert found,('Missing fresh wire event',a)
        print('PASS fresh wire events',a[2],len(found),flush=True)
    elif op=='assert_no_more_kind':
        count=lambda:sum(json.loads(s)['kind']==a[1] for s in Path('/home/fdtest/peer/wire.jsonl').read_text().splitlines())
        before=count();time.sleep(a[2]);assert count()==before,a
        print('PASS stopped wire operation',a[1],flush=True)
    elif op=='assert_state':
        state=json.loads(Path('/home/fdtest/peer/state.json').read_text())
        assert state[str(a[1])][a[2]]==a[3],(a,state[str(a[1])][a[2]])
        print('PASS peer state',a[1:],flush=True)
    elif op=='assert_csv':
        path=Path(a[1]); rows=path.read_text(encoding='gbk').splitlines()
        assert len(rows)>2 and all(len(row.split(','))==10 and row.endswith(',END') for row in rows[1:]),rows[:3]
        assert any('120,0,END' in row for row in rows[1:]),rows[:3]
        (Path('/home/fdtest/evidence')/a[2]).write_bytes(path.read_bytes())
        print('PASS actual CSV',len(rows)-1,'rows',flush=True)
    elif op=='assert_empty':
        assert Path(a[1]).stat().st_size==0,a
        print('PASS actual empty file',a[1],flush=True)
    elif op=='assert_csv_timing':
        rows=Path(a[1]).read_text(encoding='gbk').splitlines()[1:]
        assert a[2]<=len(rows)<=a[3],('Unexpected fresh CSV rows',len(rows),a)
        (Path('/home/fdtest/evidence')/a[4]).write_bytes(Path(a[1]).read_bytes())
        print('PASS fresh timed CSV',len(rows),'rows',flush=True)
    elif op=='assert_no_csv_growth':
        before=Path(a[1]).read_bytes();time.sleep(a[2]);assert Path(a[1]).read_bytes()==before,a
        print('PASS no CSV growth after duration',a[2],flush=True)
    elif op=='assert_file_unchanged':
        assert Path(a[1]).read_bytes()==Path(a[2]).read_bytes(),a
        print('PASS file unchanged',a[1],flush=True)
    elif op=='assert_firmware':
        expected=Path(a[1]).read_bytes(); actual=Path('/home/fdtest/peer/firmware-received.bin').read_bytes()
        assert actual[:len(expected)]==expected and len(actual)==((len(expected)+63)//64)*64
        print('PASS actual firmware bytes',len(expected),flush=True)
    elif op=='assert_text':
        contents=(Path('/home/fdtest/evidence')/(a[1]+'.txt')).read_text()
        assert a[2].casefold() in contents.casefold(),('Missing rendered OCR text',a)
        print('PASS rendered text',a[2],flush=True)
    elif op=='assert_dialog':
        active=run('xdotool','getactivewindow')
        title=run('xdotool','getwindowname',active)
        assert a[1] in title,(a,title)
        parent=run('xprop','-id',active,'WM_TRANSIENT_FOR')
        assert hex(int(window())).lower() in parent.lower(),(a,parent,window())
        print('PASS focused parented file dialog',title,parent,flush=True)
    elif op=='scroll': run('xdotool','mousemove','--window',window(),a[1],a[2],'click','--repeat',a[3],a[4])
    else: raise ValueError(op)
    time.sleep(.25)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('actions');args=p.parse_args()
    actions=json.loads(Path(args.actions).read_text())
    for a in actions:
        print('ACTION',json.dumps(a,ensure_ascii=False),flush=True);action(a)
