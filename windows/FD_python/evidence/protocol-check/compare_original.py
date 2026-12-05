"""Differential frame tests against isolated original x86 machine code, no UART."""
import sys, struct, pathlib, hashlib, json, random
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ECX, UC_X86_REG_ESP, UC_X86_REG_EAX, UC_X86_REG_EIP
source = pathlib.Path(sys.argv[1]).resolve()
assert hashlib.sha256(source.read_bytes()).hexdigest() == '8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a', 'Unexpected FD.exe hash'
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[3]))
from FD_python.protocol import sc_frame,sc_sync_frame,modbus_read_frame,modbus_write_single_frame,modbus_write_frame
pe = pefile.PE(str(source)); image = pe.get_memory_mapped_image()
u = Uc(UC_ARCH_X86, UC_MODE_32)
u.mem_map(0x400000, (len(image)+4095)&~4095); u.mem_write(0x400000,image)
u.mem_map(0x1000000, 0x50000)
obj, vtable, buf, idsbuf, stack, sentinel = 0x1000000,0x1001000,0x1002000,0x1003000,0x1040000,0x104fff0
writebyte, writebuf, noop, readbuf = 0x1030000,0x1030010,0x1030020,0x1030030
writes = bytearray()
def ret(argc,value=0):
    s=u.reg_read(UC_X86_REG_ESP); r=struct.unpack('<I',u.mem_read(s,4))[0]
    u.reg_write(UC_X86_REG_EAX,value&0xffffffff);u.reg_write(UC_X86_REG_ESP,s+4+argc*4);u.reg_write(UC_X86_REG_EIP,r)
def hook(_u,address,size,unused):
    s=u.reg_read(UC_X86_REG_ESP)
    if address==writebyte:
        b=struct.unpack('<I',u.mem_read(s+4,4))[0]&255; writes.append(b); ret(1,1)
    elif address==writebuf:
        p,n=struct.unpack('<II',u.mem_read(s+4,8)); writes.extend(u.mem_read(p,n) if n else b'');ret(2,n)
    elif address==noop: ret(0,1)
u.hook_add(UC_HOOK_CODE,hook)
def run(address,args):
    u.reg_write(UC_X86_REG_ECX,obj);u.reg_write(UC_X86_REG_ESP,stack)
    u.mem_write(stack,struct.pack('<'+'I'*(len(args)+1),sentinel,*args))
    u.emu_start(address,sentinel,count=1000000); assert u.reg_read(UC_X86_REG_EIP)==sentinel
    return u.reg_read(UC_X86_REG_EAX)
def reset(sc=True):
    writes.clear();u.mem_write(obj,bytes(1024));u.mem_write(obj,struct.pack('<I',vtable))
    u.mem_write(vtable,struct.pack('<IIIII',*([writebyte,writebuf,readbuf,noop,noop] if sc else [noop,noop,writebuf,readbuf,noop])))
cases=[]; rng=random.Random(0xfd1985)
for id in (0,1,127,253,254):
    for op in (1,5,6,8,9,11,13):
        reset();run(0x415b00,[id,0,0,0,op]);cases.append((f'sc {id} {op} -',bytes(writes)))
    for count in (1,2,7,17,64,128,252):
        address=0 if count>128 else 40;data=bytes(rng.randrange(256) for _ in range(count));u.mem_write(buf,data)
        for op in (3,4):
            reset();run(0x415b00,[id,address,buf,len(data),op]);cases.append((f'sc {id} {op} {bytes([address]).hex()+data.hex()}',bytes(writes)))
    if id<254:
        for count in (1,2,17,253):
            reset();u.mem_write(buf,bytes([count]));run(0x415b00,[id,0,buf,1,2]);cases.append((f'sc {id} 2 00{count:02x}',bytes(writes)))
for width,count in ((1,1),(1,125),(2,83),(7,31),(64,3),(250,1)):
    ids=bytes(range(count));data=bytes(rng.randrange(256) for _ in range(width));reset();u.mem_write(buf,data);u.mem_write(idsbuf,ids)
    run(0x415bc0,[idsbuf,count,0,buf,width]);cases.append((f'sync {ids.hex()} 0 {data.hex()}',bytes(writes)))
for id in (0,1,100,247):
    for address in (0,128,512,65500):
        for fc,count in ((3,1),(3,29),(6,1),(16,1),(16,2),(16,27)):
            if fc==3 and id==0: continue
            reset(False);data=bytes(rng.randrange(256) for _ in range(count*2));u.mem_write(buf,data)
            u.mem_write(obj+72,struct.pack('<BBHH',id,fc,address,count));u.mem_write(obj+80,struct.pack('<I',buf));run(0x414fb0,[])
            if fc==3: line=f'read {id} {address} {count}'
            elif fc==6: line=f'single {id} {address} {int.from_bytes(data,"little")}'
            else: line=f'multi {id} {address} {data.hex()}'
            cases.append((line,bytes(writes)))
def python_frame(line):
    items=line.split();kind=items[0]
    if kind=='sc':return sc_frame(int(items[1]),int(items[2]),b'' if items[3]=='-' else bytes.fromhex(items[3]))
    if kind=='sync':return sc_sync_frame(bytes.fromhex(items[1]),int(items[2]),bytes.fromhex(items[3]))
    if kind=='read':return modbus_read_frame(*map(int,items[1:]))
    if kind=='single':return modbus_write_single_frame(*map(int,items[1:]))
    if kind=='multi':return modbus_write_frame(int(items[1]),int(items[2]),bytes.fromhex(items[3]))
    raise ValueError(kind)
for line,expected in cases:
    got=python_frame(line)
    assert got==expected,(line,expected.hex(),got.hex())
report=json.dumps({'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'engine':'Unicorn 2.1.4 x86-32','original_functions':['0x415B00','0x415BC0','0x414FB0','0x414E50'],'python_module':'FD_python/protocol.py','cases':len(cases),'matched':len(cases),'bytes_compared':sum(len(b) for _,b in cases),'substituted':['Serial virtual read/write/clear/flush methods'], 'limits':'Original frame generator machine code only; no GUI, UART hardware, firmware or server execution.','examples':[{'input':line,'frame':expected.hex()} for line,expected in cases[:5]]},indent=2)
if len(sys.argv)>2:pathlib.Path(sys.argv[2]).write_text(report+'\n',encoding='utf-8')
print(report)
