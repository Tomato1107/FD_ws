"""Original FD GDI chart and percentage progress rendering."""
import ctypes as C
import math
from .plot_data import connect
import win32gui as g
from ctypes import wintypes as W
G = C.WinDLL('gdi32')
G.DPtoLP.argtypes = [W.HDC, C.POINTER(W.POINT), C.c_int]
G.GetDeviceCaps.argtypes = [W.HDC,C.c_int]
G.GetDeviceCaps.restype = C.c_int
G.IntersectClipRect.argtypes = [W.HDC,C.c_int,C.c_int,C.c_int,C.c_int]
G.SetBrushOrgEx.argtypes = [W.HDC,C.c_int,C.c_int,C.c_void_p]
G.TextOutW.argtypes = [W.HDC,C.c_int,C.c_int,W.LPCWSTR,C.c_int]
def text_out(dc,x,y,label): G.TextOutW(dc,x,y,label,len(label))
COLORS = [0,0xff0000,0x0000ff,0x00ff00,0xffff00,0x008080,0x800080,0x00ffff]
ORDER = [0,2,3,1,7,4,6,5]

def clip(w,h,a,b):
    dx,dy = b[0]-a[0], b[1]-a[1]
    if not all(math.isfinite(v) for v in (*a,*b,dx,dy)): return None
    enter, leave = 0.,1.
    for p,q in ((-dx,a[0]),(dx,w-1-a[0]),(-dy,a[1]),(dy,h-1-a[1])):
        if p == 0:
            if q < 0: return None
        elif p < 0: enter = max(enter,q/p)
        else: leave = min(leave,q/p)
        if enter > leave: return None
    def point(t): return (max(0,min(w-1,math.floor(a[0]+t*dx+.5))),max(0,min(h-1,math.floor(a[1]+t*dy+.5))))
    return point(enter),point(leave)

def segment(dc,w,h,a,b):
    points = clip(w,h,a,b)
    if points:
        g.MoveToEx(dc,*points[0]); g.LineTo(dc,*points[1])

def _buffer(dc,w,h):
    memory = g.CreateCompatibleDC(dc)
    bitmap = g.CreateCompatibleBitmap(dc,w,h)
    old = g.SelectObject(memory,bitmap)
    return memory,bitmap,old

def draw_plot(dc,rect,samples,enabled,offset=0,scale=8,upper=0,lower=0,position_scale=1):
    x,y,r,b = rect; width,height = r-x,b-y
    if min(width,height) <= 0: return
    saved = g.SaveDC(dc)
    memory = bitmap = old = None
    try:
        g.SetMapMode(dc,2); g.SetWindowOrgEx(dc,0,0); g.SetViewportOrgEx(dc,0,0)
        size = W.POINT(width,height); G.DPtoLP(dc,C.byref(size),1)
        w,h = size.x,-size.y
        g.SetMapMode(dc,1); G.IntersectClipRect(dc,x,y,r,b)
        if min(w,h) <= 0: return
        memory,bitmap,old = _buffer(dc,w,h)
        g.FillRect(memory,(0,0,w,h),g.GetStockObject(0))
        g.SetBkMode(memory,2); g.SetBkColor(memory,0xffffff); g.SetTextColor(memory,0); g.SetTextAlign(memory,0)
        sy = C.c_float(h/4400).value
        fh = max(1,(int(sy*1200)*G.GetDeviceCaps(memory,90)+360)//720)
        lf = g.LOGFONT(); lf.lfFaceName='Arial'; lf.lfHeight=-fh; lf.lfWeight=400; lf.lfCharSet=1
        font = g.CreateFontIndirect(lf)
        prevfont = g.SelectObject(memory,font)
        def line(a,b): g.MoveToEx(memory,*a); g.LineTo(memory,*b)
        def using_pen(style,width,color,action):
            pen = g.CreatePen(style,width,color); prev = g.SelectObject(memory,pen)
            try: action()
            finally: g.SelectObject(memory,prev); g.DeleteObject(pen)
        try:
            def grid():
                for tick,rowy in enumerate(range(0,h,max(1,int(sy*400)))):
                    yy = h-25-rowy; line((0,yy),(w,yy))
                    text_out(memory,0,yy-25,str(tick*400//max(1,position_scale)))
                    text_out(memory,w-70,yy-25,str(int((tick*400-2000)/2)))
                for col in range(math.ceil(w/(max(1,scale)*10))):
                    xx=w-col*max(1,scale)*10; line((xx,0),(xx,h))
            using_pen(1,1,0,grid)
            def references():
                for val in (upper,lower):
                    val = C.c_int16(val).value
                    if val:
                        for s in (val,C.c_int16(-val).value):
                            yy = h-25-math.trunc((2000+2*s)*sy)
                            segment(memory,w,h,(0,yy),(w-1,yy))
            if upper or lower: using_pen(0,5,0xff00ff,references)
            first = min(len(samples),max(0,offset//max(1,scale)-1))
            end = min(len(samples),first+math.ceil(w/max(1,scale))+4)
            for channel in ORDER:
                if not enabled[channel]: continue
                def curve():
                    previous = None
                    for age in range(first,end):
                        val = samples[-1-age][channel]
                        if val is None or not math.isfinite(val): previous=None; continue
                        pt = (w+offset-age*max(1,scale),h-25-math.trunc(val*sy))
                        if previous is not None and connect(channel,previous[1],val):
                            segment(memory,w,h,previous[0],pt)
                        previous = (pt,val)
                using_pen(0,3,COLORS[channel],curve)
        finally:
            g.SelectObject(memory,prevfont); g.DeleteObject(font)
        g.SetStretchBltMode(dc,4)
        G.SetBrushOrgEx(dc,0,0,None)
        g.StretchBlt(dc,x,y,width,height,memory,0,0,w,h,0xcc0020)
    finally:
        if memory:
            g.SelectObject(memory,old); g.DeleteObject(bitmap); g.DeleteDC(memory)
        g.RestoreDC(dc,saved)

def progress(width,done,total):
    if width<=0 or total<=0: return None
    ratio = min(done,total)/total
    return int(width*ratio),str(int(ratio*100))+'%'

def draw_progress(dc,rect,done,total):
    x,y,r,b = rect; w,h = r-x,b-y
    result = progress(w,done,total)
    if result is None or h<=0: return
    split,label = result
    saved = g.SaveDC(dc); memory,bitmap,old = _buffer(dc,w,h)
    try:
        g.SetMapMode(dc,1); g.SetWindowOrgEx(dc,0,0); g.SetViewportOrgEx(dc,0,0)
        G.IntersectClipRect(dc,x,y,r,b)
        g.FillRect(memory,(0,0,split,h),g.GetSysColorBrush(13))
        g.FillRect(memory,(split,0,w,h),g.GetSysColorBrush(5))
        g.SetBkMode(memory,1); g.SelectObject(memory,g.GetStockObject(13))
        for region,color in (((0,0,split,h),g.GetSysColor(5)),((split,0,w,h),g.GetSysColor(13))):
            s = g.SaveDC(memory)
            G.IntersectClipRect(memory,*region); g.SetTextColor(memory,color)
            g.DrawText(memory,label,-1,(0,0,w,h),37)
            g.RestoreDC(memory,s)
        g.BitBlt(dc,x,y,w,h,memory,0,0,0xcc0020)
    finally:
        g.SelectObject(memory,old); g.DeleteObject(bitmap); g.DeleteDC(memory); g.RestoreDC(dc,saved)
