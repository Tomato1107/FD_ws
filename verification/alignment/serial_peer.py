"""Fault injection around the independent PTY device, used only by GUI tests."""
import importlib.util,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
path=ROOT/'ubuntu/releases/0.1.3-native-candidate/evidence/serial_peer.py'
spec=importlib.util.spec_from_file_location('independent_peer',path);module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
class Peer(module.Peer):
    sample_index=0
    def write(self,d,addr,data,deferred=False):
        if addr==40 and d['id'] in self.controls.get('ignore_torque_ids',[]):
            self.event('ignored_torque',id=d['id'],address=addr,data=data.hex());return
        super().write(d,addr,data,deferred)
    def packet(self,frame):
        if (self.controls.get('drop_torque_reads') and frame.startswith(b'\xff\xff')
                and frame[4]==2 and frame[5]==40 and frame[6]==1):
            self.event('dropped_torque_read',hex=frame.hex());return
        super().packet(frame)
    def feedback(self,d):
        positions=self.controls.get('positions')
        if positions:
            d['position']=positions[self.sample_index%len(positions)];self.sample_index+=1
        super().feedback(d)
if __name__=='__main__':
    Peer(Path(sys.argv[1]),ROOT/'ubuntu/FD_ubuntu/assets').run()
