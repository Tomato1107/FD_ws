import os,sys,subprocess,time,json
from pathlib import Path
os.environ['DISPLAY']=os.environ.get('FD_TEST_DISPLAY',':98')
os.environ['GDK_BACKEND']='x11'
os.environ.pop('WAYLAND_DISPLAY',None)
os.environ['LD_LIBRARY_PATH']='/home/tomato/.local/share/fd-ubuntu-build/sysroot/usr/lib/x86_64-linux-gnu'
TOOL='/home/tomato/.local/share/fd-ubuntu-build/sysroot/usr/bin/xdotool'
BASE=Path(os.environ.get('FD_TEST_OUTPUT','/home/tomato/.cache/fd-ubuntu-build/validation-20261206'))
def run(*a):return subprocess.check_output([TOOL,*map(str,a)],text=True).strip()
def click(x,y,n=1):
    run('mousemove',x,y);run('click','--repeat',n,'--delay',100,1);time.sleep(.25)
def key(*a):run('key','--clearmodifiers',*a);time.sleep(.15)
def field(x,y,text,enter=True):
    click(x,y,2);key('ctrl+a');run('type','--clearmodifiers','--delay',50,str(text))
    if enter:key('Return')
def shot(name):
    import gi
    gi.require_version('Gdk','3.0')
    from gi.repository import Gdk
    w=Gdk.get_default_root_window()
    pix=Gdk.pixbuf_get_from_window(w,0,0,w.get_width(),w.get_height())
    pix.savev(str(BASE/(name+'.png')),'png',[],[])
if __name__=='__main__':exec(sys.argv[1])
