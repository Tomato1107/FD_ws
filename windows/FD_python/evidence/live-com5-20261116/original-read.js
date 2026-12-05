const r={kind:'Original FD.exe native SC functions with real COM5; harness constructs private objects; no UI actions',events:[],reads:[]};
const base=Process.getModuleByName('FD.exe').base;
const addr=x=>base.add(x-0x400000);
const native=(a,ret,args)=>new NativeFunction(addr(a),ret,args,'thiscall');
const k=Process.getModuleByName('kernel32.dll');
const create=new NativeFunction(k.getExportByName('CreateFileW'),'pointer',['pointer','uint','uint','pointer','uint','uint','pointer'],'stdcall');
const close=new NativeFunction(k.getExportByName('CloseHandle'),'bool',['pointer'],'stdcall');
const sleep=new NativeFunction(k.getExportByName('Sleep'),'void',['uint'],'stdcall');
const error=new NativeFunction(k.getExportByName('GetLastError'),'uint',[],'stdcall');
let handle=ptr(-1);let hooks=[];const serial=Memory.alloc(0x41c);const servo=Memory.alloc(32);const start=Date.now();
function hex(p,n){return Array.from(new Uint8Array(p.readByteArray(n))).map(b=>b.toString(16).padStart(2,'0')).join('');}
try{
  native(0x415660,'pointer',['pointer'])(serial);
  native(0x416110,'pointer',['pointer'])(servo);
  servo.add(8).writePointer(serial);servo.add(5).writeU8(1);servo.add(12).writeU8(41);
  handle=create(Memory.allocUtf16String('\\\\.\\COM5'),0xc0000000,0,ptr(0),3,0,ptr(0));
  if(handle.equals(ptr(-1)))throw Error('Open COM5 failed '+error());
  serial.add(1048).writePointer(handle);
  native(0x415530,'uint',['pointer','uint','int','int'])(serial,1000000,0,25);
  for(const [a,direction]of [[0x415410,'tx'],[0x4153d0,'rx']])hooks.push(Interceptor.attach(addr(a),{onEnter(args){this.buf=args[0];this.n=args[1].toUInt32();this.started=Date.now();},onLeave(value){const n=value.toUInt32();r.events.push({direction,ms:this.started-start,duration_ms:Date.now()-this.started,requested:this.n,count:n,hex:n&&n<=256?hex(this.buf,n):''});}}));
  const read=native(0x415db0,'int',['pointer','int','int','pointer','uint']);
  function get(address,count){const data=Memory.alloc(count);const t=Date.now();const n=read(servo,9,address,data,count);const value={address,count,n,ms:t-start,duration_ms:Date.now()-t,status:servo.add(6).readU8(),hex:hex(data,Math.max(0,n))};r.reads.push(value);if(n!==count)throw Error('Original read incomplete '+JSON.stringify(value));return value.hex;}
  r.identity=get(0,9);if(!r.identity.startsWith('0005010523'))throw Error('Unexpected device identity');
  r.before={eprom:get(0,40),default:get(78,6)};r.sram=get(40,27);
  for(let i=0;i<100;i++){get(56,17);sleep(10);}
  r.after={eprom:get(0,40),default:get(78,6)};r.persistent_memory_unchanged=JSON.stringify(r.before)===JSON.stringify(r.after);r.success=true;
}catch(e){r.success=false;r.error=String(e);r.stack=e.stack;}
finally{for(const h of hooks)h.detach();if(!handle.equals(ptr(-1))){r.closed=close(handle);serial.add(1048).writePointer(ptr(-1));}}
const {events,reads,...summary}=r;send({type:'summary',...summary,read_count:reads.length,event_count:events.length});for(let i=0;i<reads.length;i+=20)send({type:'reads',offset:i,items:reads.slice(i,i+20)});for(let i=0;i<events.length;i+=25)send({type:'events',offset:i,items:events.slice(i,i+25)});
