"""Worker scheduling and cancellation tests; no physical UART or network."""
from copy import deepcopy
from dataclasses import replace
from pathlib import Path
from queue import Empty, Queue
from tempfile import TemporaryDirectory
from threading import Event
from time import monotonic
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

from FD_python import worker as w
from FD_python.catalog import Catalog
from FD_python.device import Motion, resolve
from FD_python.protocol import Protocol, WriteMode
from FD_python.firmware import FirmwareMode


def selected(id=1):
    return resolve(id, [3, 0, 0, 9, 3], Catalog.embedded(Protocol.SC, False))


def bus(protocol=Protocol.SC):
    b = Mock()
    b.protocol, b.tx_bytes, b.rx_bytes, b.last_status = protocol, 10, 20, 4
    b.baud.return_value, b.parity.return_value = 115200, 0
    return b


def session(protocol=Protocol.SC):
    s = w.Session(Queue(), Event(), Event())
    s.bus, s.device = bus(protocol), selected()
    s.known[1], s.found[1] = deepcopy(s.device), protocol
    return s


def events(s):
    result = []
    while True:
        try:
            result.append(s.events.get_nowait())
        except Empty:
            return result


class SessionTests(unittest.TestCase):
    def test_failed_selection_clears_previous_device_before_missing_search(self):
        s = session(); s.poll = True
        with self.assertRaisesRegex(ValueError, 'Search for'):
            s.execute('select', 2)
        self.assertIsNone(s.device); self.assertFalse(s.poll)
        self.assertIn(('device_cleared',), events(s))

    def test_sync_requires_known_compatible_ids_and_protocol(self):
        s = session()
        s.check_sync(WriteMode.SYNC, [1])
        for ids in ([], [2]):
            with self.assertRaises(ValueError): s.check_sync(WriteMode.SYNC, ids)
        s.known[2], s.found[2] = selected(2), Protocol.SC
        s.known[2].endian = 1
        with self.assertRaisesRegex(ValueError, 'Incompatible'):
            s.check_sync(WriteMode.SYNC, [1, 2])
        s.check_sync(WriteMode.NORMAL, [])

    def test_page_pwm_torque_once_and_cancelled_navigation_no_io(self):
        s = session(Protocol.PWM); s.device.debug.torque_switch = 160
        with patch.object(w.device, 'torque') as torque:
            s.execute('page', 1); s.execute('page', 1); s.execute('page', 0)
            self.assertEqual([c.args[2] for c in torque.call_args_list], [False, True])
            s.cancel.set(); s.execute('page', 1)
            self.assertEqual(s.page, 1)
            self.assertFalse(s.poll or s.parameter_poll)
            self.assertEqual(torque.call_count, 2)
            with self.assertRaises(ValueError): s.execute('write', 5, 2, False)
            with self.assertRaises(ValueError): s.execute('page', 9)

    def test_failed_pwm_torque_does_not_start_parameter_poll(self):
        s = session(Protocol.PWM); s.device.debug.torque_switch = 160
        with patch.object(w.device, 'torque', side_effect=TimeoutError('timeout')):
            with self.assertRaises(TimeoutError): s.execute('page', 1)
        self.assertFalse(s.poll or s.parameter_poll)

    def test_parameter_timeout_continues_at100ms_and_recovers(self):
        s = session(); s.page, s.parameter_poll, s.last = 1, True, 0
        with patch.object(w.parameters, 'read_poll', side_effect=[TimeoutError('timeout')] * 3 + [w.parameters.PollResult([(5, 1)], True, [])]) as read:
            for now in (.101, .202, .303, .404): s.tick(now)
            self.assertEqual(read.call_count, 4)
        self.assertIsNotNone(s.device); self.assertTrue(s.parameter_poll)
        self.assertEqual(events(s), [('parameter_status', None)] * 3 + [('parameter_status', 4), ('parameters', [(5, 1)])])
        self.assertEqual(s.parameter_failures, 0)

    def test_partial_parameter_cache_retains_failures_and_default_gate(self):
        s = session(); s.page, s.parameter_poll = 1, True
        s.parameter_result(w.parameters.PollResult([(5, 1), (56, 10)], True, []))
        events(s)
        s.parameter_result(w.parameters.PollResult([(56, 20)], True, [('EPROM', 'timeout')]))
        self.assertEqual(events(s), [('parameter_status', 4), ('parameters', [(5, 1), (56, 20)])])
        s.parameter_result(w.parameters.PollResult([(100, 30)], False, [('EPROM', 'timeout')]))
        self.assertEqual(events(s), [('parameter_status', None)])
        self.assertEqual(s.parameter_cache, {5: 1, 56: 20, 100: 30})
        s.parameter_result(w.parameters.PollResult([(5, 2)], True, []))
        self.assertEqual(events(s)[-1], ('parameters', [(5, 2), (56, 20), (100, 30)]))
        s.parameter_result(error=ValueError('configuration failed'))
        self.assertEqual(events(s), [('parameter_status', None)])
        self.assertEqual(s.parameter_cache[56], 20)

    def test_modbus_partial_poll_uses_retained_status_and_context_clears_cache(self):
        s = session(Protocol.MODBUS)
        s.device.profile = SimpleNamespace(registers=[SimpleNamespace(name='伺服状态', address=256)])
        s.parameter_result(w.parameters.PollResult([(256, 8), (1, 7)], True, [])); events(s)
        s.parameter_result(w.parameters.PollResult([(1, 9)], True, [('RONLY', 'timeout')]))
        self.assertEqual(events(s), [('parameter_status', 8), ('parameters', [(1, 9), (256, 8)])])
        s.cancel.set(); s.execute('page', 2)
        self.assertEqual(s.parameter_cache[256], 8)
        s.cancel.clear()
        with self.assertRaises(ValueError): s.execute('select', 2)
        self.assertEqual(s.parameter_cache, {})
        s.parameter_cache[99] = 99; s.close()
        self.assertEqual(s.parameter_cache, {})

    def test_explicit_parameter_read_still_strict_and_seeds_cache(self):
        s = session()
        with patch.object(w.parameters, 'read_all', return_value=[(5, 8)]) as strict, patch.object(w.parameters, 'read_poll') as periodic:
            s.execute('read_parameters')
            strict.assert_called_once(); periodic.assert_not_called()
        self.assertEqual(s.parameter_cache, {5: 8})

    def test_parameter_status_uses_packet_or_modbus_named_register(self):
        d = selected()
        self.assertEqual(w.parameter_status(Protocol.SC, d, [], 4), 4)
        d.profile = SimpleNamespace(registers=[SimpleNamespace(name='Hardware Error Status', address=256)])
        self.assertEqual(w.parameter_status(Protocol.MODBUS, d, [(256, 0x120)], 4), 0x20)
        self.assertIsNone(w.parameter_status(Protocol.MODBUS, d, [(262, 1)], 4))

    def test_step_delays_first_increment_preserves_overshoot_and_live_settings(self):
        s = session(); motion = Motion(0, 1, 2, 3)
        config = w.Sequence(motion, 0, 10, 6, 100, False, WriteMode.NORMAL, [])
        with patch.object(w, 'monotonic', return_value=1), patch.object(w.device, 'motion') as send:
            s.execute('sequence', config)
            s.tick(1.05); self.assertEqual(send.call_count, 0)
            s.tick(1.101)
            s.execute('sequence_update', Motion(99, 7, 8, 9), WriteMode.NORMAL, [])
            for now in (1.202, 1.303, 1.404): s.tick(now)
            self.assertEqual([c.args[2].position for c in send.call_args_list], [6, 12, 6, 0])
            self.assertEqual(send.call_args_list[1].args[2].acceleration, 7)
            s.execute('stop'); s.tick(2)
            self.assertEqual(send.call_count, 4)

    def test_sweep_first_last_immediate_and_cancel_prevents_another_exchange(self):
        s = session()
        config = w.Sequence(Motion(0, 0, 0, 0), 0, 10, 0, 100, True, WriteMode.NORMAL, [])
        with patch.object(w, 'monotonic', return_value=1), patch.object(w.device, 'motion') as send:
            s.execute('sequence', config); s.tick(1)
            s.tick(1.101)
            self.assertEqual([c.args[2].position for c in send.call_args_list], [10, 0])
            s.cancel.set(); s.tick(1.202)
            self.assertEqual(send.call_count, 2); self.assertIsNone(s.sequence)

    def test_scan253_first_tracks_protocol_and_cancel_stops_scan(self):
        s = session()
        catalogs = SimpleNamespace(sc=1, pwm=2, modbus=3)
        def identify(b, id, *catalogs):
            if id == 251: s.cancel.set()
            return Protocol.SC, selected(id)
        with patch.object(w.config_store, 'all', return_value=catalogs), patch.object(w.device, 'identify_auto_with_catalogs', side_effect=identify):
            result = s.execute('scan', 250, 253)
        self.assertEqual(result, '停止')
        self.assertEqual([e[1] for e in events(s) if e[0] == 'scan_progress'], [253, 250, 251])
        self.assertEqual(set(s.found), {250, 251, 253})
        self.assertIsNone(s.device)

    def test_scan_cached_selection_continues_and_final_click_uses_latest(self):
        for page in (0, 1, 2):
            for english in (False, True):
                s = session(); s.page, s.english = page, english
                s.poll = s.parameter_poll = s.communication = True
                catalogs = SimpleNamespace(sc=object(), pwm=object(), modbus=object())
                probes = []
                def identify(b, id, *args):
                    self.assertFalse(s.poll or s.parameter_poll or s.communication)
                    probes.append(id)
                    b.protocol = Protocol.MODBUS
                    if id == 2:
                        s.scan_selection.request(1)
                    if id == 3:
                        self.assertEqual(s.device.id, 1)
                        s.scan_selection.request(1); s.scan_selection.request(2)
                    return Protocol.SC, selected(id)
                with patch.object(w.config_store, 'all', return_value=catalogs), \
                     patch.object(w.device, 'identify_auto_with_catalogs', side_effect=identify), \
                     patch.object(w.device, 'identify') as duplicate, \
                     patch.object(w.device, 'motion') as motion, \
                     patch.object(w.device, 'torque') as torque, \
                     patch.object(w.device, 'feedback') as feedback, \
                     patch.object(w.parameters, 'read_poll') as poll, \
                     patch.object(w.parameters, 'read_all') as read:
                    result = s.execute('scan', 1, 3)
                    for no_call in (duplicate, motion, torque, feedback, poll, read):
                        no_call.assert_not_called()
                self.assertEqual(result, 'Stop' if english else '停止')
                self.assertEqual(probes, [1, 2, 3])
                self.assertEqual(set(s.found), {1, 2, 3})
                self.assertEqual(s.device.id, 2)
                self.assertEqual(s.bus.protocol, Protocol.SC)
                self.assertIs(s.catalog, catalogs.sc)
                self.assertEqual((s.poll, s.parameter_poll), (page == 0, page == 1))
                emitted = events(s)
                self.assertEqual([e[2].id for e in emitted if e[0] == 'device'], [1, 2])
                self.assertFalse(any(e[0] in ('done', 'parameters', 'feedback') for e in emitted))
                self.assertIsNone(s.scan_selection.take())

    def test_scan_no_click_and_new_scan_close_clear_stale_selection(self):
        s = session(); s.scan_selection.request(1)
        catalogs = SimpleNamespace(sc=1, pwm=2, modbus=3)
        with patch.object(w.config_store, 'all', return_value=catalogs), \
             patch.object(w.device, 'identify_auto_with_catalogs', side_effect=lambda b,id,*args:(Protocol.SC, selected(id))):
            self.assertEqual(s.execute('scan', 1, 2), '停止')
        self.assertIsNone(s.device); self.assertFalse(s.poll or s.parameter_poll)
        self.assertFalse(any(e[0] == 'device' for e in events(s)))
        s.scan_selection.request(2); s.close()
        self.assertIsNone(s.scan_selection.take())

    def test_scan_cancel_shutdown_restore_selected_protocol_without_poll_or_more_probes(self):
        for stop in ('cancel', 'shutdown'):
            for english in (False, True):
                s = session(); s.english = english
                catalogs = SimpleNamespace(sc=1, pwm=2, modbus=3)
                probes=[]
                def identify(b,id,*args):
                    probes.append(id); b.protocol = Protocol.MODBUS
                    if id == 2:s.scan_selection.request(1)
                    if id == 3:
                        self.assertEqual(s.device.id,1)
                        s.scan_selection.request(2);getattr(s,stop).set()
                    return Protocol.SC,selected(id)
                with patch.object(w.config_store,'all',return_value=catalogs), \
                     patch.object(w.device,'identify_auto_with_catalogs',side_effect=identify):
                    self.assertEqual(s.execute('scan',1,5),'Stop' if english else '停止')
                self.assertEqual(probes,[1,2,3]);self.assertEqual(s.device.id,1)
                self.assertEqual(s.bus.protocol,Protocol.SC)
                self.assertFalse(s.poll or s.parameter_poll)
                self.assertIsNone(s.scan_selection.take())

    def test_normal_select_retains_bilingual_status(self):
        for english in (False,True):
            s=session();s.english=english
            with patch.object(w.config_store,'load'),patch.object(w.device,'identify',return_value=selected(1)):
                self.assertEqual(s.execute('select',1),'Select ID:1' if english else '选中ID:1')

    def test_write_id_migration_and_no_reidentify_after_cancel(self):
        s = session()
        with patch.object(w.parameters, 'write_value_with_defaults'), patch.object(w.parameters, 'changed_id', return_value=7), patch.object(w.config_store, 'load'), patch.object(w.device, 'identify', return_value=selected(7)), patch.object(w.parameters, 'read_all', return_value=[(5, 7)]):
            s.execute('write', 5, 7, False)
        self.assertEqual(s.device.id, 7); self.assertNotIn(1, s.known)
        self.assertIn(('id_changed', 1, 7), events(s))
        with patch.object(w.parameters, 'write_value_with_defaults', side_effect=lambda *args: s.cancel.set()), patch.object(w.device, 'identify') as identify:
            with self.assertRaisesRegex(ValueError, 'already be written'): s.execute('write', 5, 8, False)
            identify.assert_not_called()

    def test_export_import_and_device_commands(self):
        s = session(); file = Mock(); file.encode.return_value = b'original-parameter-fixture'
        with TemporaryDirectory() as folder, patch.object(w.parameters, 'save', return_value=file):
            path = Path(folder) / 'params.dat'; s.execute('export', path)
            self.assertEqual(path.read_bytes(), b'original-parameter-fixture')
        for name in ('backup', 'calibrate'):
            with patch.object(w.device, name) as command: s.execute(name); command.assert_called_once()
        with patch.object(w.parameters, 'apply') as apply:
            s.execute('import', file); apply.assert_called_once()
        self.assertIsNone(s.device)
        self.assertIn(('connection_settings', 115200, 0), events(s))

    def test_upload_mode_guard_progress_and_independent_shutdown(self):
        s = session()
        wrong = SimpleNamespace(mode=FirmwareMode.MODBUS, binary=True, data=b'123')
        with patch.object(w.firmware, 'upload') as upload:
            with self.assertRaisesRegex(ValueError, 'does not match'): s.execute('upload', wrong)
            upload.assert_not_called()
        image = SimpleNamespace(mode=FirmwareMode.BUS, binary=True, data=b'123')
        def transfer(bus, data, options, cancel, progress):
            self.assertEqual(data, b'123'); self.assertEqual(options.device_id, 1)
            self.assertFalse(cancel.is_set()); s.shutdown.set(); self.assertTrue(cancel.is_set())
            progress(1, 2)
        with patch.object(w.firmware, 'upload', side_effect=transfer): s.execute('upload', image)
        self.assertIn(('progress', 1, 2), events(s)); self.assertIsNone(s.device)

    def test_communication_round_robin_compatible_protocol_and_snapshot_stats(self):
        s = session(); s.page, s.communication = 2, True
        s.known[2], s.found[2] = selected(2), Protocol.SC
        s.known[3], s.found[3] = selected(3), Protocol.PWM
        ids = []
        def exchange(bus, sel, d, stats):
            ids.append(d.id); stats.id = d.id; stats.failures += 1
            raise TimeoutError('timeout')
        with patch.object(w.communication, 'test_step', side_effect=exchange):
            for now in (1, 2, 3): s.tick(now)
        self.assertEqual(ids, [1, 2, 1])
        recorded = [e for e in events(s) if e[0] == 'communication_stats']
        self.assertEqual(recorded[0][1][0].failures, 1)
        self.assertEqual(recorded[-1][1][0].failures, 2)
        s.execute('clear_statistics')
        self.assertEqual((s.bus.tx_bytes, s.bus.rx_bytes), (0, 0))

    def test_feedback_error_stops_poll_and_cancel_stops_all_background(self):
        s = session(); s.poll, s.last = True, 0
        with patch.object(w.device, 'feedback', side_effect=TimeoutError('timeout')):
            s.tick(1)
        self.assertFalse(s.poll)
        observed = events(s)
        self.assertIn(('torque_state', None), observed)
        self.assertTrue(any(e[0] == 'error' and 'Feedback stopped' in e[1] for e in observed))
        s.poll = s.parameter_poll = s.communication = True; s.cancel.set(); s.tick(2)
        self.assertFalse(s.poll or s.parameter_poll or s.communication)

    def test_online_null_empty_network_and_invalid_never_emit_firmware(self):
        for english in (False, True):
            for prefix in ('', 't', ' '):
                s = session(); s.english = english
                message = ('No test firmware detected!' if prefix.strip() else 'No firmware detected!') if english else ('没有检测到测试固件!' if prefix.strip() else '没有检测到升级固件!')
                model, version = ('Model', 'Version') if english else ('舵机型号', '固件版本')
                with patch.object(w.firmware, 'fetch_online', return_value=b'{"data":null}') as fetch:
                    with self.assertRaises(ValueError) as error: s.execute('online_firmware', prefix)
                    self.assertEqual(str(error.exception), message)
                    fetch.assert_called_once_with(f'{prefix.strip()}9.3')
                self.assertEqual(events(s), [('firmware_message', f'{model}:9.3 [STS3215]\r\n{version}:{message}\r\n')])
            for response in (b'', TimeoutError('detailed network cause')):
                s = session(); s.english = english
                expected = 'Server no returned!' if english else '服务器无返回!'
                kwargs = {'side_effect': response} if isinstance(response, Exception) else {'return_value': response}
                with patch.object(w.firmware, 'fetch_online', **kwargs):
                    with self.assertRaises(ValueError) as error: s.execute('online_firmware', '')
                    self.assertEqual(str(error.exception), expected)
                self.assertEqual(events(s), [('firmware_message', expected)])
        s = session()
        with patch.object(w.firmware, 'fetch_online', return_value=b'broken JSON'):
            with self.assertRaises(ValueError): s.execute('online_firmware', '')
        self.assertEqual([e[0] for e in events(s)], ['firmware_message'])

    def test_online_firmware_metadata_and_parameter_event(self):
        s = session(); s.english = True
        file = SimpleNamespace(filename='test.bin', data=b'1', version='3.21', model='maker', created_date_ms=None)
        image = SimpleNamespace(mode=FirmwareMode.BUS, data=b'1')
        with patch.object(w.firmware, 'fetch_online', return_value=b'{}') as fetch, patch.object(w.formats, 'parse_online_response', return_value=file), patch.object(w.formats.FirmwareImage, 'decode', return_value=image):
            self.assertEqual(s.execute('online_firmware', ''), 'Online detection successful!')
            fetch.assert_called_once_with('9.3')
        display = next(e[3] for e in events(s) if e[0] == 'firmware')
        self.assertEqual(display, 'Model:9.3 [STS3215]\r\nVersion:3.0-->3.21\r\nFile:test.bin\r\nUpload:Unknown\r\n')
        self.assertEqual(w.online_firmware_text(s.device, file, False, True), '舵机型号:9.3 [STS3215]\r\n测试固件:3.0-->3.21\r\n固件文件:test.bin\r\n上传时间:未知\r\n')
        self.assertIsNone(w.local_upload_time(2**100))
        file.filename = 'test.dat'
        with patch.object(w.firmware, 'fetch_online', return_value=b'{}') as fetch, patch.object(w.formats, 'parse_online_response', return_value=file), patch.object(w.formats.ParameterFile, 'decode', return_value='decoded'):
            s.execute('online_parameters'); fetch.assert_called_once_with('s9.3')
        self.assertIn(('parameter_file', 'decoded', 'test.dat'), events(s))


class WireTests(unittest.TestCase):
    def test_real_bus_pwm_page_transitions_send_original_torque_frames(self):
        from FD_python.tests.test_protocol import ScriptedPort
        from FD_python.protocol import Bus, sc_frame, sc_write_frame
        peer = ScriptedPort([sc_frame(1, 0), sc_frame(1, 0)])
        s = session(Protocol.PWM)
        s.bus = Bus.from_port(peer, Protocol.PWM)
        s.device.debug.torque_switch = 160
        s.execute('page', 1); s.execute('page', 1); s.execute('page', 0)
        self.assertEqual(bytes(peer.sent), sc_write_frame(1, 160, b'\0') + sc_write_frame(1, 160, b'\1'))
        s.close(); self.assertTrue(peer.closed)

    def test_catalog_source_import_update_and_language_stop_background(self):
        s = session(); s.poll = s.parameter_poll = s.communication = True
        with patch.object(w.config_store, 'all') as load:
            s.execute('config_source', w.config_store.Source.EMBEDDED)
            load.assert_called_once_with(False, w.config_store.Source.EMBEDDED)
        self.assertEqual(s.source, w.config_store.Source.EMBEDDED)
        self.assertFalse(s.poll or s.parameter_poll or s.communication)
        with patch.object(w.config_store, 'import_catalog', return_value='imported'):
            self.assertEqual(s.execute('import_catalog', 'folder'), 'imported')
        self.assertEqual(s.source, w.config_store.Source.CACHE)
        def update(english, report): report('updated'); return 'complete'
        with patch.object(w.config_store, 'update', side_effect=update):
            self.assertEqual(s.execute('update_catalog', True), 'complete')
        self.assertIn(('notice', 'updated'), events(s))
        with patch.object(w.config_store, 'load'):
            s.execute('language', False)
        self.assertFalse(s.english); self.assertIsNone(s.device)


class ThreadTests(unittest.TestCase):
    def test_scan_selection_mailbox_stays_on_single_worker_thread(self):
        from threading import get_ident
        entered,release=Event(),Event(); calls=[]; owner=[]
        original=w.Session
        def make(events,cancel,shutdown):
            s=original(events,cancel,shutdown);s.bus=bus();s.page=2
            return s
        def identify(b,id,*catalogs):
            calls.append(id);owner.append(get_ident())
            if id==2:
                entered.set();self.assertTrue(release.wait(1))
            if id==3:self.assertEqual(b.protocol,Protocol.SC)
            b.protocol=Protocol.MODBUS
            return Protocol.SC,selected(id)
        catalogs=SimpleNamespace(sc=1,pwm=2,modbus=3)
        with patch.object(w,'Session',side_effect=make),patch.object(w.config_store,'all',return_value=catalogs), \
             patch.object(w.device,'identify_auto_with_catalogs',side_effect=identify), \
             patch.object(w.device,'identify') as duplicate,patch.object(w.device,'motion') as motion, \
             patch.object(w.device,'feedback') as feedback,patch.object(w.parameters,'read_poll') as poll:
            worker=w.Worker()
            try:
                worker.post('scan',1,3);self.assertTrue(entered.wait(1))
                worker.request_scan_selection(1);release.set()
                received=[]
                while True:
                    event=worker.events.get(timeout=1);received.append(event)
                    if event[0]=='done':break
                self.assertEqual([e[2].id for e in received if e[0]=='device'],[1])
                self.assertEqual(received[-1],('done',True,'停止'))
                self.assertEqual(calls,[1,2,3]);self.assertEqual(len(set(owner)),1)
                self.assertNotEqual(owner[0],get_ident())
                self.assertTrue(worker.events.empty())
                for mock in (duplicate,motion,feedback,poll):mock.assert_not_called()
            finally:
                release.set();worker.post('shutdown');self.assertTrue(worker.finished.wait(1))

    def test_wakeup_follows_done_and_finished_and_can_detach(self):
        from queue import Queue
        notices = Queue()
        worker = w.Worker()
        worker.set_wakeup(lambda: notices.put_nowait(True))
        try:
            worker.post('read_parameters')
            notices.get(timeout=1)
            self.assertEqual(worker.events.get_nowait()[0:2], ('done', False))
            worker.post('shutdown')
            notices.get(timeout=1)
            self.assertTrue(worker.finished.is_set())
            worker.set_wakeup(None); worker._wake_ui()
            self.assertTrue(notices.empty())
        finally:
            worker.post('shutdown'); self.assertTrue(worker.finished.wait(1))

    def test_shutdown_is_persistent_independent_and_closes_before_finished(self):
        b = bus()
        def make(events, cancel, shutdown):
            s = w.Session(events, cancel, shutdown); s.bus = b
            return s
        original = w.Session
        with patch.object(w, 'Session', side_effect=lambda e,c,s: self.make_session(original, e,c,s,b)):
            worker = w.Worker()
            worker.shutdown.set(); worker.cancel.clear()
            self.assertTrue(worker.finished.wait(1))
            b.close.assert_called_once()
            with self.assertRaises(RuntimeError): worker.post('page', 1)

    @staticmethod
    def make_session(cls, events, cancel, shutdown, bus):
        s = cls(events, cancel, shutdown); s.bus = bus
        return s

    def test_events_done_and_quiet_commands_and_post_after_shutdown(self):
        worker = w.Worker()
        try:
            worker.post('poll', False, 50)
            worker.post('read_parameters')
            found = worker.events.get(timeout=1)
            self.assertEqual(found[0:2], ('done', False))
            self.assertIn('closed', found[2])
        finally:
            worker.post('shutdown')
            self.assertTrue(worker.finished.wait(1))

    def test_shutdown_during_operation_discards_queued_mutation(self):
        entered, release = Event(), Event()
        called = []
        original_execute = w.Session.execute
        def execute(s, name, *args):
            called.append(name)
            if name == 'read_parameters':
                entered.set(); release.wait(1); return ''
            return original_execute(s, name, *args)
        with patch.object(w.Session, 'execute', execute):
            worker = w.Worker()
            worker.post('read_parameters'); self.assertTrue(entered.wait(1))
            worker.post('move', Motion(1, 0, 0, 0), WriteMode.NORMAL, [])
            worker.post('shutdown'); worker.cancel.clear(); release.set()
            self.assertTrue(worker.finished.wait(1))
        self.assertEqual(called, ['read_parameters'])


if __name__ == '__main__': unittest.main()
