"""Mouse/keyboard checks on isolated Xvfb :98; never opens a physical UART."""
import os,sys,json,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'ubuntu/FD_ubuntu/verification/parameter-edit'))
from ui_driver import click,run,shot,field,key
BASE=Path(os.environ['FD_ALIGN_BASE']);peer=BASE/'peer-final'
def controls(**data):(peer/'controls.json').write_text(json.dumps(data));time.sleep(.15)
def state():return json.loads((peer/'state.json').read_text())
def torque(value,ident=1):assert state()[str(ident)]['torque']==value,(ident,state()[str(ident)]['torque'])
run('windowfocus',run('search','--name','FD').splitlines()[-1])
shot('01-zh-start');click(178,214);click(177,300);time.sleep(1);click(105,419);time.sleep(.6);shot('02-zh-selected')
click(620,462);time.sleep(.4);torque(1);shot('03-zh-torque-verified')
controls(ignore_torque_ids=[1]);click(620,462);time.sleep(.4);torque(1);shot('04-zh-mismatch-retains-observation')
# Error details reduce content height; use coordinates from rendered error layout.
controls();click(620,434);time.sleep(.4);torque(0)
click(502,462);click(620,462);time.sleep(.4);torque(0);shot('05-zh-deferred-still-disabled')
click(675,558);time.sleep(.4);torque(1);shot('06-zh-action-enabled')
click(49,418);click(49,447);click(400,462);click(620,462);time.sleep(.4);torque(0);torque(0,2)
controls(ignore_torque_ids=[2]);click(620,462);time.sleep(.4);torque(1);torque(0,2);shot('07-zh-sync-second-target-failed')
controls(drop_write_addresses=[40]);click(297,434);click(620,434);time.sleep(.4);torque(0);shot('08-zh-lost-ack-observed-disabled')
controls(drop_torque_reads=True);click(620,434);time.sleep(.6);torque(1);shot('09-zh-read-timeout-unknown')
controls();time.sleep(.6);controls(silent=True);time.sleep(.4);shot('10-zh-feedback-lost-unknown')
controls();click(105,396);time.sleep(.6)
controls(positions=[4090,4095,0,5]);time.sleep(3);shot('11-zh-wrap-gaps');controls()
click(445,40);time.sleep(.5);shot('12-zh-parameters')
print('Chinese torque states and fault injection completed; inspect screenshots for visual acceptance.')
