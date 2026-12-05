#!/usr/bin/env python3
"""Independent PTY peer for GUI acceptance. No physical ports or vendor requests.

Fixtures use the shipped register tables. All frames and mutations are recorded.
This simulates a device; it does not establish physical hardware compatibility.
"""
import argparse, binascii, json, os, pty, select, socket, struct, time, tty
from pathlib import Path

def crc16(data):
    crc = 65535
    for byte in data:
        crc ^= byte
        for _ in range(8): crc = (crc >> 1) ^ (0xa001 if crc & 1 else 0)
    return crc

def mb(data):
    return bytes(data) + struct.pack('<H', crc16(data))

def sc(ident, status, data=b''):
    frame = bytes([ident, len(data)+2, status]) + bytes(data)
    return b'\xff\xff' + frame + bytes([255-(sum(frame)&255)])

class Peer:
    def __init__(self, folder, assets, tcp=None):
        self.folder = folder
        self.folder.mkdir(parents=True, exist_ok=True)
        self.log = (folder/'wire.jsonl').open('a', buffering=1)
        if tcp:
            self.connection=socket.create_connection((tcp,3333))
            self.connection.setsockopt(socket.IPPROTO_TCP,socket.TCP_NODELAY,1)
            self.master=self.connection.fileno()
            self.port='/dev/ttyS4'
        else:
            self.master, self.slave = pty.openpty()
            tty.setraw(self.slave)
            self.port = os.ttyname(self.slave)
        os.set_blocking(self.master, False)
        (folder/'port.txt').write_text(self.port)
        self.devices = {}
        fixtures = [(1,'sc',3,0,0,9,3), (2,'sc',3,0,0,9,4), (9,'sc',0,0,1,5,35), (3,'pwm',25,30,0,51,0), (4,'modbus',20,0,1,20,5)]
        for ident, protocol, major, minor, endian, model, variant in fixtures:
            name = {'sc':'setup.log','pwm':'setup_pwm.log','modbus':'setup_modbus.log'}[protocol]
            rows = (assets/name).read_text(encoding='gbk').splitlines()
            memory = bytearray(2048)
            active = False
            for row in rows:
                fields = [s.strip() for s in row.split(',')]
                if row == '[内存]': active = 'header'; continue
                if row.startswith('['): active = False; continue
                if active == 'header':
                    try: a,b,c,d = map(int, fields[:4])
                    except ValueError: continue
                    active = a==major and b<=minor<=c and d in (255,endian)
                    continue
                if active and len(fields)>=9:
                    try:
                        addr,width,value = int(fields[0]),int(fields[2]),int(fields[3])
                        if protocol=='modbus': addr*=2; width*=2
                        memory[addr:addr+width] = (value & ((1<<(8*width))-1)).to_bytes(width,'big' if endian and protocol!='modbus' else 'little')
                    except ValueError: pass
            device = dict(id=ident, protocol=protocol, memory=memory, endian=endian, pending=[], position=2047 if protocol!='pwm' else 512, target=2047, torque=0)
            self.devices[ident] = device
            if protocol=='sc': memory[:9]=bytes([major,minor,endian,model,variant,ident,4,0,1])
            elif protocol=='pwm': memory[:4]=bytes([model,minor,major,ident])
            else:
                memory[:8]=struct.pack('<HHHH',major*100+minor,model*100+variant,2026,12)
                memory[20:26]=struct.pack('<HHH',ident,2,500)
        self.boot = None
        self.boot_phase = None
        self.firmware = bytearray()
        self.reads = 0
        self.buf = bytearray()
        self.controls = {}
        self.snapshot()
        self.event('ready', port=self.port, fixtures=[list(x) for x in fixtures])

    def event(self, kind, **extra):
        self.log.write(json.dumps(dict(time=time.time(),kind=kind,**extra),ensure_ascii=False)+'\n')

    def snapshot(self):
        data = {str(k): {a:(v.hex() if isinstance(v,bytearray) else v) for a,v in d.items() if a!='pending'} for k,d in self.devices.items()}
        temp = self.folder/'state.tmp'
        temp.write_text(json.dumps(data))
        temp.replace(self.folder/'state.json')

    def feedback(self, d):
        memory=d['memory']; protocol=d['protocol']; status=int(self.controls.get('status',0)); moving=int(self.controls.get('moving',1))
        position=d['position']; target=d['target']
        if protocol=='sc':
            endian='>' if d['endian'] else '<'
            values=struct.pack(endian+'HHHBB',position,0x8000|25,123,120,36)+bytes([0,status,moving])+struct.pack(endian+'HHH',target,88,75)
            memory[56:73]=values
        elif protocol=='pwm':
            values=struct.pack('<HHHHBBBBHH',position,25,123,target,36,120,88,0,moving,75)
            memory[170:186]=values
        else:
            memory[512:532]=struct.pack('<HhHhHHHHhH',status,position,65511,123,120,36,moving,88,target,75)

    def write(self,d,addr,data,deferred=False):
        self.event('write',id=d['id'],protocol=d['protocol'],address=addr,data=data.hex(),deferred=deferred)
        if deferred: d['pending'].append((addr,data)); return
        protocol=d['protocol']; offset=addr*2 if protocol=='modbus' else addr
        d['memory'][offset:offset+len(data)]=data
        start={'sc':41,'pwm':162,'modbus':128}[protocol]
        if addr==start and len(data)>=(3 if protocol=='sc' else 2):
            pair=data[1:3] if protocol=='sc' else data[:2]
            value=int.from_bytes(pair,'big' if d['endian'] and protocol!='modbus' else 'little')
            if protocol=='sc' and value&32768: value=-(value&32767)
            elif protocol=='modbus' and value&32768: value-=65536
            d['target']=value; d['position']=value
        if addr=={'sc':40,'pwm':160,'modbus':129}[protocol]: d['torque']=int.from_bytes(data,'little')
        idaddr={'sc':5,'pwm':3,'modbus':10}[protocol]
        if addr==idaddr:
            new=int.from_bytes(data,'little')
            if new != d['id']:
                self.devices.pop(d['id']); d['id']=new; self.devices[new]=d
        self.snapshot()

    def reply(self,data,reading=False):
        if self.controls.get('silent'): return
        if reading:
            self.reads+=1
            every=self.controls.get('drop_every',0)
            if every and self.reads%every==0:
                self.event('dropped'); return
            if self.controls.get('bad_checksum'):
                data=data[:-1]+bytes([data[-1]^1])
        os.write(self.master,data)
        self.event('rx',hex=data.hex())

    def packet(self, frame):
        self.event('tx',hex=frame.hex())
        if frame.startswith(b'\xff\xff'):
            if sum(frame[2:])&255 !=255: raise AssertionError('App sent invalid SC checksum')
            ident,cmd=frame[2],frame[4]; params=frame[5:-1]
            d=self.devices.get(ident)
            if cmd in (8,13):
                self.boot='pwm' if cmd==13 else 'sc'; self.boot_phase='start' if cmd==13 else 'magic'; self.firmware=bytearray(); self.event('boot',mode=self.boot); return
            if cmd==0x83:
                addr,width=params[:2]
                for index in range(2,len(params),width+1):
                    target=self.devices.get(params[index])
                    if target: self.write(target,addr,params[index+1:index+1+width])
                return
            if cmd==5:
                for target in ([d] if d else self.devices.values()):
                    for addr,data in target['pending']: self.write(target,addr,data)
                    target['pending']=[]
                if ident!=254 and d: self.reply(sc(ident,0))
                return
            if not d or d['protocol']=='modbus': return
            self.feedback(d)
            if cmd==2:
                addr,count=params; self.reply(sc(ident,int(self.controls.get('packet_status',0)),d['memory'][addr:addr+count]),True)
            elif cmd in (3,4):
                self.write(d,params[0],params[1:],cmd==4)
                if params[0] in self.controls.get('drop_write_addresses',[]): self.event('dropped_write_ack',address=params[0])
                else: self.reply(sc(ident,0))
            else: self.reply(sc(ident,0))
        else:
            if crc16(frame[:-2])!=int.from_bytes(frame[-2:],'little'): return
            ident,cmd=frame[:2]; d=self.devices.get(ident)
            if not d or d['protocol']!='modbus': return
            if cmd==65:
                self.boot='modbus'; self.boot_phase='magic'; self.firmware=bytearray(); self.event('boot',mode=self.boot); return
            addr=int.from_bytes(frame[2:4],'big')
            if cmd==3:
                self.feedback(d); count=int.from_bytes(frame[4:6],'big'); raw=d['memory'][addr*2:(addr+count)*2]
                data=b''.join(raw[i:i+2][::-1] for i in range(0,len(raw),2))
                self.reply(mb(bytes([ident,3,len(data)])+data),True)
            elif cmd in (6,16):
                raw=frame[4:6] if cmd==6 else frame[7:-2]
                data=b''.join(raw[i:i+2][::-1] for i in range(0,len(raw),2))
                self.write(d,addr,data); self.reply(mb(frame[:6]))

    def run(self):
        while True:
            try: self.controls=json.loads((self.folder/'controls.json').read_text())
            except (FileNotFoundError,ValueError): pass
            ready,_,_=select.select([self.master],[],[],.02)
            if not ready: continue
            try: self.buf.extend(os.read(self.master,65536))
            except OSError: time.sleep(.1); continue
            while self.buf:
                if self.buf.startswith(b'\xff\xff'): self.boot=None
                if self.boot:
                    size={'magic':5,'start':1,'blocks':70}[self.boot_phase]
                    if len(self.buf)<size: break
                    frame=bytes(self.buf[:size]); del self.buf[:size]
                    if self.boot_phase=='magic':
                        assert frame==b'1fBVA'
                        self.boot_phase='start'
                    elif self.boot_phase=='start':
                        assert frame==b'\x01'
                        self.boot_phase='blocks'
                    elif size==70:
                        assert frame[0]^frame[1]==255
                        assert binascii.crc_hqx(frame[:64],0)==int.from_bytes(frame[67:69],'big')
                        self.firmware.extend(frame[3:67]); (self.folder/'firmware-received.bin').write_bytes(self.firmware)
                    self.event('firmware',hex=frame.hex(),size=size)
                    time.sleep(float(self.controls.get('firmware_delay',0)))
                    self.reply(b'\x00\x00\x00\x00\x00\x06\x00' if self.boot=='pwm' else b'\x06')
                    if size==70 and frame[69]==4: self.boot=None
                    continue
                if self.buf.startswith(b'\xff\xff'):
                    if len(self.buf)<4: break
                    size=self.buf[3]+4
                else:
                    if len(self.buf)<2: break
                    cmd=self.buf[1]
                    if cmd==65: size=4
                    elif cmd in (3,6): size=8
                    elif cmd==16:
                        if len(self.buf)<7: break
                        size=self.buf[6]+9
                    else: del self.buf[0]; continue
                if len(self.buf)<size: break
                frame=bytes(self.buf[:size]); del self.buf[:size]; self.packet(frame)

if __name__=='__main__':
    p=argparse.ArgumentParser(); p.add_argument('folder',type=Path); p.add_argument('assets',type=Path); p.add_argument('--tcp'); a=p.parse_args()
    Peer(a.folder,a.assets,a.tcp).run()
