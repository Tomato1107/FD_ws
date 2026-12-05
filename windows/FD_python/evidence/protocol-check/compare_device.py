"""Execute original motion packers and feedback normalizer; stub serial/UI only."""
import pathlib,sys,struct,subprocess,hashlib,json,random
import pefile
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ECX,UC_X86_REG_ESP,UC_X86_REG_EAX,UC_X86_REG_EIP
source=pathlib.Path(sys.argv[1]).resolve()
assert hashlib.sha256(source.read_bytes()).hexdigest()=='8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a'
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[3]))
from FD_python.catalog import Catalog
from FD_python.device import Device,Motion,motion_payload,decode_feedback
from FD_python.protocol import Protocol
catalog=Catalog.embedded(Protocol.SC,False)
def python_results(lines):
 result=[]
 for line in lines:
  a=line.split(); protocol=[Protocol.SC,Protocol.PWM,Protocol.MODBUS][int(a[1])]; endian=int(a[2])
  if a[0]=='motion':
   d=Device(1,[3,20,endian,9,3],endian,'test',catalog.profile_for_endian(3,20,endian),catalog.debug_profile_for_endian(3,20,endian))
   address,data=motion_payload(protocol,d,Motion(*map(int,a[3:7])))
   result.append(f'{address} {data.hex()}')
  else:
   f=decode_feedback(protocol,endian,bytes.fromhex(a[3]),int(a[4]))
   result.append(','.join(map(str,f.values))+' | '+str(f.status)+' | '+str(f.goal_speed)+' | '+','.join(map(str,f.raw_csv)))
 return result
image=pefile.PE(str(source)).get_memory_mapped_image()
u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(0x400000,(len(image)+4095)&~4095);u.mem_write(0x400000,image);u.mem_map(0x1000000,0x50000)
obj,port,vtable,out,ids,stack,sentinel=0x1000000,0x1002000,0x1003000,0x1004000,0x1005000,0x1040000,0x104fff0
state={};noop=0x1030000

def ret(argc,value=0):
 s=u.reg_read(UC_X86_REG_ESP);r=struct.unpack('<I',u.mem_read(s,4))[0];u.reg_write(UC_X86_REG_EAX,value&0xffffffff);u.reg_write(UC_X86_REG_ESP,s+4+argc*4);u.reg_write(UC_X86_REG_EIP,r)
def hook(_u,address,size,unused):
 s=u.reg_read(UC_X86_REG_ESP)
 if address in (0x415ff0,0x416030):
  id,addr,p,n=struct.unpack('<IIII',u.mem_read(s+4,16));state['motion']=(addr,bytes(u.mem_read(p,n)));ret(4,1)
 elif address==0x415bc0:
  pids,count,addr,p,n=struct.unpack('<IIIII',u.mem_read(s+4,20));state['motion']=(addr,bytes(u.mem_read(p,n)));ret(5,1)
 elif address==0x4152d0:
  id,addr,value=struct.unpack('<III',u.mem_read(s+4,12));state['motion']=(addr,struct.pack('<H',value&65535));ret(3,1)
 elif address==0x415320:
  id,addr,p,n=struct.unpack('<IIII',u.mem_read(s+4,16));state['motion']=(addr,bytes(u.mem_read(p,n*2)));ret(4,1)
 elif address==0x415db0:
  id,addr,p,n=struct.unpack('<IIII',u.mem_read(s+4,16));data=state['feedback'][:n];u.mem_write(p,data);ret(4,len(data))
 elif address==0x401200:ret(0,1)
 elif address==noop:ret(0,1)
u.hook_add(UC_HOOK_CODE,hook)
def run(addr,this,args):
 u.reg_write(UC_X86_REG_ECX,this);u.reg_write(UC_X86_REG_ESP,stack);u.mem_write(stack,struct.pack('<'+'I'*(len(args)+1),sentinel,*[v&0xffffffff for v in args]));
 try: u.emu_start(addr,sentinel,count=1000000)
 except Exception:
  print('failed EIP',hex(u.reg_read(UC_X86_REG_EIP)),file=sys.stderr);raise
 assert u.reg_read(UC_X86_REG_EIP)==sentinel

cases=[]; expected=[]
for endian in (0,1):
 for position in (-30719,-1,0,1,30719):
  for acceleration in (0,20,255):
   for speed,torque in ((-456,-500),(0,0),(32767,1023)):
    for entry in (0x4161a0,0x416240,0x4162e0):
     u.mem_write(obj,bytes(4096));u.mem_write(obj+5,bytes([endian]));u.mem_write(obj+12,b'\x29');u.mem_write(ids,b'\x01\x02')
     encoded_speed=(-speed|0x8000) if speed<0 else speed;encoded_torque=(-torque|0x400) if torque<0 else torque
     args=[1,position,acceleration,encoded_speed,encoded_torque] if entry!=0x4162e0 else [ids,2,position,acceleration,encoded_speed,encoded_torque]
     run(entry,obj,args);cases.append(f'motion 0 {endian} {position} {acceleration} {speed} {torque}');expected.append(f"{state['motion'][0]} {state['motion'][1].hex()}")
for position in (-30719,-1,0,1,30719):
 for acceleration in (0,20,65535):
  for speed in (-32768,0,32767):
   run(0x413040,obj,[1,position,speed,acceleration]);cases.append(f'motion 2 0 {position} {acceleration} {speed} 0');expected.append(f"{state['motion'][0]} {state['motion'][1].hex()}")
result=python_results(cases)
for i,(want,got) in enumerate(zip(expected,result)): assert want==got,(cases[i],want,got)
assert len(result)==len(cases)
# Original SC/PWM feedback normalizer receives full deterministic bytes via serial stub.
feedback_cases=[];feedback_expected=[];rng=random.Random(1985)
for protocol in (0,1):
 for endian in (0,1):
  for index in range(32):
   data=bytes(rng.randrange(256) for _ in range(17 if protocol==0 else 16));state['feedback']=data
   u.mem_write(obj,bytes(4096));u.mem_write(port,struct.pack('<I',vtable)+bytes([0,endian,32])+bytes(64));u.mem_write(vtable,struct.pack('<IIIIII',noop,noop,noop,noop,noop,noop))
   u.mem_write(obj+1548,struct.pack('<I',port));u.mem_write(obj+1556,struct.pack('<I',port));u.mem_write(obj+1572,struct.pack('<HH',56,72 if protocol==0 else 71));u.mem_write(obj+1600,struct.pack('<I',1));u.mem_write(obj+1656,struct.pack('<I',protocol));u.mem_write(out,bytes(32));run(0x401490,obj,[out]);normalized=bytes(u.mem_read(out,17));w=lambda offset:struct.unpack_from('<h',normalized,offset)[0]
   values=[w(0),w(11),w(4),w(2),w(13),normalized[7],normalized[6]/10,normalized[10]]
   raw=[w(0),w(11),w(4),w(2),w(13),normalized[7],normalized[6],normalized[9]]
   feedback_cases.append(f'feedback {protocol} {endian} {data.hex()} 32');feedback_expected.append((values,w(15),raw))
result=python_results(feedback_cases)
for i,(want,got) in enumerate(zip(feedback_expected,result)):
 values,status,speed,raw=got.split(' | ');actual=(list(map(float,values.split(','))),float(speed),list(map(int,raw.split(','))))
 assert actual==want,(feedback_cases[i],want,actual)
print(json.dumps({'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'engine':'Unicorn 2.1.4 x86-32','implementation':'FD_python/device.py','motion_cases':len(cases),'motion_matched':len(cases),'feedback_cases':len(feedback_cases),'feedback_matched':len(feedback_cases),'original_functions':['0x4161A0','0x416240','0x4162E0','0x415AC0','0x413040','0x401490','0x411D70','0x411DC0'],'limits':'Original motion payload and feedback normalization code only. Serial reads/writes and locking stubbed; no hardware or GUI.'},indent=2))
