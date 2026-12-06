import copy
import unittest
from FD_python import torque, parameters, plot_data, config_store
from FD_python.catalog import Catalog
from FD_python.protocol import Protocol, WriteMode
from FD_python.tests.test_data import selected, FakeBus, fixture
from FD_python.tests.test_worker import session, events


class TorqueBus(FakeBus):
    def __init__(self, protocol=Protocol.SC, replies=(), write_error=None):
        super().__init__(protocol,replies); self.write_error=write_error; self.reads=[]
    def write(self,*args):
        super().write(*args)
        if self.write_error: raise self.write_error
    def sync_write(self,*args): self.write(*args)
    def read(self,*args): self.reads.append(args); return super().read(*args)


class AlignmentTests(unittest.TestCase):
    def test_normal_mismatch_unknown_and_lost_ack_keep_observed_state(self):
        for response, failure, state, ok in [(b'\1',None,True,True),(b'\0',None,False,False),
                (TimeoutError('read timeout'),None,None,False),(b'\2',None,None,False),
                (b'\1',TimeoutError('lost ACK'),True,False)]:
            b=TorqueBus(replies=[response],write_error=failure)
            observed,success,_=torque.apply(b,selected(),True,WriteMode.NORMAL,[])
            self.assertIs(observed,state);self.assertEqual(success,ok)
            self.assertEqual(b.reads,[(1,40,1)])
    def test_sync_checks_each_target_and_selected_can_be_outside_group(self):
        b=TorqueBus(replies=[b'\1',b'\0'])
        state,ok,message=torque.apply(b,selected(),True,WriteMode.SYNC,[1,2])
        self.assertTrue(state);self.assertFalse(ok);self.assertIn('ID 2',message)
        self.assertEqual(b.reads,[(1,40,1),(2,40,1)])
        b=TorqueBus(replies=[b'\1',b'\0'])
        state,ok,_=torque.apply(b,selected(),True,WriteMode.SYNC,[2])
        self.assertFalse(state);self.assertTrue(ok)
    def test_deferred_is_not_falsely_verified(self):
        state,ok,message=torque.apply(TorqueBus(replies=[b'\0']),selected(),True,WriteMode.DEFERRED,[])
        self.assertFalse(state);self.assertTrue(ok);self.assertIn('queued',message)
    def test_unsupported_cancelled_and_cancel_during_group_stop_io(self):
        d=selected();d.debug.torque_switch=0;b=TorqueBus()
        self.assertFalse(torque.apply(b,d,True,WriteMode.NORMAL,[])[1]);self.assertEqual(b.writes,[])
        self.assertFalse(torque.apply(b,selected(),True,WriteMode.NORMAL,[],lambda:True)[1]);self.assertEqual(b.writes,[])
        calls=iter([False,False,True,True]);b=TorqueBus(replies=[b'\1'])
        state,ok,message=torque.apply(b,selected(),True,WriteMode.SYNC,[1,2],lambda:next(calls,True))
        self.assertTrue(state);self.assertFalse(ok);self.assertEqual(len(b.reads),1);self.assertIn('Cancelled',message)
    def test_pwm_and_modbus_read_units(self):
        d=selected(Protocol.PWM);d.debug.torque_switch=160;b=TorqueBus(Protocol.PWM,[b'\1'])
        self.assertTrue(torque.read(b,d));self.assertEqual(b.reads,[(1,160,1)])
        b=TorqueBus(Protocol.MODBUS,[b'\1\0']);self.assertTrue(torque.read(b,selected(Protocol.MODBUS)))
        self.assertEqual(b.reads,[(1,129,1)])
    def test_worker_publishes_state_after_failed_write_and_periodic_read(self):
        s=session();s.bus=TorqueBus(replies=[b'\0'])
        with self.assertRaisesRegex(ValueError,'differs'):s.execute('torque',True,WriteMode.NORMAL,[])
        self.assertEqual(events(s),[('torque_state',False)])
        s.bus=TorqueBus(replies=[TimeoutError('timeout')]);s.poll=True;s.last_torque_check=0;s.last=10
        s.tick(1);self.assertIn(('torque_state',None),events(s))
    def test_language_preserves_every_schema_and_parameter_plan(self):
        for protocol in Protocol:
            zh=Catalog.desktop(protocol,False);en=Catalog.desktop(protocol,True)
            self.assertEqual(len(zh.models),len(en.models));self.assertEqual(zh.debug,en.debug)
            for a,b in zip(zh.profiles,en.profiles):
                for x,y in zip(a.registers,b.registers):
                    self.assertEqual({k:v for k,v in vars(x).items() if k!='name'},
                                     {k:v for k,v in vars(y).items() if k!='name'})
            d=selected(protocol);translated=copy.deepcopy(d)
            translated.profile=en.profile_for_endian(*d.identity[:2],d.endian)
            self.assertEqual(parameters.import_plan(protocol,d,fixture(d,protocol)),
                             parameters.import_plan(protocol,translated,fixture(d,protocol)))
            for r in d.profile.registers:
                value=r.default or 0
                try: plan=parameters.write_plan(protocol,d,r.address,value,True)
                except ValueError:
                    with self.assertRaises(ValueError):parameters.write_plan(protocol,translated,r.address,value,True)
                else:self.assertEqual(plan,parameters.write_plan(protocol,translated,r.address,value,True))
    def test_plot_gaps_do_not_filter_raw_or_nonposition_data(self):
        for c in (0,1):
            self.assertFalse(plot_data.connect(c,4095,0));self.assertFalse(plot_data.connect(c,0,4095))
            self.assertTrue(plot_data.connect(c,2048,2050));self.assertTrue(plot_data.connect(c,4100,10))
            self.assertTrue(plot_data.connect(c,-10,4090))
        self.assertTrue(plot_data.connect(2,4095,0));self.assertFalse(plot_data.connect(3,0,float('nan')))

    def test_english_import_and_online_updates_canonical_schema(self):
        import base64,json,tempfile
        from pathlib import Path
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as temp:
            source=Path(temp)/'source';source.mkdir();cache=Path(temp)/'cache'
            for protocol in Protocol:
                data=Path('FD_python/assets',config_store.filename(protocol,False)).read_bytes()
                (source/config_store.filename(protocol,True)).write_bytes(data)
            with patch.object(config_store,'directory',return_value=cache):
                config_store.import_catalog(source,True)
                for protocol in Protocol:
                    zh=config_store.load(protocol,False);en=config_store.load(protocol,True)
                    self.assertEqual(len(zh.models),len(en.models))
                    self.assertEqual(zh.profiles[0].registers[0].width,en.profiles[0].registers[0].width)
                (source/'setup_pwm_en.log').write_bytes(b'invalid')
                with self.assertRaises(ValueError):config_store.import_catalog(source,True)
                self.assertFalse((cache/'setup.previous').exists())
                calls=[]
                def fetch(name):
                    calls.append(name)
                    data=Path('FD_python/assets',name).read_bytes()
                    return json.dumps({'data':{'filename':name,'createdDate':'new',
                        'wenjian':base64.b64encode(data).decode()}}).encode()
                with patch('FD_python.firmware.fetch_online',side_effect=fetch):
                    self.assertTrue(config_store.update(True,lambda _:None).startswith('6/6'))
                self.assertEqual(len(calls),12)
                self.assertEqual(set(calls),{config_store.filename(p,l) for p in Protocol for l in [False,True]})
    def test_corrupt_translation_is_not_silently_accepted(self):
        import tempfile
        from pathlib import Path
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as temp, patch.object(config_store,'directory',return_value=Path(temp)):
            (Path(temp)/'setup_en.log').write_bytes(b'invalid')
            with self.assertRaises(ValueError):config_store.load(Protocol.SC,True)

    def test_action_readback_accepts_optional_late_ack_and_rejects_corruption(self):
        from FD_python.protocol import Bus, sc_frame
        from FD_python.tests.test_protocol import ScriptedPort
        for ack in [b'',sc_frame(1,0)]:
            s=session();s.bus=Bus(ScriptedPort([b'',ack+sc_frame(1,0,b'\1')]))
            s.execute('action');self.assertEqual(events(s),[('torque_state',True)])
        bad=bytearray(sc_frame(1,0));bad[-1]^=1
        b=Bus(ScriptedPort([bytes(bad)+sc_frame(1,0,b'\1')]))
        with self.assertRaises(ValueError):torque.read(b,selected())
