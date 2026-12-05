"""Native COM configuration only: never Show or access a serial device."""
import ctypes as C
from ctypes import wintypes as W
from contextlib import contextmanager
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import pytest
from FD_python import file_dialog as f
from FD_python.protocol import Protocol
from FD_python.firmware import FirmwareMode


def test_filter_rules_and_real_com_configuration():
    for protocol,ext in [(Protocol.SC,'xdat'),(Protocol.PWM,'dat'),(Protocol.MODBUS,'mdat')]:
        settings=f.parameter_settings(protocol)
        assert settings==([(f'Servo Files (*.{ext})',f'*.{ext}')],'xdat')
        for save in [False,True]:
            assert f.inspect_settings(save,settings)=={'options':0x4a,'filter_index':1}
    normal=[('bus device (*.bin)','*.bin'),('pwm device (*.fbin)','*.fbin'),
            ('modbus device (*.mbin)','*.mbin'),('open device (*.xbin)','*.xbin')]
    assert f.firmware_settings()==(normal,'bin')
    assert f.firmware_settings(FirmwareMode.OPEN)==(normal,'bin')
    for mode,label in [(FirmwareMode.BUS,'bus'),(FirmwareMode.PWM,'pwm'),(FirmwareMode.MODBUS,'modbus')]:
        settings=f.firmware_settings(mode)
        assert settings==([(f'{label} device (*.hex)','*.hex')]+normal,'bin')
        assert f.inspect_settings(False,settings)=={'options':0x4a,'filter_index':1}


def test_incompatible_apartment_is_not_uninitialized():
    def run():
        f._check(f.OLE.CoInitializeEx(None,0))
        try:
            with pytest.raises(OSError): f.inspect_settings(False,f.firmware_settings())
            apartment,qualifier=C.c_int(),C.c_int()
            f.OLE.CoGetApartmentType.argtypes=[C.POINTER(C.c_int),C.POINTER(C.c_int)]
            f._check(f.OLE.CoGetApartmentType(C.byref(apartment),C.byref(qualifier)))
            assert apartment.value==1  # APTTYPE_MTA
        finally: f.OLE.CoUninitialize()
    with ThreadPoolExecutor(1) as executor: executor.submit(run).result()


def test_cancel_error_and_unicode_path_release_resources(tmp_path,monkeypatch):
    old=Path.cwd(); calls=[]; result={'show':C.c_long(f.CANCELLED).value}
    name=C.create_unicode_buffer(str(tmp_path/'参数.xdat'))
    @contextmanager
    def dialog(*args):
        yield C.c_void_p(1)
    def call(pointer,index,argtypes=(),*args):
        calls.append((pointer.value,index))
        if index==3:
            import os
            os.chdir(tmp_path)
            assert args[0]==123
            return result['show']
        if index==20: C.cast(args[0],C.POINTER(C.c_void_p))[0]=2
        elif index==5: C.cast(args[1],C.POINTER(C.c_void_p))[0]=C.addressof(name)
        return 0
    freed=[]
    monkeypatch.setattr(f,'_dialog',dialog); monkeypatch.setattr(f,'_call',call)
    monkeypatch.setattr(f.OLE,'CoTaskMemFree',lambda pointer:freed.append(pointer.value))
    assert f.file_dialog(123,False,f.firmware_settings()) is None
    assert Path.cwd()==old
    result['show']=C.c_long(0x80004005).value
    with pytest.raises(OSError): f.file_dialog(123,False,f.firmware_settings())
    assert Path.cwd()==old
    result['show']=0
    assert f.file_dialog(123,False,f.firmware_settings())==tmp_path/'参数.xdat'
    assert Path.cwd()==old and freed==[C.addressof(name)] and (2,2) in calls
