# Execute only pure original instructions; no FD process or serial device is opened.
# Usage: python <script> <FD.exe> [result.json]
import sys,struct,pathlib,json,hashlib
import pefile
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import *
source=pathlib.Path(sys.argv[1]).resolve()
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[3]))
from FD_python.firmware import FirmwareMode,SerialSettings,UploadOptions,upload

class Peer:
 def __init__(self,replies):self.replies=list(replies);self.writes=[];self.current=SerialSettings(115200,0,50)
 def settings(self):return self.current
 def configure(self,value):self.current=value
 def boot_command(self,*args):pass
 def set_dtr(self,*args):pass
 def set_rts(self,*args):pass
 def clear_rx(self):pass
 def read_byte(self):return 67
 def delay(self,*args):pass
 def exchange(self,data,pwm):
  self.writes.append(bytes(data).hex())
  if not self.replies:raise TimeoutError('scripted timeout')
  return self.replies.pop(0)

assert hashlib.sha256(source.read_bytes()).hexdigest() == "8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a", "Unexpected FD.exe hash"
pe=pefile.PE(str(source)); image=pe.get_memory_mapped_image()
u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(0x400000,(len(image)+4095)&~4095);u.mem_write(0x400000,image);u.mem_map(0x1000000,0x50000)
obj,crc,buf,adapter,serial,handshake,stack,sentinel=0x1000000,0x1001000,0x1002000,0x1025000,0x1026000,0x1028000,0x1040000,0x104fff0
state={}
def ret(argc,value=0):
 s=u.reg_read(UC_X86_REG_ESP);r=struct.unpack('<I',u.mem_read(s,4))[0];u.reg_write(UC_X86_REG_EAX,value&0xffffffff);u.reg_write(UC_X86_REG_ESP,s+4+argc*4);u.reg_write(UC_X86_REG_EIP,r)
def hook(_u,address,size,unused):
 if address==0x40ea10:
  s=u.reg_read(UC_X86_REG_ESP);count,p=struct.unpack('<II',u.mem_read(s+4,8));state['writes'].append(bytes(u.mem_read(p,count)).hex());ret(2,state['replies'].pop(0) if state['replies'] else -1)
 elif address==0x411160:ret(1)
 elif address==0x40eaf0:ret(0,115200)
 elif address==0x411200:ret(0)
 elif address==0x41b8e9:state['error']=True;ret(3)
 elif address==0x418f84:ret(1,1)
 elif address==0x415640:ret(2,500000)
 elif address==0x43a68e:ret(0)
u.hook_add(UC_HOOK_CODE,hook)
def run(addr,this,args):
 u.reg_write(UC_X86_REG_ECX,this);u.reg_write(UC_X86_REG_ESP,stack);u.mem_write(stack,struct.pack('<'+'I'*(1+len(args)),sentinel,*args));u.emu_start(addr,sentinel,count=10000000);assert u.reg_read(UC_X86_REG_EIP)==sentinel
run(0x411d50,crc,[])
u.mem_write(obj+524,struct.pack('<I',buf));u.mem_write(obj+1712,struct.pack('<I',crc));u.mem_write(obj+516,struct.pack('<I',adapter));u.mem_write(adapter+8,struct.pack('<I',serial));u.mem_write(serial+1044,struct.pack('<I',0))
results=[]
for mode in range(4):
 for binary in (0,1):
  for length in (1,65,64*257):
   n=(length+63)//64
   for scenario in ('ack','nak_first','bad_second','timeout_start'):
    prefix=[] if mode==1 else [67]
    responses=prefix+[67]+[6]*n
    if scenario=='nak_first': responses=prefix+[67,21]+[6]*n
    if scenario=='bad_second':responses=prefix+[67,0]+[6]*max(0,n-1)
    if scenario=='timeout_start':responses=[]
    state={'writes':[],'replies':list(responses),'error':False}
    u.mem_write(obj+576,struct.pack('<IIII',binary,int(mode==3),n,mode if mode<3 else 0));u.mem_write(buf,struct.pack('<H',length)+bytes(i%256 for i in range(length))+b'\xff'*64);u.mem_write(handshake,b'ABV1f' if mode==3 else b'1fBVA')
    run(0x40ec00,obj,[handshake,5])
    peer=Peer(responses)
    try:
     upload(peer,bytes(i%256 for i in range(length)),UploadOptions(mode=list(FirmwareMode)[mode],binary=bool(binary)))
     status='ok'
    except (OSError,TimeoutError):status='error'
    assert status==('error' if state['error'] else 'ok'),(mode,binary,length,scenario,'status')
    assert state['writes']==peer.writes,(mode,binary,length,scenario,state['writes'][:4],peer.writes[:4])
    results.append({'mode':mode,'binary':binary,'length':length,'scenario':scenario,'writes':len(state['writes']),'status':'error' if state['error'] else 'ok'})
report={'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'original_function':'0x40EC00 plus original frame/CRC routines','engine':'Unicorn 2.1.4 x86-32','python_module':'FD_python/firmware.py','cases':len(results),'matched':len(results),'outbound_exchanges_compared':sum(r['writes'] for r in results),'modes':['Bus','PWM','Modbus','Open'],'lengths':[1,65,16448],'scenarios':['ACK','NAK then ACK','unexpected byte','initial timeout'],'stubbed':['bootloader preparation','UART exchange with scripted replies','progress/window/error UI','serial setting restoration','security cookie check'],'limits':'Upload-loop machine-code differential test; no hardware or GUI runtime.', 'results':results}
encoded=json.dumps(report,ensure_ascii=False,indent=2)
if len(sys.argv)>2: pathlib.Path(sys.argv[2]).write_text(encoded+'\n',encoding='utf-8')
print(encoded)
