const r={kind:'Original FD.exe native SC motion functions with real COM5; harness constructs private objects; no UI actions',events:[],reads:[]};
const base=Process.getModuleByName('FD.exe').base;
const addr=x=>base.add(x-0x400000);
const native=(a,ret,args)=>new NativeFunction(addr(a),ret,args,'thiscall');
const k=Process.getModuleByName('kernel32.dll');
const create=new NativeFunction(k.getExportByName('CreateFileW'),'pointer',['pointer','uint','uint','pointer','uint','uint','pointer'],'stdcall');
const close=new NativeFunction(k.getExportByName('CloseHandle'),'bool',['pointer'],'stdcall');
const sleep=new NativeFunction(k.getExportByName('Sleep'),'void',['uint'],'stdcall');
const error=new NativeFunction(k.getExportByName('GetLastError'),'uint',[],'stdcall');
let handle=ptr(-1);let hooks=[];let restore=null;let sent=false;let read;let restoreMotion=null;const serial=Memory.alloc(0x41c);const servo=Memory.alloc(32);const start=Date.now();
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
  read=native(0x415db0,'int',['pointer','int','int','pointer','uint']);
  function get(address,count){const data=Memory.alloc(count);const t=Date.now();const n=read(servo,9,address,data,count);const value={address,count,n,ms:t-start,duration_ms:Date.now()-t,status:servo.add(6).readU8(),hex:hex(data,Math.max(0,n))};r.reads.push(value);if(n!==count)throw Error('Original read incomplete '+JSON.stringify(value));return value.hex;}
  r.identity=get(0,9);if(!r.identity.startsWith('0005010523'))throw Error('Unexpected device identity');
  r.before={eprom:get(0,40),default:get(78,6)};r.sram=get(40,27);
  const toBytes=h=>h.match(/../g).map(v=>parseInt(v,16));const be=(b,o)=>(b[o]<<8)|b[o+1];
  const ep=toBytes(r.before.eprom),sr=toBytes(r.sram);const low=be(ep,9)+10,high=be(ep,11)-10;restore=be(sr,2);restoreMotion=[9,restore,sr[1],be(sr,6),be(sr,4)];r.original_motion=restoreMotion;
  const initial=toBytes(get(56,17));const current=be(initial,0);
  if(sr[0]!==1||servo.add(6).readU8()!==0||initial[6]<45||initial[6]>90||initial[7]>=50||Math.abs(current-restore)>20)throw Error('Motion precondition failed');
  const targets=[restore+8,restore-8,restore];if(!targets.every(t=>t>=low&&t<=high&&Math.abs(t-current)<=20))throw Error('Targets outside small-motion window');
  r.targets=targets;r.original_target=restore;r.motion=[];const move=native(0x4161a0,'int',['pointer','int','int','int','int','int']);
  for(const target of targets){sent=true;const t=Date.now();const ok=move(servo,9,target,0,100,0);r.motion.push({target,ok,ms:t-start,duration_ms:Date.now()-t});if(ok!==1)throw Error('Original motion not acknowledged');
    for(let i=0;i<20;i++){const b=toBytes(get(56,17));const position=be(b,0);if(servo.add(6).readU8()!==0||b[6]<45||b[6]>90||b[7]>=50||position<low||position>high||Math.abs(position-current)>=30)throw Error('Motion guard failed');sleep(50);}}

  r.after={eprom:get(0,40),default:get(78,6)};r.persistent_memory_unchanged=JSON.stringify(r.before)===JSON.stringify(r.after);r.success=true;
}catch(e){r.success=false;r.error=String(e);r.stack=e.stack;}
finally{if(sent&&restore!==null){try{r.restore_ack=native(0x4161a0,'int',['pointer','int','int','int','int','int'])(servo,...restoreMotion);sleep(300);const p=Memory.alloc(2);r.restore_read_count=read(servo,9,42,p,2);r.restored_target=p.readU8()*256+p.add(1).readU8();if(r.restore_ack!==1||r.restore_read_count!==2||r.restored_target!==restore)throw Error('Failed to confirm restored target');}catch(e){r.restore_error=String(e);r.success=false;}}for(const h of hooks)h.detach();if(!handle.equals(ptr(-1))){r.closed=close(handle);serial.add(1048).writePointer(ptr(-1));}}
const {events,reads,...summary}=r;send({type:'summary',...summary,read_count:reads.length,event_count:events.length});for(let i=0;i<reads.length;i+=20)send({type:'reads',offset:i,items:reads.slice(i,i+20)});for(let i=0;i<events.length;i+=25)send({type:'events',offset:i,items:events.slice(i,i+25)});
