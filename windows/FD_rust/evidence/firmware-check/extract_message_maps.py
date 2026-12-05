"""Extract MFC message maps and bounded handler disassembly without executing FD."""
import pefile, struct, json, pathlib, hashlib
root=pathlib.Path(__file__).resolve().parents[3]
p=pefile.PE(str(root/'FD1985-250729/FD.exe'))
def words(va,n): return struct.unpack('<'+'I'*n,p.get_data(va-0x400000,4*n))
dialogs=json.loads((root/'analysis/fd-20261115/resources/dialogs.json').read_text())
labels={}
for d in dialogs:
 if d['lang']==1033:
  for c in d['controls']: labels.setdefault(c['id'],[]).append({'dialog':d['id'],'text':c['text']})
maps=[]
for name,addr in [('debug',0x4539a4),('main',0x45400c),('app',0x4540d8),('parameters',0x4549b8),('firmware',0x4551e8),('progress',0x455668),('plot',0x455948)]:
 base,entries=words(addr,2); rows=[]
 for i in range(100):
  v=words(entries+i*24,6)
  if not any(v): break
  message,notification,start,end,signature,handler=v
  rows.append({'entry':hex(entries+i*24),'message':hex(message),'notification':hex(notification),'id':start,'id_end':end,'signature':hex(signature),'handler':hex(handler),'labels':labels.get(start,[])})
 maps.append({'class':name,'map':hex(addr),'base_map_getter':hex(base),'entries':rows})
out={'target_sha256':hashlib.sha256((root/'FD1985-250729/FD.exe').read_bytes()).hexdigest(),'record_layout':'32-bit MFC AFX_MSGMAP_ENTRY: message, code, first ID, last ID, signature, handler, 6 little-endian u32','maps':maps}
pathlib.Path(__file__).with_name('message-maps.json').write_text(json.dumps(out,ensure_ascii=False,indent=2),'utf-8')
print(f"Saved {sum(len(m['entries']) for m in maps)} entries in {len(maps)} maps")
