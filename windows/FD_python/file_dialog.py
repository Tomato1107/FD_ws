"""Vista-style file dialogs, matching the original CFileDialog configuration."""
import ctypes as C
from ctypes import wintypes as W
from contextlib import contextmanager
from pathlib import Path
import os
import uuid
from .protocol import Protocol
from .firmware import FirmwareMode

# IFileDialog and IShellItem are built into Windows; no generated COM wrappers.
OLE = C.WinDLL('ole32')
OLE.CoInitializeEx.argtypes = [C.c_void_p, W.DWORD]
OLE.CoInitializeEx.restype = C.c_long
OLE.CoUninitialize.restype = None
OLE.CoCreateInstance.argtypes = [C.c_void_p, C.c_void_p, W.DWORD, C.c_void_p, C.POINTER(C.c_void_p)]
OLE.CoCreateInstance.restype = C.c_long
OLE.CoTaskMemFree.argtypes = [C.c_void_p]
OLE.CoTaskMemFree.restype = None
CLSID_OPEN = 'dc1c5a9c-e88a-4dde-a5a1-60f82a20aef7'
CLSID_SAVE = 'c0b4e2f3-ba21-4773-8dba-335ec946eb8b'
IID_DIALOG = '42f85136-db7e-439c-85f1-e4075d135fc8'
OPTIONS = 0x40 | 0x8 | 0x2  # Filesystem, unchanged cwd, overwrite prompt (original OFN flags=6).
CANCELLED = 0x800704c7

class Filter(C.Structure):
    _fields_ = [('name', W.LPCWSTR), ('pattern', W.LPCWSTR)]

def parameter_settings(protocol):
    extension = {Protocol.PWM:'dat', Protocol.MODBUS:'mdat', Protocol.SC:'xdat'}[protocol]
    return [(f'Servo Files (*.{extension})', f'*.{extension}')], 'xdat'

def firmware_settings(mode=None):
    filters = [(f'{name} device (*.{ext})', f'*.{ext}') for name,ext in
               [('bus','bin'),('pwm','fbin'),('modbus','mbin'),('open','xbin')]]
    if mode not in (None, FirmwareMode.OPEN):
        name = {FirmwareMode.BUS:'bus', FirmwareMode.PWM:'pwm', FirmwareMode.MODBUS:'modbus'}[mode]
        filters.insert(0,(f'{name} device (*.hex)','*.hex'))
    return filters, 'bin'

def _call(pointer, index, argtypes=(), *args):
    vtable = C.cast(pointer, C.POINTER(C.POINTER(C.c_void_p))).contents
    method = C.WINFUNCTYPE(C.c_long, C.c_void_p, *argtypes)(vtable[index])
    return method(pointer, *args)

def _check(result):
    if result < 0:
        raise OSError(result, C.FormatError(result))

@contextmanager
def _dialog(save, settings):
    _check(OLE.CoInitializeEx(None, 2 | 4))
    pointer = C.c_void_p()
    try:
        clsid = C.create_string_buffer(uuid.UUID(CLSID_SAVE if save else CLSID_OPEN).bytes_le)
        iid = C.create_string_buffer(uuid.UUID(IID_DIALOG).bytes_le)
        _check(OLE.CoCreateInstance(clsid, None, 1, iid, C.byref(pointer)))
        filters, extension = settings
        specs = (Filter * len(filters))(*(Filter(*f) for f in filters))
        _check(_call(pointer, 4, (W.UINT, C.POINTER(Filter)), len(filters), specs))
        _check(_call(pointer, 5, (W.UINT,), 1))
        _check(_call(pointer, 9, (W.DWORD,), OPTIONS))
        _check(_call(pointer, 22, (W.LPCWSTR,), extension))
        yield pointer
    finally:
        if pointer: _call(pointer, 2)
        OLE.CoUninitialize()

def inspect_settings(save, settings):
    """Configure a real COM dialog without Show; this is not desktop acceptance."""
    with _dialog(save, settings) as pointer:
        options, index = W.DWORD(), W.UINT()
        _check(_call(pointer, 10, (C.POINTER(W.DWORD),), C.byref(options)))
        _check(_call(pointer, 6, (C.POINTER(W.UINT),), C.byref(index)))
        return {'options':options.value, 'filter_index':index.value}

def file_dialog(owner, save, settings):
    cwd = Path.cwd()
    try:
        with _dialog(save, settings) as pointer:
            result = _call(pointer, 3, (W.HWND,), owner)
            if result & 0xffffffff == CANCELLED:
                return None
            _check(result)
            shell_item, display_name = C.c_void_p(), C.c_void_p()
            try:
                _check(_call(pointer, 20, (C.POINTER(C.c_void_p),), C.byref(shell_item)))
                _check(_call(shell_item, 5, (W.DWORD, C.POINTER(C.c_void_p)), 0x80058000, C.byref(display_name)))
                return Path(C.wstring_at(display_name))
            finally:
                if display_name: OLE.CoTaskMemFree(display_name)
                if shell_item: _call(shell_item, 2)
    finally:
        os.chdir(cwd)
