import unittest
from collections import deque
from unittest.mock import patch, MagicMock
from types import SimpleNamespace
from FD_python.protocol import *
from FD_python.protocol import _mb_crc
from FD_python.firmware import FirmwareMode, SerialSettings


class ScriptedPort:
    def __init__(self, replies=()):
        self.replies = deque(replies)
        self.received = bytearray()
        self.sent = bytearray()
        self.writes = []
        self.timeout = .05
        self.write_timeout = .08
        self.baudrate = 115200
        self.parity = "N"
        self.dtr = True
        self.rts = False
        self.reads = self.flushes = self.clears = 0
        self.closed = False

    def read(self, count):
        self.reads += 1
        if not self.received:
            return b""
        result = bytes(self.received[:min(1, count)])
        del self.received[:len(result)]
        return result

    def write(self, data):
        result = bytes(data[:3])
        self.sent.extend(result)
        return len(result)

    def flush(self):
        self.flushes += 1
        self.writes.append(bytes(self.sent))
        if self.replies:
            self.received.extend(self.replies.popleft())

    def reset_input_buffer(self):
        self.clears += 1
        self.received.clear()

    def close(self):
        self.closed = True


class ProtocolTests(unittest.TestCase):
    def test_original_scservo_golden_frames(self):
        self.assertEqual(sc_read_frame(1,56,2),bytes([255,255,1,4,2,56,2,190]))
        self.assertEqual(sc_write_frame(1,42,b"\0\x08"),bytes([255,255,1,5,3,42,0,8,196]))
        self.assertEqual(sc_write_frame(1,42,b"\0\x08",True),bytes([255,255,1,5,4,42,0,8,195]))
        self.assertEqual(sc_frame(254,5),bytes([255,255,254,2,5,250]))
        self.assertEqual(sc_frame(254,13),bytes([255,255,254,2,13,242]))
        self.assertEqual(sc_sync_frame([1,2],42,b"\0\x08"),bytes([255,255,254,10,131,42,2,1,0,8,2,0,8,53]))

    def test_original_modbus_golden_frames(self):
        self.assertEqual(crc16_modbus(b"123456789"),0x4b37)
        self.assertEqual(modbus_read_frame(1,0,10),bytes([1,3,0,0,0,10,197,205]))
        self.assertEqual(modbus_write_single_frame(1,1,3),bytes([1,6,0,1,0,3,152,11]))
        self.assertEqual(modbus_write_frame(1,1,bytes([10,0,2,1])),bytes([1,16,0,1,0,2,4,0,10,1,2,146,48]))

    def test_sc_parser_rejects_corruption_and_preserves_nonzero_status(self):
        good=sc_frame(1,0x20,b"\x34\x12")
        self.assertEqual(parse_sc_response(good,1,2),(0x20,b"\x34\x12"))
        for length in range(len(good)):
            with self.assertRaises(ValueError):parse_sc_response(good[:length],1,2)
        for index in range(len(good)):
            broken=bytearray(good);broken[index]^=1
            with self.assertRaises(ValueError):parse_sc_response(broken,1,2)
        with self.assertRaises(ValueError):parse_sc_response(good,2,2)

    def test_bad_arguments_never_write(self):
        peer=ScriptedPort();bus=Bus(peer)
        for call in [lambda:bus.read(1,0,0),lambda:bus.write(255,0,b"1"),lambda:sc_read_frame(254,0,1),
                     lambda:sc_read_frame(1,255,2),lambda:sc_sync_frame([1,1],42,b"12"),
                     lambda:sc_sync_frame([1]*128,0,b"1"),lambda:sc_write_frame(1,0,b"1"*253),
                     lambda:modbus_read_frame(1,0,30),lambda:modbus_write_frame(1,0,b"1"*56),
                     lambda:modbus_write_frame(1,0,b"1"),lambda:modbus_read_frame(-1,0,1)]:
            with self.assertRaises(ValueError):call()
        self.assertEqual(peer.sent,b"")
        self.assertEqual(len(sc_write_frame(1,0,b"1"*252)),259)

    def test_fragmented_io_noise_and_counters(self):
        peer=ScriptedPort([bytes([0,1,255,0])+sc_frame(1,0x20,b"\x34\x12")]);bus=Bus(peer)
        self.assertEqual(bus.read(1,56,2),b"\x34\x12")
        self.assertEqual((bus.last_status,bus.tx_bytes,bus.rx_bytes),(0x20,8,12))
        self.assertEqual(peer.sent,sc_read_frame(1,56,2))
        self.assertEqual((peer.timeout,peer.write_timeout),(.05,.08))

    def test_write_ack_broadcast_and_response_disabled(self):
        peer=ScriptedPort([sc_frame(1,0)]);bus=Bus(peer,Protocol.PWM)
        bus.write(1,42,b"\0\x08",WriteMode.DEFERRED)
        reads=peer.reads
        bus.write(254,42,b"\0\x08")
        bus.action(254);bus.command(254,13);bus.sync_write([1,2],42,b"\0\x08")
        bus.set_response_level(False);bus.write_mode(1,42,b"\0\x08")
        self.assertEqual(peer.reads,reads)

    def test_modbus_streaming_exception_broadcast_echo_and_bulk_single(self):
        ack=modbus_write_single_frame(1,128,2048)
        bulk=modbus_write_frame(1,128,b"\0\x08")
        peer=ScriptedPort([_mb_crc([1,3,4,0x12,0x34,0x56,0x78]),ack,_mb_crc([1,0x83,2]),_mb_crc(bulk[:6])])
        bus=Bus(peer,Protocol.MODBUS)
        self.assertEqual(bus.read(1,0,2),b"\x34\x12\x78\x56")
        bus.write(1,128,b"\0\x08")
        with self.assertRaisesRegex(ValueError,"exception 0x02"):bus.read(1,65535,1)
        bus.write_registers(1,128,b"\0\x08")
        reads=peer.reads;bus.write(0,128,b"\0\x08");self.assertEqual(reads,peer.reads)
        with self.assertRaises(ValueError):parse_modbus_ack(modbus_write_single_frame(1,128,2049),ack)
        with self.assertRaises(ValueError):bus.sync_write([1],0,b"12")
        with self.assertRaises(ValueError):bus.write(1,0,b"12",WriteMode.DEFERRED)

    def test_timeouts_disconnect_and_restoration(self):
        peer=ScriptedPort();bus=Bus(peer)
        with self.assertRaises(TimeoutError):bus.read(1,0,1)
        self.assertEqual(peer.timeout,.05)
        self.assertEqual(bus.read_raw(1),b"")
        with patch.object(peer,"read",side_effect=OSError("disconnected")):
            with self.assertRaisesRegex(OSError,"disconnected"):bus.read(1,0,1)
        self.assertEqual(peer.timeout,.05)
        with patch.object(peer,"write",return_value=0):
            with self.assertRaises(OSError):bus.write_raw(b"123")
        self.assertEqual(peer.write_timeout,.08)

    def test_firmware_adapter_and_complete_settings_snapshot(self):
        peer=ScriptedPort();bus=Bus(peer)
        bus.boot_command(FirmwareMode.BUS,1);bus.boot_command(FirmwareMode.PWM,1);bus.boot_command(FirmwareMode.MODBUS,1)
        self.assertEqual(peer.sent,sc_frame(1,8)+sc_frame(254,13)+_mb_crc([1,65]))
        peer.replies.append(bytes([255,255,1,3,0,6,245]))
        self.assertEqual(bus.exchange(b"1",True),6)
        saved=bus.snapshot_settings()
        bus.configure(SerialSettings(500000,2,500));bus.set_dtr(False);bus.set_rts(True)
        self.assertEqual(bus.settings(),SerialSettings(500000,2,500))
        bus.restore_settings(saved)
        self.assertEqual(bus.snapshot_settings(),saved)
        bus.close();self.assertTrue(peer.closed)

    def test_open_configuration_and_cleanup_without_serial_access(self):
        with patch("serial.Serial") as create:
            bus=Bus.open("COM_TEST",115200,2,50,Protocol.MODBUS)
            create.assert_called_once_with(port=None,baudrate=115200,bytesize=8,parity="E",stopbits=1,
                                          timeout=.062,write_timeout=.062,xonxoff=False,rtscts=False,dsrdtr=False)
            self.assertEqual((bus.port.dtr,bus.port.rts,bus.port.port),(True,False,"COM_TEST"))
            bus.port.open.assert_called_once()
            bus.port.reset_input_buffer.assert_called_once()
            bus.port.reset_output_buffer.assert_called_once()
        with patch("serial.Serial") as create:
            create.return_value.open.side_effect=OSError("missing port")
            with self.assertRaisesRegex(OSError,"missing port"):Bus.open("COM_TEST",115200,0,50)
            create.return_value.close.assert_called_once()
        with patch("serial.Serial") as create:
            for args in [("COM_TEST",0,0,50,Protocol.SC),("COM_TEST",115200,3,50,Protocol.SC),
                         ("COM_TEST",115200,0,50,"unknown")]:
                with self.assertRaises(ValueError):Bus.open(*args)
            create.assert_not_called()

    def test_output_drain_has_deadline_and_restores_write_timeout(self):
        peer=ScriptedPort();peer.out_waiting=1;bus=Bus(peer)
        with patch("FD_python.protocol.time.monotonic",side_effect=[0,0,1]):
            with self.assertRaisesRegex(TimeoutError,"drain"):bus.write_raw(b"1")
        self.assertEqual(peer.write_timeout,.08)
        peer.out_waiting=0
        bus.write_raw(b"2")
        self.assertEqual(peer.sent,b"12")
        self.assertEqual(peer.flushes,0)

    def test_restore_attempts_every_setting_after_one_fails(self):
        class RejectBaud(ScriptedPort):
            reject=False
            def __setattr__(self,key,value):
                if self.reject and key=="baudrate":raise OSError("disconnected")
                super().__setattr__(key,value)
        peer=RejectBaud();bus=Bus(peer);saved=bus.snapshot_settings()
        bus.configure(SerialSettings(500000,2,500));bus.set_dtr(False);bus.set_rts(True);peer.reject=True
        with self.assertRaisesRegex(OSError,"baudrate"):bus.restore_settings(saved)
        actual=bus.snapshot_settings();actual.pop("baudrate");saved.pop("baudrate")
        self.assertEqual(actual,saved)

    def test_wire_size_limits_and_modbus_exception_crc(self):
        for data in [b"",b"1"*65,_mb_crc([1,3,0]),_mb_crc([2,3,2,0,1]),_mb_crc([1,6,2,0,1])]:
            with self.assertRaises(ValueError):parse_modbus_read(data,1,1)
        self.assertEqual(parse_modbus_read(_mb_crc([1,3,2,0x12,0x34]),0,1),b"\x34\x12")
        peer=ScriptedPort([bytes([1,3,255])]);bus=Bus(peer,Protocol.MODBUS)
        with self.assertRaisesRegex(ValueError,"capacity"):bus.read(1,0,1)


class PortEnumerationTests(unittest.TestCase):
    def enumerate(self, values, usb=(), failure=None):
        registry = MagicMock()
        registry.REG_SZ = 1
        registry.HKEY_LOCAL_MACHINE = object()
        registry.EnumValue.side_effect = [*(('device' + str(i), value, kind)
                                          for i, (value, kind) in enumerate(values)),
                                         failure or OSError("end")]
        records = [SimpleNamespace(device=name, vid=1, pid=2) for name in usb]
        with patch("FD_python.protocol.sys.platform", "win32"), \
             patch.dict("sys.modules", winreg=registry), \
             patch("serial.tools.list_ports.comports", return_value=records):
            result = ports()
        registry.OpenKey.return_value.__exit__.assert_called_once()
        return result

    def test_registry_order_matches_original_insert_at_zero(self):
        self.assertEqual(self.enumerate([(p, 1) for p in ["COM3", "COM6", "COM4", "COM7", "COM5"]]),
                         ["COM5", "COM7", "COM4", "COM6", "COM3"])

    def test_labels_types_partial_error_and_empty_enumeration(self):
        label = "串口-" + "x" * 80
        self.assertEqual(self.enumerate([("COM007", 1), (42, 4), ("", 1),
                                         (label, 1), ("COM8\0ignored", 1)],
                                        failure=PermissionError("removed during enumeration")),
                         ["COM8", label, "COM007"])
        self.assertEqual(self.enumerate([]), [])

    def test_unique_usb_and_multiple_usb_fallback(self):
        values = [(p, 1) for p in ["COM5", "COM3", "COM6", "COM4", "COM7"]]
        self.assertEqual(self.enumerate(values, ["COM5"]), ["COM5", "COM7", "COM4", "COM6", "COM3"])
        self.assertEqual(self.enumerate(values, ["COM5", "COM5"]), ["COM5", "COM7", "COM4", "COM6", "COM3"])
        self.assertEqual(self.enumerate(values, ["COM5", "COM6"]), ["COM7", "COM4", "COM6", "COM3", "COM5"])
        self.assertEqual(self.enumerate(values, ["COM99"]), ["COM7", "COM4", "COM6", "COM3", "COM5"])

    def test_hotplug_reads_current_registry_every_time(self):
        self.assertEqual(self.enumerate([("COM3", 1), ("COM5", 1)], ["COM5"]), ["COM5", "COM3"])
        self.assertEqual(self.enumerate([("COM3", 1)], ["COM5"]), ["COM3"])
        self.assertEqual(self.enumerate([], ["COM5"]), [])

    def test_missing_or_inaccessible_key_is_empty_without_fallback_probe(self):
        for error in [FileNotFoundError("missing"), PermissionError("denied")]:
            registry = MagicMock()
            registry.OpenKey.side_effect = error
            with patch("FD_python.protocol.sys.platform", "win32"), \
                 patch.dict("sys.modules", winreg=registry), \
                 patch("serial.tools.list_ports.comports") as metadata:
                self.assertEqual(ports(), [])
                metadata.assert_not_called()
            registry.EnumValue.assert_not_called()

    def test_usb_metadata_failure_keeps_original_order(self):
        registry = MagicMock(REG_SZ=1)
        registry.EnumValue.side_effect = [("a", "COM3", 1), ("b", "COM5", 1), OSError("end")]
        with patch("FD_python.protocol.sys.platform", "win32"), \
             patch.dict("sys.modules", winreg=registry), \
             patch("serial.tools.list_ports.comports", side_effect=OSError("unavailable")):
            self.assertEqual(ports(), ["COM5", "COM3"])
        registry.OpenKey.return_value.__exit__.assert_called_once()

    def test_non_windows_retains_existing_list_ports_fallback(self):
        records = [SimpleNamespace(device=name) for name in ["/dev/ttyUSB1", "/dev/ttyUSB0", "/dev/ttyUSB1"]]
        with patch("FD_python.protocol.sys.platform", "linux"), \
             patch("serial.tools.list_ports.comports", return_value=records):
            self.assertEqual(ports(), ["/dev/ttyUSB0", "/dev/ttyUSB1"])


if __name__=="__main__":unittest.main()
