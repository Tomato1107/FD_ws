import hashlib
import json
from pathlib import Path

root = Path('/home/fdtest')
marks = json.loads((root/'ui-marks.json').read_text())
events = [json.loads(line) for line in (root/'peer/wire.jsonl').read_text().splitlines()]
results = []
for mark, command in [('final-backup',9), ('final-calibration-apply',11), ('final-restore-apply',6)]:
    packets = [bytes.fromhex(e['hex']) for e in events[marks[mark]:] if e['kind']=='tx']
    found = [p.hex() for p in packets if p[:3]==b'\xff\xff\x01' and p[4]==command and sum(p[2:])%256==255]
    assert found, (mark,command)
    results.append({'check':mark,'command':command,'packets':found,'result':'PASS'})
data=(root/'final-013-export.xdat').read_bytes()
assert data==(root/'final-013-export.snapshot').read_bytes()
cursor=0; segments=[]
while cursor<len(data):
    address,count=data[cursor:cursor+2];cursor+=2
    values=data[cursor:cursor+count];cursor+=count
    assert len(values)==count
    segments.append({'address':address,'length':count,'hex':values.hex()})
assert [(s['address'],s['length']) for s in segments]==[(0,40),(80,7)]
assert bytes.fromhex(segments[0]['hex'])[13]==67
results.append({'check':'export_segments_and_overwrite_cancel','segments':segments,'sha256':hashlib.sha256(data).hexdigest(),'result':'PASS'})
out=root/'evidence/final-wire-check.json'
out.write_text(json.dumps(results,indent=2))
print(json.dumps(results,indent=2))
