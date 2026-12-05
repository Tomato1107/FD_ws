import base64
import copy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
from FD_python.catalog import Catalog,Register
from FD_python.formats import ParameterFile,ParameterKind,Segment,FirmwareImage,parse_online_response
from FD_python.protocol import Protocol,WriteMode
from FD_python.firmware import FirmwareMode
from FD_python import device,parameters,config_store,communication
from FD_python.recording import Recording


def selected(protocol=Protocol.SC):
    major,model,endian = {Protocol.SC:(3,9,0),Protocol.PWM:(25,49,1),Protocol.MODBUS:(20,20,1)}[protocol]
    catalog = Catalog.embedded(protocol,False)
    return device.Device(1,[major,0,endian,model,0],endian,'Test device',catalog.profile_for_endian(major,0,endian),catalog.debug_profile_for_endian(major,0,endian))


def fixture(d,protocol):
    segments = []
    for region in parameters.save_regions(protocol):
        span = d.profile.region_span(region)
        if span:
            segments.append(Segment(span[0],[0]*span[1]))
        elif region != 'EPROM1':
            segments.append(Segment(0,[]))
    if protocol == Protocol.SC:
        segments[0].values[:5] = d.identity
    elif protocol == Protocol.MODBUS:
        segments[0].values[:2] = [2000,2000]
    else:
        segments[0].values[:3] = [49,0,25]
    return ParameterFile({Protocol.SC:ParameterKind.XDAT,Protocol.PWM:ParameterKind.DAT,Protocol.MODBUS:ParameterKind.MDAT}[protocol],segments)


class FakeBus:
    def __init__(self,protocol=Protocol.SC,replies=()):
        self.protocol,self.replies = protocol,list(replies)
        self.writes,self.commands = [],[]
        self.timeout,self.last_status = 25,0
    def read(self,*args):
        value = self.replies.pop(0)
        if isinstance(value,Exception): raise value
        return value
    def write(self,*args): self.writes.append(args)
    def write_registers(self,*args): self.writes.append(args)
    def command(self,*args): self.commands.append(args)
    def timeout_ms(self): return self.timeout
    def set_timeout(self,value): self.timeout=value
    def set_baud(self,value): self.rate=value
    def set_parity(self,value): self.parity_value=value
    def set_response_level(self,value): self.response=value


class DataTests(unittest.TestCase):
    def test_six_complete_original_tables(self):
        expected=[(Protocol.SC,False,77,6,321),(Protocol.SC,True,75,6,309),(Protocol.MODBUS,False,17,4,218),(Protocol.MODBUS,True,9,2,81),(Protocol.PWM,False,12,7,334),(Protocol.PWM,True,5,2,30)]
        for protocol,english,models,profiles,registers in expected:
            with self.subTest(protocol=protocol,english=english):
                c=Catalog.embedded(protocol,english)
                self.assertEqual((len(c.models),len(c.profiles),sum(len(p.registers) for p in c.profiles)),(models,profiles,registers))
    def test_catalog_rejects_invalid_and_disambiguates_endian(self):
        for text in ['[内存]\n3,0,10,0\n','[内存]\n3,5,0,0\n[内存结束]','[foo]']:
            with self.assertRaises(ValueError): Catalog.parse(text)
        c=Catalog.embedded(Protocol.SC,False)
        self.assertEqual(c.debug_profile_for_endian(3,20,1).position_scale,4)
        self.assertEqual(c.profile_for_endian(3,20,0).endian,0)
        self.assertEqual(c.model_name(9,3),'STS3215')
    def test_signed_values_and_limits(self):
        r=Register(0,'test',2,None,10,'SRAM','rw',None,None)
        self.assertEqual(r.decode_bytes(b'\xf4\x05',Protocol.SC,0),-500)
        self.assertEqual(r.encode_bytes(-500,Protocol.SC,1),b'\x05\xf4')
        self.assertEqual(r.decode_value(65535,Protocol.SC),1025)
        with self.assertRaises(ValueError): r.encode_value(1024,Protocol.SC)
        r.sign_bit=-2
        self.assertEqual(r.decode_value(65535,Protocol.MODBUS),-1)
    def test_parameter_golden_files_and_roundtrip(self):
        golden=bytes([0,5,3,20,0,9,3,48,3,0xaa,0xbb,0xcc])
        f=ParameterFile.decode('xdat',golden)
        self.assertEqual(f.encode(),golden)
        self.assertEqual(f.identity(0),[3,20,0,9,3])
        self.assertEqual(ParameterFile.decode('dat',b'abc',12).segments[0],Segment(12,[97,98,99]))
        mb=ParameterFile(ParameterKind.MDAT,[Segment(0,[2000,2005]),Segment(10,[0x1234]),Segment(0,[])])
        raw=b'\0\0\x02\0\xd0\x07\xd5\x07\x0a\0\x01\0\x34\x12\0\0\0\0'
        self.assertEqual(mb.encode(),raw)
        self.assertEqual(ParameterFile.decode('mdat',raw).identity(1),[20,0,1,20,5])
    def test_parameter_invalid_data(self):
        for data in [b'',bytes(513),b'\0\x05\x01',b'\0\1\1']:
            with self.assertRaises(ValueError): ParameterFile.decode('xdat',data)
        with self.assertRaises(ValueError): ParameterFile(ParameterKind.DAT,[Segment(255,[1,2])]).encode()
    def test_hex_vectors_and_firmware_modes(self):
        f=FirmwareImage.decode('hex',b':020010000102EB\n:020000000304F7\n:00000001FF\n',FirmwareMode.BUS)
        self.assertEqual(f.data,b'\x03\x04'+b'\xff'*14+b'\x01\x02')
        self.assertEqual((f.base_address,f.binary),(0,False))
        for ext,mode in [('bin',FirmwareMode.BUS),('fbin',FirmwareMode.PWM),('mbin',FirmwareMode.MODBUS),('xbin',FirmwareMode.OPEN)]:
            self.assertEqual(FirmwareImage.decode(ext,b'\x01',FirmwareMode.BUS).mode,mode)
        for value in [b':020000000304F8',b':020000040001F9',b':00000001FF']:
            with self.assertRaises(ValueError): FirmwareImage.decode('hex',value,FirmwareMode.BUS)
    def test_online_envelopes_and_rejection(self):
        item={'filename':'good.xdat','wenjian':base64.b64encode(b'hello').decode(),'banben':3,'createdDate':'123'}
        a=parse_online_response(json.dumps({'data':item}),10)
        self.assertEqual(a,parse_online_response(json.dumps({'data':json.dumps(item)}),10))
        self.assertEqual((a.data,a.created_date_ms),(b'hello',123))
        self.assertIsNone(parse_online_response('{"data":null}',10))
        for name in ['../bad','a:b','a.','a ']:
            item['filename']=name
            with self.assertRaises(ValueError): parse_online_response(json.dumps({'data':item}),10)
    def test_identity_and_motion_golden_vectors(self):
        c=Catalog.embedded(Protocol.SC,False)
        little=device.resolve(1,[3,20,0,9,3],c)
        big=device.resolve(1,[3,20,1,9,15],c)
        self.assertEqual(big.name,'SCS15-2')
        m=device.Motion(-123,20,-456,-500)
        self.assertEqual(device.motion_payload(Protocol.SC,little,m),(41,bytes([20,123,128,244,5,200,129])))
        self.assertEqual(device.motion_payload(Protocol.SC,big,m),(41,bytes([20,128,123,5,244,129,200])))
        self.assertEqual(device.motion_payload(Protocol.MODBUS,little,m),(128,bytes([133,255,1,0,20,0,56,254])))
        m.acceleration=0
        self.assertEqual(device.motion_payload(Protocol.MODBUS,little,m)[1],b'\x85\xff')
    def test_feedback_fields_and_csv_units(self):
        f=device.decode_feedback(Protocol.SC,0,bytes([123,128,200,129,244,5,120,35,0,32,1,234,128,111,128,0,0]),32)
        self.assertEqual(f.values,[-123,-234,-500,-456,-111,35,12,1])
        self.assertEqual(f.raw_csv,[-123,-234,-500,-456,-111,35,120,32])
        self.assertIsNone(device.decode_feedback(Protocol.PWM,1,b'\0\x7b\x01\xc8\0',0).raw_csv)
    def test_auto_scan_restores_protocol_on_failure(self):
        bus=FakeBus(Protocol.PWM,[TimeoutError('timeout'),b'\xd0\x07\xd0\x07\0\0\0\0'])
        protocol,d=device.identify_auto(bus,1,False)
        self.assertEqual((protocol,bus.protocol,d.endian),(Protocol.MODBUS,Protocol.MODBUS,1))
        bus=FakeBus(Protocol.PWM,[TimeoutError('timeout'),TimeoutError('timeout')])
        with self.assertRaises(ValueError): device.identify_auto(bus,1,False)
        self.assertEqual(bus.protocol,Protocol.PWM)
    def test_import_all_protocols_preserves_id_and_factory_unlock(self):
        for p in Protocol:
            d=selected(p); f=fixture(d,p)
            plan=parameters.import_plan(p,d,f)
            self.assertTrue(plan)
            self.assertTrue(all(len(op.data)<=(54 if p==Protocol.MODBUS else 252) for op in plan if op.kind=='write'))
        p=Protocol.MODBUS; d=selected(p); f=fixture(d,p); f.segments[1].values[0]=8
        plan=parameters.import_plan(p,d,f)
        self.assertEqual(plan[0],parameters.write(133,128,p))
        self.assertTrue(any(op.address==10 and op.data[:2]==b'\1\0' and op.bulk for op in plan))
        self.assertEqual(plan[-1].value,65)
    def test_invalid_last_segment_prevents_all_io(self):
        d=selected(); f=fixture(d,Protocol.SC); f.segments[-1].address+=1
        bus=FakeBus()
        with self.assertRaises(ValueError): parameters.apply(bus,d,f)
        self.assertEqual(bus.writes,[])
    def test_write_permissions_new_id_and_baud(self):
        d=selected()
        for address,value,allow in [(0,1,True),(3,1,False),(5,254,False),(4,9,False)]:
            with self.assertRaises(ValueError): parameters.write_plan(Protocol.SC,d,address,value,allow)
        self.assertTrue(parameters.write_plan(Protocol.SC,d,4,9,True))
        plan=parameters.write_plan(Protocol.SC,d,5,2)
        self.assertEqual(plan[-1],parameters.write(55,1,Protocol.SC))
        self.assertEqual(parameters.baud_settings(0x22,Protocol.MODBUS),(115200,2))
        bus=FakeBus(replies=[bytes(d.identity)])
        with patch('FD_python.parameters.time.sleep'):
            parameters.write_value(bus,d,5,2)
        self.assertEqual(bus.writes[-1][:3],(2,55,b'\1'))
        self.assertEqual(bus.timeout,25)
    def test_identity_guard_and_timeout_restore_on_failure(self):
        d=selected(); bus=FakeBus(replies=[b'\3\0\0\8\0'])
        with self.assertRaises(ValueError): parameters.write_value(bus,d,5,2)
        self.assertEqual(bus.writes,[])
        bus=FakeBus()
        def fail(*args): raise OSError('disconnected')
        bus.write=fail
        with self.assertRaises(RuntimeError): parameters.execute(bus,d,[parameters.write(55,0,Protocol.SC)])
        self.assertEqual(bus.timeout,25)
    def test_recording_resume_and_gbk_header(self):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'record.txt'
            with Recording.open(path,False) as r: r.append([-1,2,3,4,5,6,120,32])
            with Recording.open(path,False) as r:
                self.assertEqual(r.rows,1); r.append([0]*8)
            content=path.read_bytes().decode('gbk')
            self.assertIn('0,-1,2,3,4,5,6,120,32,END\r\n1,0,0,0,0,0,0,0,0,END\r\n',content)
    def test_config_validation_precedes_replace(self):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'setup.log'; valid=(Path('FD_python/assets/setup.log')).read_bytes()
            config_store.store(path,valid)
            with self.assertRaises(ValueError): config_store.store(path,b'bad')
            self.assertEqual(path.read_bytes(),valid)
            config_store.store(path,valid)
            self.assertEqual(path.with_suffix('.previous').read_bytes(),valid)
    def test_communication_original_rate_and_failure(self):
        stats=communication.Stats(); stats.record(7,True,333,17)
        self.assertEqual(stats.kbps,744.744)
        stats.record(7,False,25000,17)
        self.assertEqual((stats.successes,stats.failures,stats.average_us),(1,1,12666.5))
        d=selected(); bus=FakeBus(replies=[TimeoutError()])
        with self.assertRaises(TimeoutError): communication.test_step(bus,d,d,stats)
        self.assertEqual(stats.failures,2)


    def test_online_strict_base64_and_timestamp(self):
        for content,date in [('AB==','123'),('AA==','1_000'),('AA==',' 1000'),('AA==',str(1<<63))]:
            item={'filename':'x.bin','wenjian':content,'createdDate':date}
            with self.assertRaises(ValueError): parse_online_response(json.dumps({'data':item}),10)
        with self.assertRaises(ValueError):
            parse_online_response('{"data":{"filename":"x.bin","wenjian":"AA==","createdDate":NaN}}',10)
    def test_full_parameter_reads_update_response_and_packet_status(self):
        d=selected(); replies=[]
        for region,address,count in parameters.spans(d.profile):
            data=bytearray(count)
            ack=parameters.named(d.profile,['Ack Level','应答状态级别'])
            if ack and ack.region==region: data[ack.address-address]=1
            replies.append(bytes(data))
        bus=FakeBus(replies=replies); bus.last_status=0x24
        values=parameters.read_all(bus,d)
        self.assertEqual(len(values),sum(r.name!='NULL' for r in d.profile.registers))
        self.assertTrue(bus.response)
        self.assertEqual(bus.last_status,0x24)
    def test_internal_operations_original_codes_and_restore_timeout(self):
        sc=selected(); bus=FakeBus()
        device.calibrate(bus,sc)
        self.assertEqual(bus.commands,[(1,11)])
        self.assertEqual(bus.writes[-1][:3],(1,40,b'\x80'))
        self.assertEqual(bus.timeout,25)
        mb=selected(Protocol.MODBUS); bus=FakeBus(Protocol.MODBUS)
        device.backup(bus,mb)
        self.assertEqual([w[:3] for w in bus.writes],[(1,133,b'\x40\0'),(1,134,b'\x10\0')])
        with self.assertRaises(ValueError): device.calibrate(FakeBus(Protocol.PWM),selected(Protocol.PWM))
    def test_cache_sources_and_all_files_validated_before_import(self):
        with tempfile.TemporaryDirectory() as folder:
            folder=Path(folder); cache=folder/'cache'; source=folder/'source'; source.mkdir()
            with patch('FD_python.config_store.directory',return_value=cache):
                self.assertEqual(len(config_store.load(Protocol.SC,False,config_store.Source.CACHE).models),77)
                for protocol in Protocol:
                    name=config_store.filename(protocol,False)
                    (source/name).write_bytes((Path('FD_python/assets')/name).read_bytes())
                (source/'setup.log').write_bytes(b'invalid')
                with self.assertRaises(ValueError): config_store.import_catalog(source,False)
                self.assertFalse(cache.exists())


if __name__=='__main__': unittest.main()
