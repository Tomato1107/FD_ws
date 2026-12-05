"""Small Win32 bridge for the original DLGTEMPLATEEX resources."""
import ctypes as C
from ctypes import wintypes as W
import win32gui as gui
import win32con as con
from pathlib import Path

U = C.WinDLL('user32', use_last_error=True)
K = C.WinDLL('kernel32', use_last_error=True)
COM = C.WinDLL('comctl32', use_last_error=True)
P = C.c_ssize_t
UP = C.c_size_t
DLGPROC = C.WINFUNCTYPE(P, W.HWND, W.UINT, UP, P)
U.CreateDialogIndirectParamW.argtypes = [W.HINSTANCE, C.c_void_p, W.HWND, DLGPROC, P]
U.CreateDialogIndirectParamW.restype = W.HWND
K.GetModuleHandleW.argtypes = [W.LPCWSTR]
K.GetModuleHandleW.restype = W.HMODULE
U.SendMessageW.argtypes = [W.HWND, W.UINT, UP, P]
U.SendMessageW.restype = P
U.IsDialogMessageW.argtypes = [W.HWND, C.POINTER(W.MSG)]
U.GetMessageW.argtypes = [C.POINTER(W.MSG), W.HWND, W.UINT, W.UINT]
U.TranslateMessage.argtypes = [C.POINTER(W.MSG)]
U.DispatchMessageW.argtypes = [C.POINTER(W.MSG)]
U.DispatchMessageW.restype = P
U.SetTimer.argtypes = [W.HWND, UP, W.UINT, C.c_void_p]
U.SetTimer.restype = UP
U.KillTimer.argtypes = [W.HWND, UP]
U.GetKeyState.argtypes = [C.c_int]
U.GetKeyState.restype = C.c_short

class ICC(C.Structure):
    _fields_ = [('size', W.DWORD), ('classes', W.DWORD)]
class TCITEM(C.Structure):
    _fields_ = [('mask', W.UINT), ('state', W.DWORD), ('stateMask', W.DWORD),
                ('text', W.LPWSTR), ('textMax', C.c_int), ('image', C.c_int), ('param', P)]
class LVCOLUMN(C.Structure):
    _fields_ = [('mask', W.UINT), ('fmt', C.c_int), ('cx', C.c_int), ('text', W.LPWSTR),
                ('textMax', C.c_int), ('subitem', C.c_int), ('image', C.c_int),
                ('order', C.c_int), ('min', C.c_int), ('default', C.c_int), ('ideal', C.c_int)]
class LVITEM(C.Structure):
    _fields_ = [('mask', W.UINT), ('row', C.c_int), ('col', C.c_int), ('state', W.UINT),
                ('stateMask', W.UINT), ('text', W.LPWSTR), ('textMax', C.c_int),
                ('image', C.c_int), ('param', P), ('indent', C.c_int), ('group', C.c_int),
                ('columns', W.UINT), ('columnPtr', C.c_void_p), ('formatPtr', C.c_void_p), ('groupIndex', C.c_int)]
class NMHDR(C.Structure):
    _fields_ = [('hwnd', W.HWND), ('id', UP), ('code', W.UINT)]
class NMLISTVIEW(C.Structure):
    _fields_ = [('hdr', NMHDR), ('row', C.c_int), ('col', C.c_int), ('new', W.UINT),
                ('old', W.UINT), ('changed', W.UINT), ('point', W.POINT), ('param', P)]

def init_controls():
    try: U.SetProcessDpiAwarenessContext(C.c_void_p(-2))
    except AttributeError: pass
    ic = ICC(C.sizeof(ICC), 0xff)
    if not COM.InitCommonControlsEx(C.byref(ic)): raise C.WinError(C.get_last_error())

def create_dialog(resource, english, parent, callback):
    raw = (Path(__file__).parent / 'assets' / f'dialog_{resource}_{1033 if english else 2052}.bin').read_bytes()
    aligned = (C.c_uint32 * ((len(raw)+3)//4))()
    C.memmove(aligned, raw, len(raw))
    hwnd = U.CreateDialogIndirectParamW(K.GetModuleHandleW(None), aligned, parent, callback, 0)
    if not hwnd: raise C.WinError(C.get_last_error())
    return hwnd

def item(h, ident): return gui.GetDlgItem(h, ident)
def send(h, msg, w=0, l=0):
    if isinstance(l, str):
        buf = C.create_unicode_buffer(l)
        return U.SendMessageW(h, msg, w, C.addressof(buf))
    return U.SendMessageW(h, msg, w, l)
def si(h, ident, msg, w=0, l=0): return send(item(h, ident), msg, w, l)
def text(h, ident, value):
    control=item(h,ident);value=str(value)
    if gui.GetWindowText(control)!=value: gui.SetWindowText(control,value)
def get(h, ident): return gui.GetWindowText(item(h, ident))
def number(h, ident): return int(get(h, ident).strip())
def checked(h, ident): return si(h, ident, 0xf0) == 1
def check(h, ident, on): si(h, ident, 0xf1, int(on))
def enabled(h, ident, on):
    control=item(h,ident)
    if bool(gui.IsWindowEnabled(control))!=bool(on): gui.EnableWindow(control,bool(on))
def combo(h, ident, values, selected=0):
    for i, value in enumerate(values): si(h, ident, 0x14a, i, str(value))
    si(h, ident, 0x14e, selected)
def columns(h, cols):
    gui.SetWindowLong(h, con.GWL_STYLE, (gui.GetWindowLong(h, con.GWL_STYLE) & ~3) | 1)
    send(h, 0x1036, 0, 0x21)
    for i, (label, width) in enumerate(cols):
        col = LVCOLUMN(mask=6, cx=width, text=label)
        send(h, 0x1061, i, C.addressof(col))
def cell(h, row, col, value):
    value=str(value)
    # One extra character distinguishes an existing longer value with the same prefix.
    buffer=C.create_unicode_buffer(len(value.encode('utf-16-le'))//2+2)
    current=LVITEM(col=col,text=C.cast(buffer,W.LPWSTR),textMax=len(buffer))
    send(h,0x1073,row,C.addressof(current))
    if buffer.value==value: return
    data = LVITEM(col=col, text=value)
    send(h, 0x1074, row, C.addressof(data))
def row(h, index, values):
    data = LVITEM(mask=1, row=index, text=str(values[0]))
    send(h, 0x104d, 0, C.addressof(data))
    for i, value in enumerate(values[1:],1): cell(h,index,i,value)
def selected_row(h, index):
    data = LVITEM(state=3, stateMask=3)
    send(h, 0x102b, index, C.addressof(data))

