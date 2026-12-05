import json
from pathlib import Path
from types import SimpleNamespace
from FD_python import action_messages as m
from FD_python.native import Native
from FD_python.tests.test_native import IdleWorker
from FD_python.win32ui import text


def test_original_message_literals_and_flags():
    evidence=json.loads((Path(__file__).parents[1]/'evidence/original-action-messages.json').read_text(encoding='utf-8'))
    for record in evidence['messages']:
        for english,locale in [(False,'zh'),(True,'en')]:
            body,title,flags=m.message(record['key'],english)
            assert (body,title,flags)==(record['locales'][locale]['message']['text'],record['locales'][locale]['title']['text'],record['flags'])
    assert m.message('parameter_write_below_minimum',True,'ID',1)==('ID Cannot less than 1','Parameter error',16)
    assert m.outcome('export',True,True,'Saved') is None
    assert m.outcome('upload',True,True,'Done') is None
    assert m.outcome('write',False,True,'FD_DUPLICATE_ID: 8')==('The current ID servo already exists in the bus','Parameter save',16)
    assert m.outcome('import',False,False,'Partial writes')[0]=='参数载入失败\r\n\r\nPartial writes'


def test_async_action_result_owner_and_validation(monkeypatch):
    from FD_python import native
    worker=IdleWorker(); app=Native(True,worker); notices=[]
    app.info=lambda *args:notices.append(('diagnostic',args)); app.create(False)
    monkeypatch.setattr(native.gui,'MessageBox',lambda *args:notices.append(args))
    try:
        for action in ['write','import','restore','calibrate','backup','upload','export']:
            app.queue(action)
            worker.events.put(('done',True,'Details')); app.drain()
            if action not in ['upload','export']:
                assert notices[-1]==(app.pages[1],*m.outcome(action,True,True))
        assert len(notices)==5
        app.queue('write'); worker.events.put(('done',False,'Partial writes')); app.drain()
        assert notices[-1]==(app.pages[1],*m.outcome('write',False,True,'Partial writes'))
        app.queue('upload'); worker.events.put(('done',False,'Handshake failed')); app.drain()
        assert notices[-1]==(app.pages[2],*m.outcome('upload',False,True,'Handshake failed'))
        register=SimpleNamespace(min=0,max=253,name='ID',writable=lambda:True)
        app.selected=SimpleNamespace(profile=SimpleNamespace(register=lambda address:register))
        app.connected=True; app.register=5; worker.commands.clear()
        text(app.pages[1],1277,254); app.command(app.pages[1],1278,0)
        assert worker.commands==[]
        assert notices[-1]==(app.pages[1],'ID Cannot be greater than 253','Parameter error',16)
    finally:
        app.busy=False; app.close(); app.drain()


def test_real_unbounded_and_one_sided_registers_remain_writable():
    from copy import deepcopy
    from FD_python.catalog import Catalog
    from FD_python.protocol import Protocol
    from FD_python.tests.test_data import selected
    worker=IdleWorker(); app=Native(False,worker); notices=[]
    app.action_info=lambda *args:notices.append(args); app.info=lambda *args:notices.append(args)
    app.create(False)
    try:
        current=selected(Protocol.SC)
        profile=Catalog.embedded(Protocol.SC,False).profile_for_endian(3,0,0)
        register=deepcopy(profile.register(9))
        assert register.min is None and register.max is None
        current.profile=SimpleNamespace(register=lambda address:register,registers=[register])
        app.selected=current; app.devices=[current]; app.connected=True; app.register=register.address
        for low,high,value in [(None,None,0),(None,100,50),(0,None,50),(0,100,50)]:
            register.min,register.max=low,high; worker.commands.clear(); app.busy=False
            text(app.pages[1],1277,value); app.command(app.pages[1],1278,0)
            assert worker.commands==[('write',register.address,value,False)]
        assert not notices
    finally:
        app.busy=False; app.close(); app.drain()


def test_import_mismatch_keeps_original_classification_and_diagnostic():
    body,title,flags=m.outcome('import',False,True,'FD_PARAMETER_MISMATCH: model differs')
    assert (body,title,flags)==('The parameter does not fit this servo. Please replace the parameter file\r\n\r\nmodel differs','Parameter loading',16)


def test_native_cached_id_collision_blocks_queue_and_uses_original_message():
    from copy import deepcopy
    from FD_python.tests.test_data import selected
    from FD_python import parameters
    worker=IdleWorker(); app=Native(False,worker); notices=[]
    app.action_info=lambda *args:notices.append(args); app.info=lambda *args:notices.append(args); app.create(False)
    try:
        current=selected(); other=deepcopy(current); other.id=2
        app.selected=current; app.devices=[current,other]; app.connected=True
        app.dispatching=True; app.render_devices(); app.dispatching=False
        app.register=parameters.named(current.profile,['ID']).address
        text(app.pages[1],1277,2); app.command(app.pages[1],1278,0)
        assert worker.commands==[] and not app.busy
        assert notices==[(m.message('parameter_write_duplicate_id',False),)]
        text(app.pages[1],1277,3); app.command(app.pages[1],1278,0)
        assert worker.commands==[('write',app.register,3,False)]
    finally:
        app.busy=False; app.close(); app.drain()
