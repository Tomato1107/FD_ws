# Execute only pure original instructions; no FD process or serial device is opened.
# Usage: python <script> <FD.exe> <Rust comparison executable> [result.json]
import sys, struct, random, subprocess, hashlib, json, pathlib
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ECX, UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EAX

source = pathlib.Path(sys.argv[1]).resolve()
assert hashlib.sha256(source.read_bytes()).hexdigest() == "8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a", "Unexpected FD.exe hash"
rust = pathlib.Path(sys.argv[2]).resolve()
pe = pefile.PE(str(source))
image = pe.get_memory_mapped_image()
u = Uc(UC_ARCH_X86, UC_MODE_32)
u.mem_map(0x400000, (len(image)+0xfff)&~0xfff)
u.mem_write(0x400000, image)
u.mem_map(0x1000000, 0x40000)
stack, sentinel = 0x1030000, 0x103fff0
obj, crc_obj, buf, out = 0x1000000, 0x1001000, 0x1002000, 0x1023000

def run(address, this, args):
    u.reg_write(UC_X86_REG_ECX, this)
    u.reg_write(UC_X86_REG_ESP, stack)
    u.mem_write(stack, struct.pack('<'+'I'*(len(args)+1), sentinel, *args))
    u.reg_write(UC_X86_REG_EIP, address)
    u.emu_start(address, sentinel, count=100000)
    assert u.reg_read(UC_X86_REG_EIP) == sentinel
    return u.reg_read(UC_X86_REG_EAX)

run(0x411d50, crc_obj, [])
assert bytes(u.mem_read(crc_obj, 7)) == bytes.fromhex('00000000211000')
u.mem_write(obj+524, struct.pack('<I', buf))
u.mem_write(obj+1712, struct.pack('<I', crc_obj))
rng = random.Random(0xfd1985)
cases = []
for open_ in (0, 1):
    for binary in (0, 1):
        for seq in (0, 1, 2, 127, 254, 255):
            for length in (1, 2, 61, 62, 63, 64):
                for last in (0, 1):
                    cases.append((bytes(rng.randrange(256) for _ in range(length)), seq, binary, open_, last))
inputs = ''.join(f'{data.hex()} {seq} {binary} {open_} {last}\n' for data,seq,binary,open_,last in cases)
result = subprocess.run([str(rust)], input=inputs, text=True, capture_output=True, check=True)
lines = result.stdout.splitlines()
assert len(lines) == len(cases), (len(lines), len(cases))
examples = []
for i, ((data,seq,binary,open_,last), line) in enumerate(zip(cases,lines)):
    block = 1 + i % 7
    contents = bytes([0xff])*(64*7)
    u.mem_write(buf, struct.pack('<H',64*7)+contents)
    u.mem_write(buf+2+(block-1)*64, data)
    run(0x40e930, obj, [out,block,seq,4 if last else 6,binary,open_])
    original = bytes(u.mem_read(out,70))
    actual = bytes.fromhex(line)
    assert original == actual, (i, original.hex(), actual.hex())
    if i in (0, 143, 144, 287):
        examples.append({'payload':data.hex(), 'sequence':seq, 'binary':binary, 'open':open_, 'last':last, 'frame':original.hex()})
report = {
    'source':str(source), 'sha256':hashlib.sha256(source.read_bytes()).hexdigest(),
    'original_functions_executed':['0x411D50','0x411D10','0x411C50','0x40E930'],
    'engine':'Unicorn 2.1.4 x86-32', 'rust_module':'FD_ubuntu/src/firmware.rs',
    'cases':len(cases), 'matched':len(cases), 'bytes_compared':len(cases)*70,
    'dimensions':{'open':[False,True], 'binary':[False,True], 'sequence':[0,1,2,127,254,255], 'payload_length':[1,2,61,62,63,64], 'last':[False,True], 'block_index':'1 through 7'},
    'limits':'Pure original machine-code routines only; no original GUI, UART, device, or vendor HTTP execution.',
    'examples':examples,
}
encoded=json.dumps(report,ensure_ascii=False,indent=2)
if len(sys.argv)>3: pathlib.Path(sys.argv[3]).write_text(encoded+"\n",encoding="utf-8")
print(encoded)
