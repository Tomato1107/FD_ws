"""Compare actual three-platform catalog and register conversion implementations."""
import json,sys,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'windows'))
from FD_python.catalog import Catalog
from FD_python.protocol import Protocol

def snapshot():
    output=[]
    for protocol in Protocol:
        for english in (False,True):
            c=Catalog.desktop(protocol,english)
            profiles=[]
            for p in c.profiles:
                registers=[]
                for r in p.registers:
                    conversions=[]
                    for v in [r.min,r.default,r.max,-32768,-1,0,1,32768,65535]:
                        if v is None:continue
                        for endian in (0,1):
                            try:
                                b=r.encode_bytes(v,protocol,endian);decoded=r.decode_bytes(b,protocol,endian);b=list(b)
                            except ValueError:b,decoded=None,None
                            conversions.append([v,endian,b,decoded])
                    registers.append([r.address,r.name,r.width,r.default,r.sign_bit,r.region,r.access,r.min,r.max,conversions])
                profiles.append([p.major,p.minor_start,p.minor_end,p.endian,registers])
            output.append(dict(protocol=protocol.value,english=english,models=[list(vars(m).values()) for m in c.models],
                profiles=profiles,debug=[[list(v) if isinstance(v,tuple) else v for v in vars(d).values()] for d in c.debug]))
    return output

def difference(a,b,path='root'):
    if type(a)!=type(b):return path,a,b
    if isinstance(a,dict):
        if a.keys()!=b.keys():return path,a.keys(),b.keys()
        pairs=((k,a[k],b[k]) for k in a)
    elif isinstance(a,list):
        if len(a)!=len(b):return path+'.length',len(a),len(b)
        pairs=((i,x,y) for i,(x,y) in enumerate(zip(a,b)))
    else:return None if a==b else (path,a,b)
    for k,x,y in pairs:
        diff=difference(x,y,f'{path}.{k}')
        if diff:return diff

if __name__=='__main__':
    expected=snapshot()
    for exe in sys.argv[1:3]:
        observed=json.loads(subprocess.check_output([exe],text=True))
        diff=difference(expected,observed)
        assert diff is None,(exe,diff)
    counts=[dict(protocol=c['protocol'],english=c['english'],models=len(c['models']),profiles=len(c['profiles']),
                 registers=sum(len(p[4]) for p in c['profiles']),conversions=sum(len(r[9]) for p in c['profiles'] for r in p[4])) for c in expected]
    print(json.dumps(dict(result='PASS',implementations=['Ubuntu Rust','Windows Rust actual core','Windows Python'],cases=counts),indent=2))
