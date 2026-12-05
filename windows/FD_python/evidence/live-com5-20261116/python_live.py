"""COM5 backend checks. No EEPROM write, calibration, restore or boot command."""
import sys,json,time,traceback
from pathlib import Path
from dataclasses import asdict
sys.path.insert(0,str(Path(__file__).resolve().parents[3]))
from FD_python.protocol import Bus,Protocol,WriteMode
from FD_python.device import identify_auto,feedback,motion,Motion
from FD_python import parameters,communication

out=Path(sys.argv[2]); mode=sys.argv[1]
assert mode in ('read','move')
report={'implementation':'Python source backend','mode':mode,'port':'COM5','baud':1000000,'parity':0,'timeout_ms':25,'events':[],'samples':[]}
bus=None; restore=None; sent=False; restore_motion=None
try:
    bus=Bus.open('COM5',1000000,0,25,Protocol.SC)
    origin=time.perf_counter_ns()
    for method,direction in [('write','tx'),('read','rx')]:
        original=getattr(bus.port,method)
        def traced(value,_original=original,_direction=direction):
            start=time.perf_counter_ns(); result=_original(value)
            data=bytes(value[:result]) if _direction=='tx' else bytes(result)
            report['events'].append({'direction':_direction,'us':(start-origin)//1000,'duration_us':(time.perf_counter_ns()-start)//1000,'hex':data.hex()})
            return result
        setattr(bus.port,method,traced)
    protocol,selected=identify_auto(bus,9,False)
    report['protocol']=protocol.value;report['device']=asdict(selected)
    assert selected.identity==[0,5,1,5,35], 'Unexpected physical device'
    report['before']={'eprom':bus.read(9,0,40).hex(),'default':bus.read(9,78,6).hex()}
    values=dict(parameters.read_all(bus,selected));report['parameters']=values
    report['poll']=asdict(parameters.read_poll(bus,selected))
    def sample():
        start=time.perf_counter_ns(); value=feedback(bus,selected)
        report['samples'].append({'us':(start-origin)//1000,'duration_us':(time.perf_counter_ns()-start)//1000,**asdict(value)})
        return value
    if mode=='read':
        for _ in range(100):sample();time.sleep(.01)
        stats=communication.Stats()
        for _ in range(20):
            try:communication.probe(bus,selected,stats)
            except Exception as error:report.setdefault('communication_errors',[]).append(str(error))
        report['communication']=asdict(stats)
    else:
        base=sample();restore=values[42];current=base.values[0]
        previous_motion=bus.read(9,41,7)
        restore_motion=Motion(restore,previous_motion[0],int.from_bytes(previous_motion[5:7],'big'),int.from_bytes(previous_motion[3:5],'big'))
        report['original_motion']=asdict(restore_motion)
        assert values[40]==1 and base.status==0 and 4.5<=base.values[6]<=9 and base.values[5]<50
        low,high=values[9]+10,values[11]-10
        assert low<=current<=high and abs(current-restore)<=20
        targets=[restore+8,restore-8,restore]
        assert all(low<=target<=high and abs(target-current)<=20 for target in targets)
        report['targets']=targets;report['original_target']=restore
        for target in targets:
            sent=True;motion(bus,selected,Motion(target,0,100,0),WriteMode.NORMAL)
            for _ in range(20):
                value=sample()
                assert value.status==0 and 4.5<=value.values[6]<=9 and value.values[5]<50 and low<=value.values[0]<=high and abs(value.values[0]-current)<30, 'Motion observation exceeded guard'
                time.sleep(.05)
    report['success']=True
except Exception as error:
    report['success']=False;report['error']=str(error);report['traceback']=traceback.format_exc()
finally:
    if bus:
        if sent:
            try:
                motion(bus,selected,restore_motion,WriteMode.NORMAL)
                time.sleep(.3);report['restored_feedback']=asdict(feedback(bus,selected))
                report['restored_target']=int.from_bytes(bus.read(9,42,2),'big')
                assert report['restored_target']==restore
            except Exception as error:report['restore_error']=str(error);report['success']=False
        try:
            report['after']={'eprom':bus.read(9,0,40).hex(),'default':bus.read(9,78,6).hex()}
            report['persistent_memory_unchanged']=report['after']==report['before']
        except Exception as error:report['after_error']=str(error);report['success']=False
        bus.close()
    out.write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({k:v for k,v in report.items() if k not in ('events','samples','device','poll','parameters')},ensure_ascii=False))
sys.exit(0 if report.get('success') else 1)
