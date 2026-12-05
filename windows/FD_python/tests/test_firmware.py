import io
import json
from pathlib import Path
import threading
import time
import unittest
from collections import deque
from unittest.mock import patch
from FD_python.firmware import *
from FD_python.firmware import _read_bounded, _NoRedirect, _DeadlineResponse
from FD_python.protocol import Bus
from FD_python.tests.test_protocol import ScriptedPort


class Peer:
    def __init__(self,replies=(),ready=(67,)):
        self.replies=deque(replies);self.ready=deque(ready)
        self.saved=SerialSettings(115200,2,75);self.current=self.saved
        self.events=[];self.writes=[];self.cancel=None
    def settings(self):return self.current
    def configure(self,value):self.events.append(("configure",value));self.current=value
    def boot_command(self,mode,device_id):self.events.append(("boot",mode,device_id))
    def set_dtr(self,value):self.events.append(("dtr",value))
    def set_rts(self,value):self.events.append(("rts",value))
    def clear_rx(self):self.events.append(("clear",))
    def read_byte(self):return self.ready.popleft() if self.ready else None
    def delay(self,seconds):self.events.append(("delay",seconds))
    def exchange(self,data,pwm):
        self.writes.append((bytes(data),pwm))
        if self.cancel and len(data)==70:self.cancel.set()
        if not self.replies:raise TimeoutError("scripted timeout")
        response=self.replies.popleft()
        if isinstance(response,BaseException):raise response
        return response


class Response:
    def __init__(self,data,length=None):
        self.data=io.BytesIO(data);self.headers={} if length is None else {"Content-Length":str(length)}
        self.status=200
    def read1(self,size):return self.data.read(size)
    def __enter__(self):return self
    def __exit__(self,*args):pass


class FirmwareTests(unittest.TestCase):
    def test_crc_and_archived_original_machine_code_golden_examples(self):
        self.assertEqual(crc16_xmodem(b"123456789"),0x31c3)
        self.assertEqual(crc16_xmodem(bytes(range(64))),0x2bf5)
        path=Path(__file__).resolve().parents[2]/"FD_python/evidence/firmware-check/frame-results.json"
        evidence=json.loads(path.read_text())
        for case in evidence["examples"]:
            self.assertEqual(make_frame(bytes.fromhex(case["payload"]),case["sequence"],case["binary"],case["open"],case["last"]).hex(),case["frame"])
        with self.assertRaises(ValueError):make_frame(b"",1,True,False,True)
        with self.assertRaises(ValueError):make_frame(b"1"*65,1,True,False,True)

    def test_bus_nak_increments_sequence_and_restores(self):
        peer=Peer([1,1,21,6,6]);progress=[]
        upload(peer,bytes(range(65)),UploadOptions(),progress=lambda a,b:progress.append((a,b)))
        self.assertEqual([x[0] for x in peer.writes[:2]],[b"1fBVA",b"\x01"])
        frames=[x[0] for x in peer.writes[2:]]
        self.assertEqual([frame[0] for frame in frames],[1,2,3])
        self.assertEqual(frames[0][3:67],frames[1][3:67])
        self.assertEqual(frames[-1][-1],4)
        self.assertEqual(progress,[(0,2),(1,2),(2,2)])
        self.assertEqual(peer.current,peer.saved)

    def test_pwm_handshake_and_open_lines(self):
        peer=Peer([1,6]);upload(peer,b"1",UploadOptions(mode=FirmwareMode.PWM))
        self.assertEqual(peer.events[0],("boot",FirmwareMode.PWM,254))
        self.assertTrue(all(pwm for _,pwm in peer.writes))
        self.assertEqual(peer.writes[0][0],b"\x01")
        self.assertIn(("configure",SerialSettings(115200,0,500)),peer.events)
        peer=Peer([1,1,6],ready=[None,67]);upload(peer,b"1",UploadOptions(mode=FirmwareMode.OPEN))
        self.assertEqual(peer.events[:5],[("configure",SerialSettings(500000,0,50)),("dtr",False),("rts",True),("delay",.1),("dtr",True)])
        self.assertEqual(peer.writes[0][0],b"ABV1f")
        self.assertEqual(peer.current,peer.saved)

    def test_failures_retry_limit_and_missing_ready_restore(self):
        for replies in [[],[1,1,0],[1,1,21,21]]:
            peer=Peer(replies)
            with self.assertRaises((OSError,TimeoutError)):upload(peer,b"1",UploadOptions(max_retries=1))
            self.assertEqual(peer.current,peer.saved)
        peer=Peer([],ready=[])
        with self.assertRaisesRegex(TimeoutError,"20 reads"):upload(peer,b"1",UploadOptions(mode=FirmwareMode.OPEN))
        self.assertEqual(peer.current,peer.saved)

    def test_cancel_progress_failure_and_restore_failure(self):
        event=threading.Event();peer=Peer([1,1,6,6]);peer.cancel=event
        with self.assertRaises(UploadCancelled):upload(peer,b"1"*65,cancel=event)
        self.assertEqual(peer.current,peer.saved)
        peer=Peer([1,1,6]);event.clear()
        def failed_progress(*args):raise RuntimeError("callback failed")
        with self.assertRaisesRegex(RuntimeError,"callback failed"):upload(peer,b"1",progress=failed_progress)
        self.assertEqual(peer.current,peer.saved)
        peer=Peer([1,1,6]);normal=peer.configure
        def configure(value):
            if value==peer.saved:raise OSError("restore failure")
            normal(value)
        peer.configure=configure
        with self.assertRaisesRegex(RuntimeError,"could not be restored"):upload(peer,b"1")

    def test_invalid_input_and_precancel_never_touch_transport(self):
        for data,options in [(b"",UploadOptions()),(b"1"*65536,UploadOptions()),(b"1",UploadOptions(device_id=254)),(b"1",UploadOptions(device_id=0,mode=FirmwareMode.MODBUS))]:
            peer=Peer()
            with self.assertRaises(ValueError):upload(peer,data,options)
            self.assertEqual(peer.events,[])
        peer=Peer();cancel=threading.Event();cancel.set()
        with self.assertRaises(UploadCancelled):upload(peer,b"1",cancel=cancel)
        self.assertEqual(peer.events,[])

    def test_sequence_wrap_and_original_96_case_summary(self):
        path=Path(__file__).resolve().parents[2]/"FD_python/evidence/firmware-check/loop-results.json"
        evidence=json.loads(path.read_text());count=0
        modes=[FirmwareMode.BUS,FirmwareMode.PWM,FirmwareMode.MODBUS,FirmwareMode.OPEN]
        for case in evidence["results"]:
            mode,length=modes[case["mode"]],case["length"]
            n=(length+63)//64;prefix=[] if mode==FirmwareMode.PWM else [67]
            replies=prefix+[67]+[6]*n
            if case["scenario"]=="nak_first":replies=prefix+[67,21]+[6]*n
            elif case["scenario"]=="bad_second":replies=prefix+[67,0]+[6]*max(0,n-1)
            elif case["scenario"]=="timeout_start":replies=[]
            peer=Peer(replies)
            try:upload(peer,bytes(i%256 for i in range(length)),UploadOptions(mode=mode,binary=bool(case["binary"])));result="ok"
            except (OSError,TimeoutError):result="error"
            self.assertEqual(result,case["status"])
            self.assertEqual(len(peer.writes),case["writes"])
            count+=1
        self.assertEqual(count,96)

    def test_bus_restores_raw_serial_timeouts_and_lines(self):
        peer=ScriptedPort([b"",b"1",b"1",b"\x06"]);bus=Bus(peer)
        saved=bus.snapshot_settings()
        with patch.object(bus,"delay",return_value=None):upload(bus,b"1")
        self.assertEqual(bus.snapshot_settings(),saved)
        peer=ScriptedPort([b"1"]);bus=Bus(peer);saved=bus.snapshot_settings()
        with patch.object(bus,"delay",return_value=None):
            with self.assertRaises(TimeoutError):upload(bus,b"1")
        self.assertEqual(bus.snapshot_settings(),saved)

    def test_firmware_image_defaults(self):
        from types import SimpleNamespace
        image=SimpleNamespace(data=b"1",mode=FirmwareMode.PWM,binary=False,base_address=0)
        peer=Peer([1,6]);upload(peer,image)
        self.assertEqual(peer.writes[1][0][2],0)
        self.assertTrue(peer.writes[1][1])

    def test_response_deadline_timer_and_header_body_reads_without_network(self):
        from unittest.mock import Mock
        sock=Mock();sock.makefile.return_value=io.BytesIO(b"HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\n{}")
        with patch("FD_python.firmware.threading.Timer") as timer:
            response=_DeadlineResponse(sock,deadline=time.monotonic()+10)
            response.begin()
            self.assertEqual(_read_bounded(response,time.monotonic()+10),b"{}")
            timer.return_value.start.assert_called_once()
            timer.call_args.args[1]()
            sock.shutdown.assert_called_once()
            response.close()
            timer.return_value.cancel.assert_called_once()
            self.assertTrue(sock.settimeout.called)
        sock=Mock();sock.makefile.return_value=io.BytesIO(b"HTTP/1.1 200 OK\r\n\r\n")
        with patch("FD_python.firmware.threading.Timer"):
            response=_DeadlineResponse(sock,deadline=time.monotonic()-1)
            with self.assertRaises(TimeoutError):response.begin()
            response.close()

    def test_completed_http_body_does_not_touch_closed_socket(self):
        class Socket:
            def __init__(self,data):self.file=io.BytesIO(data)
            def makefile(self,*args):return self.file
            def settimeout(self,*args):
                if self.file.closed:raise OSError("socket closed after final body read")
            def shutdown(self,*args):pass
        for headers in [b"Content-Length: 2\r\n",b""]:
            sock=Socket(b"HTTP/1.1 200 OK\r\n"+headers+b"\r\n{}")
            with patch("FD_python.firmware.threading.Timer"):
                with _DeadlineResponse(sock,deadline=time.monotonic()+10) as response:
                    response.begin()
                    self.assertEqual(_read_bounded(response,time.monotonic()+10),b"{}")

    def test_online_names_body_limits_and_deadlines_without_network(self):
        self.assertEqual(firmware_identifier(9,3,"T"),"t9.3")
        self.assertEqual(parameter_identifier(9,3),"s9.3")
        for name in ["","../x","a/b","a?x","x%20","中文","a"*129]:
            with self.assertRaises(ValueError):online_url(name)
        self.assertEqual(_read_bounded(Response(b"{}",2),time.monotonic()+1),b"{}")
        for response in [Response(b""),Response(b"x",2),Response(b"x",-1),Response(b"x",MAX_ONLINE_RESPONSE+1),Response(b"x"*(MAX_ONLINE_RESPONSE+1))]:
            with self.assertRaises(ValueError):_read_bounded(response,time.monotonic()+10)
        with self.assertRaises(TimeoutError):_read_bounded(Response(b"x"),time.monotonic()-1)
        with self.assertRaises(urllib.error.HTTPError):_NoRedirect().redirect_request(urllib.request.Request("http://example.invalid"),None,302,"m",{},"http://other.invalid")
        with patch("FD_python.firmware.urllib.request.build_opener") as build:
            build.return_value.open.return_value=Response(b"{}",2)
            self.assertEqual(fetch_online("9.3"),b"{}")
            self.assertEqual(build.return_value.open.call_args.kwargs["timeout"],3.)


if __name__=="__main__":unittest.main()
