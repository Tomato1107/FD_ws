"""Original bilingual Win32 dialogs with independent Python event handlers."""
from pathlib import Path
import ctypes as C
import math
import queue
import sys
import traceback
import winreg
import win32gui as gui
import win32con as con
from .win32ui import *
from . import graphics, action_messages, parameters
from .file_dialog import file_dialog, parameter_settings, firmware_settings
from .protocol import Protocol, WriteMode, ports
from .firmware import FirmwareMode
from .formats import FirmwareImage, ParameterFile
from .device import Motion
from .recording import Recording
from .config_store import Source
from .worker import Worker, Connection, Sequence

WORKER_READY = con.WM_APP + 1

CURVES = [1239,1257,1240,1241,1242,1243,1244,1267]
RATES = [1000000,500000,250000,256000,128000,115200,76800,57600,56000,38400,19200,14400,9600,4800]

def initial_english():
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,r'Software\FD') as key:
            return str(winreg.QueryValueEx(key,'Langu')[0]) == '1'
    except OSError:
        return C.windll.kernel32.GetUserDefaultLangID() != 2052

def status_text(status,english,multiline=False):
    labels = [en if english else zh for bit,zh,en in [(1,'过压/欠压','Voltage'),(4,'过热','Heat'),(8,'过流','Current'),(32,'过载','Load'),(2,'传感器出错','Sensor')] if status & bit]
    if not labels: return 'Normal' if english else '通信正常'
    return ('\r\n'.join(labels)+'\r\n') if multiline else ' '.join(labels)

class Native:
    def __init__(self,english=None,worker=None):
        self.en = initial_english() if english is None else english
        self.worker = worker if worker is not None else Worker()
        self.main = 0; self.pages = []; self.tab = 0
        self.ready = False; self.dispatching = False; self.closing = False
        self.connected = self.busy = self.searching = self.moving = self.uploading = False
        self.selected = None; self.devices = []; self.protocols = {}; self.values = {}
        self.torque_state = None
        self.register = None; self.protocol = Protocol.SC; self.mode = WriteMode.NORMAL
        self.allow_defaults = False; self.sequence = None; self.testing = False
        self.firmware = None; self.firmware_name = ''; self.hex_mode = FirmwareMode.BUS; self.hex_enabled = False
        self.recorder = None; self.record_count = 0; self.record_limit = 0
        self.pending_motion = None; self.pending_scan_selection = None; self.pending_import = None; self.popup = False; self.online_popup = False; self.pending_action = None
        self.samples = []; self.position_scale = 1; self.progress = (0,100)
        self.checking_catalogs = False; self.catalog_messages = []; self.callback_errors = []
        self.callback = DLGPROC(self.dialog_proc)
        self.plot_callback = self.plot_proc; self.progress_callback = self.progress_proc
        self.plot_old = self.progress_old = None
    def say(self,zh,en): return en if self.en else zh
    def info(self,message,error=False):
        gui.MessageBox(self.main,str(message),'FD Python',con.MB_OK | (con.MB_ICONERROR if error else con.MB_ICONINFORMATION))
    def online_info(self,message,error):
        gui.MessageBox(self.main,str(message),self.say('在线检测','Online detection'),16 if error else 48)
    def action_info(self,result,firmware=False):
        body,title,flags=result
        gui.MessageBox(self.pages[2 if firmware else 1],body,title,flags)
    def confirm(self,message):
        return gui.MessageBox(self.main,message,'FD Python',con.MB_YESNO|con.MB_ICONQUESTION|con.MB_DEFBUTTON2)==con.IDYES
    def create(self,show=True):
        init_controls()
        self.main = create_dialog(130,self.en,0,self.callback)
        gui.SetWindowText(self.main,'FT SCServo Debug V1.9.8.5')
        icon = gui.LoadImage(0,str(Path(__file__).parent/'assets/fd.ico'),con.IMAGE_ICON,0,0,con.LR_LOADFROMFILE|con.LR_DEFAULTSIZE)
        self.icon = icon
        send(self.main,con.WM_SETICON,0,icon); send(self.main,con.WM_SETICON,1,icon)
        tabs = item(self.main,1010)
        for i,label in enumerate(['Debug','Programming','Upgrade'] if self.en else ['调试','编程','升级']):
            tab = TCITEM(mask=1,text=label); send(tabs,0x133e,i,C.addressof(tab))
        for i,rid in enumerate([131,103,129]):
            h = create_dialog(rid,self.en,tabs,self.callback); self.pages.append(h)
            r = gui.GetClientRect(h); gui.MoveWindow(h,0,30,r[2],r[3],True)
            gui.ShowWindow(h,con.SW_SHOW if i==0 else con.SW_HIDE)
        combo(self.main,1174,ports()); combo(self.main,1173,RATES,5)
        combo(self.main,1177,['NONE','ODD','EVEN']); combo(self.main,1180,['简体中文','English'],int(self.en))
        text(self.main,1298,'25'); si(self.main,1298,0xc5,3)
        columns(item(self.main,1172),[(self.say('ID号','ID'),40),(self.say('型号','Modle'),110)])
        d,p,f = self.pages
        torque_control = item(d,1169)
        gui.SetWindowLong(torque_control,con.GWL_STYLE,(gui.GetWindowLong(torque_control,con.GWL_STYLE)&~15)|6)
        self.show_torque_state(None)
        for ident,value in {1258:0,1259:2047,1263:0,1264:0,1282:0,1283:1023,1284:2500,1286:4,1294:20,1288:0,1289:0,1290:0,1292:'record.txt',1295:0}.items(): text(d,ident,value)
        for ident in [1165,1167,1168,1077,1170,1247,1172]: text(d,ident,0)
        text(d,1166,'0.0 V'); text(d,1173,self.say('通信超时','Timeout'))
        for ident in [1224,1239,1240,1241]: check(d,ident,True)
        for ident in [1257,1267]: gui.ShowWindow(item(d,ident),con.SW_HIDE)
        for ident,lo,hi,pos in [(1105,0,4095,2047),(1261,8,64,8),(1262,0,2000,0)]:
            si(d,ident,0x407,0,lo); si(d,ident,0x408,0,hi); si(d,ident,0x405,1,pos)
        for ident in [1258,1263,1264,1282,1283,1284,1288,1289,1290]: si(d,ident,0xc5,5)
        si(d,1259,0xc5,6)
        for ident in [1286,1294]: si(d,ident,0xc5,4)
        path = Path('record.txt')
        try:
            rows=max(0,len(path.read_bytes().splitlines())-1) if path.is_file() else 0
        except OSError:
            rows=0
        text(d,1295,rows)
        self.plot_old = gui.SetWindowLong(item(d,1250),con.GWL_WNDPROC,self.plot_callback)
        columns(item(p,1276),[(self.say('地址','Address'),60),(self.say('内存','Memory'),160),(self.say('数值','Value'),80),(self.say('存储区域','Area'),80),(self.say('读写','R/W'),80)])
        text(p,1031,self.say('通信超时','Timeout'))
        self.progress_old = gui.SetWindowLong(item(f,1121),con.GWL_WNDPROC,self.progress_callback)
        self.ready = True; self.update_enabled()
        if hasattr(self.worker, 'set_wakeup'):
            target = self.main
            self.worker.set_wakeup(lambda: gui.PostMessage(target,WORKER_READY,0,0))
        U.SetTimer(self.main,1,33,None)
        gui.ShowWindow(self.main,con.SW_SHOW if show else con.SW_HIDE)
        if show: gui.UpdateWindow(self.main)
        return self.main
    def post(self,name,*args): self.worker.post(name,*args)
    def queue(self,name,*args):
        if self.busy or self.closing: return
        if name == 'write' and self.selected:
            try: parameters.write_plan(self.protocol,self.selected,*args)
            except ValueError as error: self.info(str(error),True); return
        self.popup = name in ['online_firmware','config_source','import_catalog']
        self.online_popup = name == 'online_firmware'
        if self.online_popup:
            self.firmware = None; self.firmware_name = ''; text(self.pages[2],1266,self.say('正在查询在线固件…','Checking online firmware…'))
        if name == 'update_catalog': self.checking_catalogs = True; self.catalog_messages = []
        self.moving = name == 'move'; self.uploading = name == 'upload'
        if self.uploading: self.progress=(0,100); self.invalidate_progress()
        self.worker.cancel.clear(); self.post(name,*args); self.pending_action=name; self.busy=True; self.update_enabled()
    def select_device_row(self,index):
        if self.closing or not self.connected or not 0<=index<len(self.devices): return
        ident=self.devices[index].id
        if self.searching:
            self.pending_scan_selection=ident
            self.worker.request_scan_selection(ident)
        elif not self.busy:
            self.queue('select',ident)
        else: return
        text(self.main,1178,f'Select ID:{ident}' if self.en else f'选中ID:{ident}')
    def show_torque_state(self,state):
        self.torque_state=state
        value=2 if state is None else int(state)
        if si(self.pages[0],1169,0xf0) != value: si(self.pages[0],1169,0xf1,value)
    def clear_device(self):
        self.show_torque_state(None); self.samples.clear(); self.invalidate_plot()
        self.pending_motion = None; self.pending_scan_selection=None; self.selected=None; self.register=None; self.values.clear()
        self.sequence=None; self.testing=False; self.stop_recording()
        text(self.pages[1],1277,''); text(self.pages[1],1280,'--'); text(self.pages[1],1031,self.say('通信超时','Timeout'))
        si(self.pages[1],1276,0x1009)
    def update_enabled(self):
        if not self.pages: return
        h=self.main; d,p,f=self.pages; idle=not self.busy; ready=self.connected and self.selected is not None and idle
        enabled(h,1172,idle or self.searching); enabled(h,1010,not self.uploading)
        for ident in [1173,1174,1177,1298]: enabled(h,ident,not self.connected and idle)
        enabled(h,1175,idle); enabled(h,1176,idle or self.searching)
        text(h,1175,self.say('关闭','Close') if self.connected else self.say('打开','Open'))
        text(h,1176,self.say('停止','Stop') if self.searching else self.say('搜索','Search'))
        enabled(d,1225,idle and self.mode==WriteMode.DEFERRED)
        enabled(d,1285,idle and self.sequence is not False); enabled(d,1287,idle and self.sequence is not True)
        for ident in [1260,1169]: enabled(d,ident,idle)
        enabled(d,1105,idle or self.moving); enabled(d,1291,idle or self.recorder is not None); enabled(d,1293,self.recorder is None)
        text(d,1285,self.say('停止','Stop') if self.sequence is True else self.say('扫描','Sweep'))
        text(d,1287,self.say('停止','Stop') if self.sequence is False else self.say('步进','Setp'))
        for ident in [1222,1223]: enabled(d,ident,self.protocol==Protocol.SC)
        for ident in [1070,1067,1068,1069,1321]: enabled(p,ident,idle and (ident!=1321 or self.protocol!=Protocol.PWM))
        r = self.selected.profile.register(self.register) if self.selected and self.register is not None else None
        writable = bool(r and (r.writable() or (r.default_only() and self.allow_defaults)))
        for ident in [1277,1278]: enabled(p,ident,ready and writable)
        enabled(f,1260,idle or self.testing); enabled(f,1122,idle); enabled(f,1124,idle)
        enabled(f,1123,(self.connected and self.firmware is not None and idle) or self.uploading)
        text(f,1123,self.say('取消','Cancel') if self.uploading else self.say('升级固件','Upgrade'))
        text(f,1260,self.say('停止','Stop') if self.testing else self.say('测试','Test'))
    def motion(self):
        d=self.pages[0]; return Motion(number(d,1259),number(d,1258),number(d,1263),number(d,1264))
    def sync_ids(self):
        if not self.selected: return []
        return [d.id for d in self.devices if self.protocols[d.id]==Protocol.SC and d.endian==self.selected.endian and d.debug==self.selected.debug]
    def switch_page(self,index):
        if index not in range(3) or index==self.tab: return
        try: self.post('page',index)
        except Exception:
            si(self.main,1010,0x130c,self.tab)
            raise
        self.stop_recording(); self.sequence=None; self.testing=False; self.pending_motion=None; self.tab=index
        for i,h in enumerate(self.pages): gui.ShowWindow(h,con.SW_SHOW if i==index else con.SW_HIDE)
        self.update_enabled()
    def command(self,h,ident,notification):
        if self.closing: return
        d,p,f=self.pages
        if h==self.main:
            if ident==1174 and notification==7:
                si(h,ident,0x14b); combo(h,ident,ports())
            elif ident==1175 and notification==0:
                if self.connected: self.queue('close')
                else:
                    self.queue('open',Connection(get(h,1174),number(h,1173),max(0,si(h,1177,0x147)),number(h,1298),Protocol.SC,self.en))
            elif ident==1176 and notification==0 and self.connected:
                if self.searching: self.worker.cancel.set()
                else:
                    self.clear_device(); self.devices.clear(); self.protocols.clear(); si(h,1172,0x1009)
                    self.searching=True; self.queue('scan',0,253)
            elif ident==1180 and notification==1:
                en=si(h,ident,0x147)==1
                with winreg.CreateKey(winreg.HKEY_CURRENT_USER,r'Software\FD') as key: winreg.SetValueEx(key,'Langu',0,winreg.REG_SZ,'1' if en else '0')
                self.info(self.say('语言将在下次启动生效。','Language takes effect after restart.'))
            return
        if h==d:
            if ident in [1169,1260,1225,1285,1287] and not (self.connected and self.selected): return
            if notification==0:
                if ident in [1222,1223,1224]:
                    self.mode={1222:WriteMode.DEFERRED,1223:WriteMode.SYNC,1224:WriteMode.NORMAL}[ident]
                    for r in [1222,1223,1224]: check(h,r,r==ident)
                    self.update_enabled()
                elif ident==1169:
                    requested=not bool(self.torque_state)
                    self.show_torque_state(self.torque_state)
                    self.queue('torque',requested,self.mode,self.sync_ids())
                elif ident==1260:
                    motion=self.motion(); si(h,1105,0x405,1,motion.position)
                    self.queue('move',motion,self.mode,self.sync_ids())
                elif ident==1225: self.queue('action')
                elif ident in [1285,1287]:
                    if self.sequence is not None: self.queue('stop')
                    else:
                        alternate=ident==1285; delay=number(h,1284 if alternate else 1294)
                        if delay<=0: raise ValueError(self.say('延时必须大于0','Delay must be positive'))
                        seq=Sequence(self.motion(),number(h,1282),number(h,1283),number(h,1286),delay,alternate,self.mode,self.sync_ids())
                        self.sequence=alternate; self.queue('sequence',seq)
                    self.update_enabled()
                elif ident==1291:
                    if self.recorder: self.stop_recording()
                    else:
                        seconds=number(h,1290)
                        if seconds<0: raise ValueError('时间不能为负数 / Time must not be negative')
                        self.recorder=Recording.open(Path(get(h,1292)),self.en); self.record_count=0; self.record_limit=seconds*20
                        text(h,ident,self.say('停止','Stop')); self.post('poll',True,50)
                    self.update_enabled()
                elif ident==1293:
                    path=Path(get(h,1292))
                    if self.confirm(str(path)+'\n'+self.say('清空这个采集文件？此操作不可撤销。','Empty this recording file? This cannot be undone.')):
                        path.write_bytes(b''); text(h,1295,0)
                elif ident in CURVES: self.invalidate_plot()
            elif ident in [1288,1289] and notification==0x300: self.invalidate_plot()
        elif h==p:
            if ident in [1070,1067,1068,1069,1321,1278] and not (self.connected and self.selected): return
            if notification!=0: return
            if ident==1070:
                path=file_dialog(p,True,parameter_settings(self.protocol))
                if path: self.queue('export',path)
            elif ident==1067:
                path=file_dialog(p,False,parameter_settings(self.protocol))
                if path:
                    span=self.selected.profile.region_span('EPROM')
                    file=ParameterFile.decode(path.suffix,path.read_bytes(),span[0] if span else 0)
                    if self.confirm(str(path)+'\n'+self.say('载入参数到当前设备？','Load parameters into this device?')): self.queue('import',file)
            elif ident==1069: self.queue('online_parameters')
            elif ident==1068:
                if self.confirm(self.say('恢复参数可能改变ID和波特率，是否继续？','Restore parameters? This may change ID and baud rate.')): self.queue('restore')
            elif ident==1321:
                if self.confirm(self.say('确认当前位置为中位并校准？','Calibrate the current position as center?')): self.queue('calibrate')
            elif ident==1278 and self.register is not None:
                value=number(h,1277); register=self.selected.profile.register(self.register)
                for limit,key in [(register.min,'below_minimum'),(register.max,'above_maximum')]:
                    if limit is not None and (value<limit if key=='below_minimum' else value>limit):
                        self.action_info(action_messages.message('parameter_write_'+key,self.en,register.name,limit)); return
                row_index=si(self.main,1172,0x100c,UP(-1).value,2)
                selected_row=row_index if row_index>=0 else None
                try: parameters.check_id_collision(self.protocol,self.selected,self.register,value,self.devices,selected_row)
                except ValueError as error:
                    if str(error).startswith('FD_DUPLICATE_ID'):
                        self.action_info(action_messages.message('parameter_write_duplicate_id',self.en)); return
                    raise
                self.queue('write',self.register,value,self.allow_defaults)
        elif h==f and notification==0:
            if ident==1122:
                path=file_dialog(f,False,firmware_settings(self.hex_mode if self.hex_enabled else None))
                if path:
                    self.firmware=None; self.firmware_name=''; text(h,1266,''); self.update_enabled()
                    self.firmware=FirmwareImage.decode(path.suffix,path.read_bytes(),self.hex_mode); self.firmware_name=str(path)
                    text(h,1266,f'{path}\r\n{self.firmware.mode.value} · {len(self.firmware.data)} bytes'); self.update_enabled()
            elif ident==1123:
                if self.uploading: self.worker.cancel.set()
                elif self.firmware and self.confirm(self.firmware_name+'\n'+self.say('确认固件适用于当前设备并开始升级？','Confirm firmware matches this device and start upgrade?')): self.queue('upload',self.firmware)
            elif ident==1124: self.online_firmware('')
            elif ident==1260 and self.connected and self.selected:
                if self.testing and self.busy:
                    self.worker.cancel.set(); self.testing=False; self.update_enabled()
                else:
                    self.testing=not self.testing; self.queue('communication',self.testing)
            elif ident==1264: self.queue('clear_statistics')
    def online_firmware(self,prefix):
        if self.selected is None: text(self.pages[2],1266,self.say('请选择舵机！','Please select the servo!'))
        else: self.queue('online_firmware',prefix)
    def stop_recording(self):
        if self.recorder:
            text(self.pages[0],1295,self.recorder.rows); self.recorder.close(); self.recorder=None
        if self.pages: text(self.pages[0],1291,self.say('导出','Export'))
    def select_register(self,index):
        if self.selected and 0<=index<len(self.selected.profile.registers):
            r=self.selected.profile.registers[index]; self.register=r.address; p=self.pages[1]
            text(p,1280,r.name); text(p,1277,self.values.get(r.address,''))
            text(p,1278,self.say('保存','Save') if r.region in ['EPROM','EPROM1','DEFAULT','INFO'] else self.say('设置','Set'))
        self.update_enabled()
    def render_devices(self):
        h=item(self.main,1172); send(h,0x1009)
        for i,d in enumerate(self.devices):
            row(h,i,[d.id,d.name])
            if self.selected and d.id==self.selected.id: selected_row(h,i)
    def render_parameters(self):
        h=item(self.pages[1],1276); send(h,0x1009)
        if self.selected:
            for i,r in enumerate(self.selected.profile.registers): row(h,i,[r.address,r.name,'—',r.region,self.say('读写','RW') if r.writable() else self.say('默认','Default') if r.default_only() else self.say('只读','RO')])
    def update_parameter_values(self):
        if self.selected:
            for i,r in enumerate(self.selected.profile.registers): cell(item(self.pages[1],1276),i,2,self.values.get(r.address,'—'))
    def invalidate_plot(self): gui.InvalidateRect(item(self.pages[0],1250),None,False)
    def invalidate_progress(self): gui.InvalidateRect(item(self.pages[2],1121),None,False)

    def feedback(self,f):
        d=self.pages[0]
        for ident,index in [(1168,0),(1247,1),(1167,2),(1077,3),(1170,4),(1165,5),(1172,7)]:
            v=f.values[index]; text(d,ident,int(v) if v is not None and math.isfinite(v) else '—')
        v=f.values[6]; text(d,1166,f'{v:.1f} V' if v is not None and math.isfinite(v) else '—')
        text(d,1173,status_text(f.status,self.en))
        values=list(f.values[:7])+[f.goal_speed]
        values=[float('nan') if v is None else v for v in values]
        values[5]*=10; values[6]*=10
        if self.selected:
            values[0]*=self.selected.debug.position_scale; values[1]*=self.selected.debug.position_scale
            for i in [3,7]:
                if math.isfinite(values[i]): values[i]=math.trunc(values[i]*self.selected.debug.speed_scale/10)
        for i in range(2,8): values[i]=2000+2*values[i]
        self.samples.append(values)
        if len(self.samples)>20000: del self.samples[:1000]
        self.invalidate_plot()
        if self.recorder:
            if f.raw_csv is None:
                self.stop_recording(); self.info(self.say('反馈字段不足，采集已停止','Incomplete feedback; recording stopped'),True)
            else:
                try:
                    self.recorder.append(f.raw_csv); self.record_count+=1; text(d,1295,self.recorder.rows)
                    if self.record_limit and self.record_count>=self.record_limit: self.stop_recording()
                except Exception:
                    self.stop_recording(); raise
    def drain(self):
        if self.closing:
            if self.worker.finished.is_set():
                if hasattr(self.worker, 'set_wakeup'): self.worker.set_wakeup(None)
                U.KillTimer(self.main,1); gui.DestroyWindow(self.main)
            return
        while True:
            try: event=self.worker.events.get_nowait()
            except queue.Empty: break
            name,*args=event
            d,p,f=self.pages
            if name=='opened': self.connected=True
            elif name=='closed':
                self.connected=False; self.clear_device(); self.devices.clear(); self.protocols.clear(); si(self.main,1172,0x1009)
            elif name=='found':
                protocol,device=args; self.protocols[device.id]=protocol
                existing=next((i for i,d in enumerate(self.devices) if d.id==device.id),None)
                if existing is None:
                    row(item(self.main,1172),len(self.devices),[device.id,device.name]);self.devices.append(device)
                else:
                    self.devices[existing]=device;cell(item(self.main,1172),existing,1,device.name)
            elif name=='device':
                self.show_torque_state(None); self.samples.clear(); self.invalidate_plot()
                protocol,device=args; self.stop_recording(); self.pending_motion=None; self.firmware=None; self.firmware_name=''
                text(f,1266,''); self.protocol=protocol
                self.hex_mode={Protocol.SC:FirmwareMode.BUS,Protocol.PWM:FirmwareMode.PWM,Protocol.MODBUS:FirmwareMode.MODBUS}[protocol]
                self.register=None; self.values.clear(); maximum=4095//max(1,device.debug.position_scale)
                text(d,1259,maximum//2); si(d,1105,0x408,0,maximum); si(d,1105,0x405,1,maximum//2)
                if protocol!=Protocol.SC:
                    self.mode=WriteMode.NORMAL; check(d,1224,True); check(d,1222,False); check(d,1223,False)
                self.position_scale=max(1,device.debug.position_scale); self.protocols[device.id]=protocol
                self.devices=[device if x.id==device.id else x for x in self.devices]
                if not any(x.id==device.id for x in self.devices): self.devices.append(device)
                self.selected=device
                index=next(i for i,d in enumerate(self.devices) if d.id==device.id)
                if index>=si(self.main,1172,0x1004): row(item(self.main,1172),index,[device.id,device.name])
                else: cell(item(self.main,1172),index,1,device.name)
                selected_row(item(self.main,1172),index); self.render_parameters()
            elif name=='torque_state': self.show_torque_state(args[0])
            elif name=='device_cleared': self.clear_device()
            elif name=='id_changed':
                old,new=args; self.devices=[x for x in self.devices if x.id!=old]; self.protocols.pop(old,None); self.render_devices()
            elif name=='connection_settings':
                baud,parity=args; index=si(self.main,1173,0x158,UP(-1).value,str(baud))
                if index>=0: si(self.main,1173,0x14e,index)
                si(self.main,1177,0x14e,parity)
            elif name=='scan_progress':
                count=0 if args[0]==253 else args[0]+1
                text(self.main,1178,f'Ping ID:{count} Servo...' if self.en else f'正在查找 ID:{count} ...')
            elif name=='feedback': self.feedback(args[0])
            elif name=='parameter_status': text(p,1031,self.say('通信超时','Timeout') if args[0] is None else status_text(args[0],self.en,True))
            elif name=='parameter_timeout': text(p,1031,self.say('通信超时','Timeout'))
            elif name=='parameters': self.values=dict(args[0]); self.update_parameter_values()
            elif name=='firmware_message': text(f,1266,args[0])
            elif name=='firmware':
                self.firmware,self.firmware_name,description=args; text(f,1266,description)
            elif name=='parameter_file': self.pending_import=tuple(args)
            elif name=='progress':
                progress=tuple(args)
                if progress!=self.progress:
                    self.progress=progress;self.invalidate_progress()
            elif name=='communication_stats':
                text(f,1263,''.join(f'ID:{s.id}  {s.last_us:.0f} us   {self.say("超时","Timeout")}:{s.failures}  {s.kbps:.2f} kb/s\r\n' for s in args[0]))
            elif name=='sequence_stopped': self.sequence=None
            elif name=='notice':
                message=args[0]
                if self.checking_catalogs: self.catalog_messages.append(message)
                if self.tab==1: text(p,1031,message)
                text(self.main,1178,message)
            elif name=='done':
                ok,message=args; self.busy=False; self.moving=False; self.uploading=False
                if self.searching:
                    self.searching=False
                if self.checking_catalogs:
                    self.checking_catalogs=False
                    if not ok: text(self.main,1178,self.say('在线配置更新失败，使用本地配置','Online catalog unavailable; using local catalog'))
                popup=self.popup; self.popup=False; online=self.online_popup; self.online_popup=False
                action=self.pending_action; self.pending_action=None
                original=action_messages.outcome(action,ok,self.en,message)
                if original: self.action_info(original,action=='upload')
                if ok:
                    if message: text(self.main,1178,message)
                    if popup and message:
                        if online: self.online_info(message,False)
                        else: self.info(message)
                else:
                    self.sequence=None; self.testing=False
                    if online: self.online_info(message,True)
                    elif original is None: self.info(message,True)
            elif name=='error':
                text(d,1173,self.say('通信超时','Timeout')); self.stop_recording(); self.info(args[0],True)
        if not self.busy and self.pending_scan_selection is not None:
            ident=self.pending_scan_selection;self.pending_scan_selection=None
            # Keep a click that raced the final probe and the UI completion message.
            if self.connected and not self.worker.cancel.is_set() and (self.selected is None or self.selected.id!=ident):
                self.queue('select',ident)
        if not self.busy and self.pending_import:
            file,name=self.pending_import; self.pending_import=None
            if self.confirm(name+'\n'+self.say('载入参数到当前设备？','Apply parameters to this device?')): self.queue('import',file)
        if not self.busy and self.tab==0 and self.pending_motion:
            motion=self.pending_motion; self.pending_motion=None
            if self.connected and self.selected: self.queue('move',motion,self.mode,self.sync_ids())
        self.update_enabled()
        if self.sequence is not None and not self.busy:
            try: motion=self.motion()
            except ValueError: pass
            else: self.post('sequence_update',motion,self.mode,self.sync_ids())
    def keyboard(self,msg):
        if self.closing or msg.message!=con.WM_KEYDOWN: return False
        ctrl=U.GetKeyState(con.VK_CONTROL)<0; shift=U.GetKeyState(con.VK_SHIFT)<0; key=msg.wParam
        if ctrl and key==ord('N'): self.queue('config_source',Source.CURRENT_DIRECTORY); return True
        if ctrl and key==ord('M'): self.queue('import_catalog',Path.cwd()); return True
        if self.tab==0 and ctrl and key==ord('S'):
            for ident in [1257,1267]: gui.ShowWindow(item(self.pages[0],ident),con.SW_SHOW)
            return True
        if self.tab==1 and ctrl and key==ord('D'):
            self.allow_defaults=not self.allow_defaults; self.update_enabled(); return True
        if self.tab==1 and ctrl and key==ord('B'):
            if self.connected and self.selected: self.queue('backup')
            return True
        if key==con.VK_RETURN and not shift and self.tab in [0,1]:
            ident=1260 if self.tab==0 else 1278
            if gui.IsWindowEnabled(item(self.pages[self.tab],ident)): self.command(self.pages[self.tab],ident,0); return True
        if self.tab==2 and not ctrl:
            if key in [ord('B'),ord('R'),ord('M')]:
                self.hex_mode={ord('B'):FirmwareMode.BUS,ord('R'):FirmwareMode.PWM,ord('M'):FirmwareMode.MODBUS}[key]
                self.hex_enabled=True; return True
            if key in [ord('T'),ord('U'),ord('Y')] and gui.GetClassName(msg.hwnd)!='Edit':
                self.online_firmware(chr(key).lower()); return True
        return False
    def close(self):
        if self.closing: return
        if self.busy and not self.confirm(self.say('操作仍在进行。取消并关闭？','An operation is running. Cancel and close?')): return
        self.closing=True; self.worker.cancel.set(); self.worker.shutdown.set(); self.post('shutdown'); self.stop_recording()
        for ident in [1010,1172,1173,1174,1175,1176,1177,1180,1298]: enabled(self.main,ident,False)
        text(self.main,1178,self.say('等待当前操作安全结束…','Waiting for the current operation to finish…'))
    def dialog_proc(self,h,msg,w,l):
        if msg==con.WM_INITDIALOG: return 1
        if msg==con.WM_DESTROY and h==self.main:
            gui.PostQuitMessage(0); return 1
        if not self.ready: return 0
        if msg==con.WM_CTLCOLORSTATIC and h==self.pages[0] and gui.GetDlgCtrlID(l) in [1165,1166,1167,1168,1077,1170,1247,1172]:
            gui.SetTextColor(w,0x800000); gui.SetBkMode(w,1); return gui.GetSysColorBrush(15)
        if self.dispatching: return 0
        self.dispatching=True
        try:
            if msg==con.WM_COMMAND:
                ident=w&0xffff
                if ident!=con.IDCANCEL: self.command(h,ident,(w>>16)&0xffff)
                return 1
            if msg==con.WM_NOTIFY:
                hdr=C.cast(l,C.POINTER(NMHDR)).contents; code=C.c_int32(hdr.code).value
                if h==self.main and hdr.id==1010 and code==-551: self.switch_page(si(h,1010,0x130b))
                elif h==self.main and hdr.id==1172 and code==-2:
                    n=C.cast(l,C.POINTER(NMLISTVIEW)).contents
                    self.select_device_row(n.row)
                elif h==self.pages[1] and hdr.id==1276 and code==-3:
                    n=C.cast(l,C.POINTER(NMLISTVIEW)).contents
                    if n.row>=0:
                        self.select_register(n.row)
                        editor=item(h,1277)
                        if gui.IsWindowEnabled(editor):
                            gui.SetFocus(editor); send(editor,0xb1,0,-1)
                elif code==-101:
                    n=C.cast(l,C.POINTER(NMLISTVIEW)).contents
                    if n.row>=0 and n.new&2 and not n.old&2:
                        if h==self.main and hdr.id==1172: self.select_device_row(n.row)
                        elif h==self.pages[1] and hdr.id==1276: self.select_register(n.row)
                return 0
            if msg in [con.WM_HSCROLL,con.WM_VSCROLL] and h==self.pages[0] and l:
                if gui.GetDlgCtrlID(l)==1105:
                    text(h,1259,send(l,0x400))
                    if self.connected and self.selected:
                        motion=self.motion()
                        if self.busy and self.moving: self.pending_motion=motion
                        elif not self.busy: self.queue('move',motion,self.mode,self.sync_ids())
                else: self.invalidate_plot()
                return 1
            if msg in (con.WM_TIMER,WORKER_READY) and h==self.main: self.drain(); return 1
            if msg==con.WM_CLOSE and h==self.main: self.close(); return 1
        except Exception as exc:
            self.callback_errors.append(traceback.format_exc()); self.info(str(exc),True)
        finally: self.dispatching=False
        return 0
    def plot_proc(self,h,msg,w,l):
        if msg==con.WM_ERASEBKGND: return 1
        if msg==con.WM_PAINT:
            dc,paint=gui.BeginPaint(h)
            try:
                d=self.pages[0]
                def val(ident):
                    try: return number(d,ident)
                    except ValueError: return 0
                graphics.draw_plot(dc,gui.GetClientRect(h),self.samples,[checked(d,i) for i in CURVES],max(0,si(d,1262,0x400)),max(1,si(d,1261,0x400)),val(1288),val(1289),self.position_scale)
            except Exception: self.callback_errors.append(traceback.format_exc())
            finally: gui.EndPaint(h,paint)
            return 0
        return gui.CallWindowProc(self.plot_old,h,msg,w,l)
    def progress_proc(self,h,msg,w,l):
        if msg==con.WM_ERASEBKGND: return 1
        if msg==con.WM_PAINT:
            dc,paint=gui.BeginPaint(h)
            try: graphics.draw_progress(dc,gui.GetClientRect(h),*self.progress)
            except Exception: self.callback_errors.append(traceback.format_exc())
            finally: gui.EndPaint(h,paint)
            return 0
        return gui.CallWindowProc(self.progress_old,h,msg,w,l)
    def run(self,offline=False):
        self.create()
        if not offline: self.queue('update_catalog',self.en)
        msg=W.MSG()
        while True:
            result=U.GetMessageW(C.byref(msg),None,0,0)
            if result==0: break
            if result<0: raise C.WinError(C.get_last_error())
            try: handled=self.keyboard(msg)
            except Exception as exc: self.info(str(exc),True); handled=True
            if not handled and not U.IsDialogMessageW(self.pages[self.tab],C.byref(msg)) and not U.IsDialogMessageW(self.main,C.byref(msg)):
                U.TranslateMessage(C.byref(msg)); U.DispatchMessageW(C.byref(msg))
        if self.icon: gui.DestroyIcon(self.icon)

def run():
    import argparse
    parser=argparse.ArgumentParser(description='FD independent Python implementation')
    parser.add_argument('--language',choices=['zh','en']); parser.add_argument('--offline',action='store_true')
    parser.add_argument('--self-test',metavar='REPORT_JSON')
    parser.add_argument('--scan-check',nargs=3,metavar=('PORT','BAUD','REPORT_JSON'),help='Read-only search through own hidden controls; closes port after report')
    args=parser.parse_args()
    if args.scan_check:
        from .validation import scan_check
        port,baud,output=args.scan_check
        scan_check(port,int(baud),output,args.language=='en')
        return
    if args.self_test:
        from .validation import smoke
        smoke(args.self_test)
        return
    app=Native(None if args.language is None else args.language=='en')
    app.run(args.offline)
