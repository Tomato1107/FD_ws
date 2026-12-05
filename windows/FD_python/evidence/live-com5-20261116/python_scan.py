import sys,json,time,traceback
from pathlib import Path
from queue import Queue
from threading import Event
from dataclasses import asdict
sys.path.insert(0,str(Path(__file__).resolve().parents[3]))
from FD_python.worker import Session,Connection
from FD_python.protocol import Protocol
from FD_python.config_store import Source
q=Queue();s=Session(q,Event(),Event());s.source=Source.CACHE
r={'port':'COM5','baud':1000000,'events':[]};start=time.monotonic()
try:
    r['open']=s.execute('open',Connection('COM5',1000000,0,25,Protocol.SC,False))
    r['scan']=s.execute('scan',0,253)
    r['devices']={i:asdict(d) for i,d in s.known.items()}
    r['success']=9 in s.known
except Exception as error:r['success']=False;r['error']=str(error);r['traceback']=traceback.format_exc()
finally:
    s.close();r['seconds']=time.monotonic()-start
    while not q.empty():
        e=q.get();r['events'].append([e[0],*([asdict(e[2])] if e[0]=='found' else e[1:])])
    Path(sys.argv[1]).write_text(json.dumps(r,ensure_ascii=False,indent=2,default=str),encoding='utf-8')
print(json.dumps({k:v for k,v in r.items() if k not in ('devices','events')},ensure_ascii=False))
sys.exit(0 if r.get('success') else 1)
