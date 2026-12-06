"""Single-owner serial scheduler for FD's Python reconstruction."""
from __future__ import annotations
from copy import deepcopy
from dataclasses import dataclass, replace
from datetime import datetime
from pathlib import Path
import logging
from queue import Empty, Queue
from threading import Event, Thread, Lock
from time import monotonic, perf_counter_ns

from . import communication, config_store, device, firmware, formats, parameters, torque
from .device import Motion
from .protocol import Bus, Protocol, WriteMode
from .firmware import FirmwareMode, UploadOptions


@dataclass
class Connection:
    port: str
    baud: int
    parity: int
    timeout: int
    protocol: Protocol
    english: bool


@dataclass
class Sequence:
    motion: Motion
    first: int
    last: int
    step: int
    delay_ms: int
    alternate: bool
    mode: WriteMode
    ids: list[int]


@dataclass
class RunningSequence:
    config: Sequence
    next: float
    value: int
    toward_last: bool


class _Cancellation:
    """Firmware observes both cancellation and persistent worker shutdown."""
    def __init__(self, cancel, shutdown):
        self.cancel, self.shutdown = cancel, shutdown

    def is_set(self):
        return self.cancel.is_set() or self.shutdown.is_set()

    def wait(self, timeout=None):
        end = None if timeout is None else monotonic() + timeout
        while not self.is_set():
            if end is not None and monotonic() >= end:
                return False
            self.cancel.wait(.01 if end is None else min(.01, max(0, end - monotonic())))
        return True


def parameter_status(protocol, selected, data, packet_status):
    if protocol != Protocol.MODBUS:
        return packet_status
    register = next((r for r in selected.profile.registers
                     if r.name.casefold() == 'hardware error status' or r.name == '伺服状态'), None)
    if register is None:
        return None
    return next((value & 255 for address, value in data if address == register.address), None)


def local_upload_time(milliseconds):
    try:
        seconds = abs(milliseconds) // 1000 * (-1 if milliseconds < 0 else 1)
        d = datetime.fromtimestamp(seconds)
        return f'{d.year}-{d.month}-{d.day} {d.hour}:{d.minute}:{d.second}'
    except (ValueError, OverflowError, OSError, TypeError):
        return None


def online_firmware_text(selected, file, english, test_channel):
    unknown = 'Unknown' if english else '未知'
    labels = (['Model', 'Test' if test_channel else 'Version', 'File', 'Upload']
              if english else ['舵机型号', '测试固件' if test_channel else '固件版本', '固件文件', '上传时间'])
    ident = selected.identity
    values = [f'{ident[3]}.{ident[4]} [{selected.name}]',
              f'{ident[0]}.{ident[1]}-->{file.version or unknown}', file.filename,
              local_upload_time(file.created_date_ms) or unknown]
    return ''.join(f'{label}:{value}\r\n' for label, value in zip(labels, values))


class _ScanSelection:
    def __init__(self):
        self.lock, self.value = Lock(), None

    def request(self, id):
        with self.lock:
            self.value = id

    def take(self):
        with self.lock:
            value, self.value = self.value, None
            return value


class Session:
    def __init__(self, events, cancel, shutdown):
        self.events, self.cancel, self.shutdown = events, cancel, shutdown
        self.scan_selection = _ScanSelection()
        self.cancellation = _Cancellation(cancel, shutdown)
        self.source = config_store.Source.CACHE
        self.found, self.known, self.stats = {}, {}, {}
        self.page, self.comm_index = 0, 0
        self.bus = self.catalog = self.device = self.sequence = None
        self.english = self.poll = self.parameter_poll = self.communication = False
        self.interval, self.last = .05, monotonic()
        self.last_torque_check = monotonic()
        self.sweep_position, self.parameter_failures = 0, 0
        self.parameter_cache = {}

    def emit(self, name, *args):
        self.events.put((name, *args))

    def stop_background(self):
        self.poll = self.parameter_poll = self.communication = False
        if self.sequence is not None:
            self.sequence = None
            self.emit('sequence_stopped')

    def cancelled(self):
        if self.cancellation.is_set():
            self.stop_background()
            return True
        return False

    def close(self):
        self.scan_selection.take()
        self.stop_background()
        bus, self.bus = self.bus, None
        self.device = None
        self.parameter_cache.clear()
        if bus is not None:
            bus.close()

    def selected(self):
        if self.bus is None:
            raise ValueError('串口未打开 / Serial port is closed')
        if self.device is None:
            raise ValueError('请选择已识别的设备 / Select an identified device')
        return self.bus, deepcopy(self.device)

    def check_sync(self, mode, ids):
        if mode != WriteMode.SYNC:
            return
        if self.device is None:
            raise ValueError('请选择设备')
        if not ids:
            raise ValueError('勾选同步写目标 / Check sync-write devices')
        for id in ids:
            d = self.known.get(id)
            if d is None:
                raise ValueError(f'ID {id} 不在本次搜索结果中 / Not in the current search')
            if self.found.get(id) != Protocol.SC or d.endian != self.device.endian or d.debug != self.device.debug:
                raise ValueError(f'ID {id} 与所选设备协议或控制布局不同 / Incompatible sync-write target')

    def pwm_parameter_torque(self, on):
        if self.bus and self.device and self.bus.protocol == Protocol.PWM and self.device.debug.torque_switch:
            device.torque(self.bus, self.device, on, WriteMode.NORMAL, [])

    def parameter_result(self, result=None, error=None):
        if result is not None:
            self.parameter_cache.update(result.values)
        if error is not None or result is None or not result.any_success:
            self.parameter_failures += 1
            self.emit('parameter_status', None)
            return
        self.parameter_failures = 0
        data = sorted(self.parameter_cache.items())
        if self.bus and self.device:
            status = parameter_status(self.bus.protocol, self.device, data, self.bus.last_status)
            if status is not None:
                self.emit('parameter_status', status)
        self.emit('parameters', data)

    def apply_scan_selection(self, catalogs):
        id = self.scan_selection.take()
        if self.cancellation.is_set() or id not in self.found or id not in self.known:
            return
        protocol = self.found[id]
        self.bus.protocol = protocol
        self.catalog = {Protocol.SC: catalogs.sc, Protocol.PWM: catalogs.pwm,
                        Protocol.MODBUS: catalogs.modbus}[protocol]
        self.device = deepcopy(self.known[id])
        self.parameter_cache.clear()
        self.parameter_failures = 0
        self.emit('device', protocol, deepcopy(self.device))
        return True

    def resume_scan_selection(self):
        if self.device is not None:
            self.bus.protocol = self.found[self.device.id]
            if not self.cancellation.is_set():
                self.poll, self.parameter_poll = self.page == 0, self.page == 1
                self.last = monotonic()

    def execute(self, name, *args):
        if name == 'page' and (len(args) != 1 or args[0] not in (0, 1, 2)):
            raise ValueError('Invalid page')
        if self.cancellation.is_set() and name == 'page':
            self.stop_background()
            self.page = args[0]
            return ''
        if self.cancelled() and name not in ('close', 'stop', 'clear_statistics', 'shutdown') and not (name == 'communication' and args == (False,)):
            raise ValueError('操作已取消 / Operation cancelled')
        if name in ('scan', 'select', 'update_catalog', 'language', 'restore', 'import', 'upload'):
            self.parameter_cache.clear()
        match name:
            case 'open':
                self.scan_selection.take()
                c, = args
                catalog = config_store.load(c.protocol, c.english, self.source)
                bus = Bus.open(c.port, c.baud, c.parity, c.timeout, c.protocol)
                self.close()
                self.bus, self.catalog, self.english = bus, catalog, c.english
                self.found.clear(); self.known.clear()
                self.emit('opened')
                return ''
            case 'close':
                self.close()
                self.found.clear(); self.known.clear()
                self.emit('closed')
                return ''
            case 'scan':
                self.scan_selection.take()
                start, end = args
                if not 0 <= start <= end <= 253:
                    raise ValueError('搜索起始 ID 大于结束 ID / Invalid ID range')
                self.stop_background()
                self.device = None
                self.found.clear(); self.known.clear()
                self.emit('device_cleared'); self.emit('sequence_stopped')
                if self.bus is None:
                    raise ValueError('串口未打开')
                catalogs = config_store.all(self.english, self.source)
                order = list(range(start, end + 1))
                if end == 253:
                    order.remove(253); order.insert(0, 253)
                count, unknown = 0, []
                for id in order:
                    self.apply_scan_selection(catalogs)
                    if self.cancellation.is_set():
                        break
                    self.emit('scan_progress', id)
                    try:
                        protocol, selected = device.identify_auto_with_catalogs(self.bus, id, catalogs.sc, catalogs.pwm, catalogs.modbus)
                    except Exception as exc:
                        message = str(exc)
                        if 'timeout' not in message.lower() and 'timed out' not in message.lower():
                            unknown.append(f'ID {id}: {message}')
                    else:
                        count += 1
                        self.found[id], self.known[id] = protocol, deepcopy(selected)
                        self.emit('found', protocol, selected)
                self.apply_scan_selection(catalogs)
                self.resume_scan_selection()
                if not count and unknown and not self.cancellation.is_set():
                    self.emit('error', '; '.join(unknown[:5]))
                return 'Stop' if self.english else '停止'
            case 'select':
                self.scan_selection.take()
                id, = args
                self.stop_background(); self.device = None
                self.emit('sequence_stopped'); self.emit('device_cleared')
                if self.bus is None:
                    raise ValueError('串口未打开')
                if id not in self.found:
                    raise ValueError('设备不在搜索列表中 / Search for the device first')
                protocol = self.found[id]
                self.bus.protocol = protocol
                self.catalog = config_store.load(protocol, self.english, self.source)
                selected = device.identify(self.bus, id, self.catalog)
                self.device = deepcopy(selected)
                if self.page == 1 and not self.cancelled():
                    self.pwm_parameter_torque(False)
                    self.parameter_poll, self.parameter_failures = True, 0
                self.poll = self.page == 0 and not self.cancellation.is_set()
                self.emit('device', protocol, selected)
                return f'Select ID:{id}' if self.english else f'选中ID:{id}'
            case 'page':
                page, = args
                previous = self.page
                self.stop_background(); self.page = page
                if previous == 1 and page != 1:
                    self.pwm_parameter_torque(True)
                if page == 1 and previous != 1:
                    self.pwm_parameter_torque(False)
                self.parameter_poll = page == 1 and self.device is not None
                self.parameter_failures = 0
                self.poll = page == 0 and self.device is not None
                self.last = monotonic()
                self.emit('sequence_stopped')
                return ''
            case 'poll':
                on, ms = args
                self.poll, self.interval = bool(on), min(60000, max(5, ms)) / 1000
                return ''
            case 'move':
                value, mode, ids = args
                self.check_sync(mode, ids)
                bus, selected = self.selected()
                device.motion(bus, selected, value, mode, ids)
                return '运动指令已发送 / Motion sent'
            case 'torque':
                value, mode, ids = args
                self.check_sync(mode, ids)
                bus, selected = self.selected()
                state, ok, message = torque.apply(bus, selected, value, mode, ids, self.cancellation.is_set)
                self.emit('torque_state', state)
                if not ok: raise ValueError(message)
                return message
            case 'action':
                bus, selected = self.selected()
                try:
                    bus.action(selected.id)
                finally:
                    try: state = torque.read(bus, selected)
                    except Exception: state = None
                    self.emit('torque_state', state)
                if state is None:
                    raise ValueError('异步指令已发送，但扭矩状态未确认 / Action sent; torque state unconfirmed')
                return '异步指令已发送，扭矩状态已刷新 / Action sent; torque state refreshed'
            case 'communication':
                on, = args
                if on:
                    self.selected()
                self.poll = False
                self.sequence = None
                self.communication = bool(on)
                return '通信测试已开始 / Communication test started' if on else '通信测试已停止 / Communication test stopped'
            case 'clear_statistics':
                self.stats.clear()
                if self.bus:
                    self.bus.tx_bytes = self.bus.rx_bytes = 0
                self.emit('communication_stats', [], 0, 0)
                return '通信统计已清除 / Communication statistics cleared'
            case 'read_parameters':
                bus, selected = self.selected()
                data = parameters.read_all(bus, selected)
                self.parameter_cache = dict(data)
                self.emit('parameters', data)
                return '参数读取完成 / Parameters read'
            case 'write':
                address, value, allow_defaults = args
                bus, selected = self.selected()
                old_id = selected.id
                parameters.write_value_with_defaults(bus, selected, address, value, allow_defaults)
                if self.cancellation.is_set():
                    raise ValueError('操作已取消；参数可能已写入 / Cancelled; parameters may already be written')
                changed = parameters.changed_id(selected, address, value)
                if changed is not None:
                    selected.id = changed
                catalog = config_store.load(bus.protocol, self.english, self.source)
                selected = device.identify(bus, selected.id, catalog)
                if self.cancellation.is_set():
                    raise ValueError('操作已取消 / Operation cancelled')
                data = parameters.read_all(bus, selected)
                self.emit('connection_settings', bus.baud(), bus.parity())
                if old_id != selected.id:
                    self.emit('id_changed', old_id, selected.id)
                self.parameter_cache = dict(data)
                self.emit('device', bus.protocol, deepcopy(selected))
                self.emit('parameters', data)
                self.found.pop(old_id, None); self.known.pop(old_id, None)
                self.found[selected.id], self.known[selected.id], self.device = bus.protocol, deepcopy(selected), selected
                return '参数已写入并重新读取 / Parameter written and read back'
            case 'export':
                path, = args
                bus, selected = self.selected()
                Path(path).write_bytes(parameters.save(bus, selected).encode())
                return f'已保存 / Saved: {path}'
            case 'import':
                file, = args
                bus, selected = self.selected()
                parameters.apply(bus, selected, file)
                self.emit('connection_settings', bus.baud(), bus.parity())
                self.device, self.poll = None, False
                self.emit('device_cleared')
                return '参数已载入；设备重启后重新搜索 / Parameters applied; search after device restart'
            case 'restore' | 'calibrate' | 'backup':
                bus, selected = self.selected()
                getattr(device, name)(bus, selected)
                if name == 'restore':
                    self.device, self.poll = None, False
                    self.emit('device_cleared')
                    return '恢复指令已发送；请重新搜索 / Restore sent; search again'
                return ('中位校准指令已发送 / Calibration sent' if name == 'calibrate'
                        else '设备内部参数备份完成 / Parameters backed up inside the device')
            case 'upload':
                image, = args
                self.stop_background()
                if self.bus is None:
                    raise ValueError('串口未打开')
                if image.mode != FirmwareMode.OPEN:
                    if self.device is None:
                        raise ValueError('请选择与固件匹配的设备 / Select the matching device')
                    if image.mode != {Protocol.SC: FirmwareMode.BUS, Protocol.PWM: FirmwareMode.PWM, Protocol.MODBUS: FirmwareMode.MODBUS}[self.bus.protocol]:
                        raise ValueError('固件协议与所选设备不匹配 / Firmware protocol does not match the device')
                options = UploadOptions(device_id=self.device.id if self.device else 1, mode=image.mode, binary=image.binary)
                firmware.upload(self.bus, image.data, options, self.cancellation, lambda a, t: self.emit('progress', a, t))
                self.device = None
                self.emit('device_cleared')
                return '传输完成；重新搜索并核验设备版本 / Transfer complete; search and verify version'
            case 'online_firmware' | 'online_parameters':
                if self.device is None:
                    raise ValueError('请选择设备')
                selected = self.device
                prefix = args[0] if name == 'online_firmware' else 's'
                if prefix == ' ': prefix = ''
                try:
                    response = firmware.fetch_online(f'{prefix}{selected.identity[3]}.{selected.identity[4]}')
                except Exception as exc:
                    if name != 'online_firmware': raise
                    logging.getLogger(__name__).warning('Online firmware request failed: %s', exc)
                    message = 'Server no returned!' if self.english else '服务器无返回!'
                    self.emit('firmware_message', message)
                    raise ValueError(message) from exc
                if name == 'online_firmware' and not response:
                    message = 'Server no returned!' if self.english else '服务器无返回!'
                    self.emit('firmware_message', message)
                    raise ValueError(message)
                try:
                    file = formats.parse_online_response(response.decode('utf-8'), firmware.MAX_FIRMWARE_SIZE if name == 'online_firmware' else 512)
                except Exception as exc:
                    if name == 'online_firmware': self.emit('firmware_message', str(exc))
                    raise
                if file is None:
                    if name != 'online_firmware': raise ValueError('没有在线参数 / No online parameters')
                    if self.english:
                        model, version = 'Model', 'Version'
                        message = 'No test firmware detected!' if prefix else 'No firmware detected!'
                    else:
                        model, version = '舵机型号', '固件版本'
                        message = '没有检测到测试固件!' if prefix else '没有检测到升级固件!'
                    self.emit('firmware_message', f'{model}:{selected.identity[3]}.{selected.identity[4]} [{selected.name}]\r\n{version}:{message}\r\n')
                    raise ValueError(message)
                extension = Path(file.filename).suffix.lstrip('.')
                if not extension:
                    if name == 'online_firmware': self.emit('firmware_message', '在线文件缺少扩展名')
                    raise ValueError('在线文件缺少扩展名')
                if name == 'online_firmware':
                    if self.bus is None:
                        raise ValueError('串口未打开')
                    mode = {Protocol.SC: FirmwareMode.BUS, Protocol.PWM: FirmwareMode.PWM, Protocol.MODBUS: FirmwareMode.MODBUS}[self.bus.protocol]
                    try:
                        image = formats.FirmwareImage.decode(extension, file.data, mode)
                    except Exception as exc:
                        self.emit('firmware_message', str(exc))
                        raise
                    display = online_firmware_text(selected, file, self.english, bool(prefix))
                    self.emit('firmware', image, file.filename, display)
                    return 'Online detection successful!' if self.english else '在线检测成功!'
                span = selected.profile.region_span('EPROM')
                data = formats.ParameterFile.decode(extension, file.data, span[0] if span else 0)
                self.emit('parameter_file', data, file.filename)
                return '在线参数已载入，等待写入 / Online parameters loaded for review'
            case 'config_source' | 'import_catalog' | 'update_catalog':
                if name == 'config_source':
                    source, = args
                    config_store.all(self.english, source)
                    self.source = source
                    result = f'配置来源 / Catalog source: {source.value}; 重新搜索 / Search again'
                elif name == 'import_catalog':
                    result = config_store.import_catalog(args[0], self.english)
                    self.source = config_store.Source.CACHE
                else:
                    self.english = args[0]
                    self.stop_background(); self.device = None
                    self.emit('device_cleared')
                    return config_store.update(self.english, lambda text: self.emit('notice', text))
                self.stop_background(); self.device = None
                self.parameter_cache.clear()
                self.emit('device_cleared')
                return result
            case 'sequence':
                config, = args
                self.check_sync(config.mode, config.ids); self.selected()
                if config.delay_ms <= 0 or config.first >= config.last or (not config.alternate and config.step <= 0):
                    raise ValueError('步长和延时必须有效 / Invalid step or delay')
                value = (config.last if self.sweep_position == config.first else config.first) if config.alternate else config.first
                self.sequence = RunningSequence(deepcopy(config), monotonic() + (0 if config.alternate else config.delay_ms / 1000), value,
                                                not config.alternate or value == config.first)
                return '自动运动开始 / Sequence started'
            case 'stop':
                self.sequence = None; self.emit('sequence_stopped')
                return '自动运动已停止 / Sequence stopped'
            case 'sequence_update':
                motion, mode, ids = args
                self.check_sync(mode, ids)
                if self.sequence:
                    self.sequence.config.motion = deepcopy(motion)
                    self.sequence.config.mode = mode
                    self.sequence.config.ids = list(ids)
                return ''
            case 'response_level':
                if self.bus is None:
                    raise ValueError('串口未打开')
                self.bus.set_response_level(args[0])
                return ''
            case 'language':
                self.stop_background()
                self.device = None
                self.emit('sequence_stopped'); self.emit('device_cleared')
                self.english = args[0]
                if self.bus:
                    self.catalog = config_store.load(self.bus.protocol, self.english, self.source)
                self.device = None
                return '语言已切换，请重新选择设备 / Language changed; select the device again'
            case 'shutdown':
                return ''
            case _:
                raise ValueError(f'Unknown worker command: {name}')

    def tick(self, now=None):
        if self.cancelled():
            return
        now = monotonic() if now is None else now
        if self.sequence and now >= self.sequence.next:
            running, self.sequence = self.sequence, None
            c = running.config
            if not c.alternate:
                running.value = min(2147483647, max(-2147483648, running.value + (c.step if running.toward_last else -c.step)))
                if running.value >= c.last:
                    running.toward_last = False
                if running.value <= c.first:
                    running.toward_last = True
            try:
                bus, selected = self.selected()
                device.motion(bus, selected, replace(c.motion, position=running.value), c.mode, c.ids)
            except Exception as exc:
                self.emit('error', str(exc)); self.emit('sequence_stopped')
            else:
                self.sweep_position = running.value
                running.next = now + c.delay_ms / 1000
                if c.alternate:
                    running.value = c.last if running.toward_last else c.first
                    running.toward_last = not running.toward_last
                self.sequence = running
        if self.cancelled():
            return
        if self.communication and self.page == 2 and self.device and self.bus:
            group = [d for id, d in sorted(self.known.items())
                     if communication.compatible(self.device, d) and self.found.get(id) == self.bus.protocol]
            if group:
                selected = group[self.comm_index % len(group)]
                self.comm_index += 1
                stats = self.stats.setdefault(selected.id, communication.Stats())
                try:
                    communication.test_step(self.bus, self.device, selected, stats)
                except Exception:
                    pass  # test_step records failed exchanges; continue the next group member.
                self.emit('communication_stats', deepcopy([self.stats[k] for k in sorted(self.stats)]), self.bus.tx_bytes, self.bus.rx_bytes)
        if self.cancelled():
            return
        if self.parameter_poll and self.page == 1 and self.device and now - self.last >= .1:
            self.last = now
            try:
                bus, selected = self.selected()
                result = parameters.read_poll(bus, selected)
            except Exception as exc:
                self.parameter_result(error=exc)
            else:
                self.parameter_result(result=result)
        if self.cancelled():
            return
        if (self.poll or self.parameter_poll) and self.device and now - self.last_torque_check >= .5:
            self.last_torque_check = now
            try: state = torque.read(self.bus, self.device)
            except Exception: state = None
            self.emit('torque_state', state)
        if self.poll and self.device and now - self.last >= self.interval:
            self.last = now
            started = perf_counter_ns()
            try:
                bus, selected = self.selected()
                feedback = device.feedback(bus, selected)
            except Exception as exc:
                self.poll = False
                self.emit('torque_state', None)
                self.emit('error', f'反馈已停止 / Feedback stopped: {exc}')
            else:
                self.emit('feedback', feedback, (perf_counter_ns() - started) // 1000, bus.tx_bytes, bus.rx_bytes)


class Worker:
    def __init__(self):
        self.commands, self.events = Queue(16), Queue()
        self._wakeup, self._wakeup_lock = None, Lock()
        self.cancel, self.shutdown, self.finished = Event(), Event(), Event()
        self.scan_selection = _ScanSelection()
        self._thread = Thread(target=self._run, name='FD serial worker', daemon=True)
        self._thread.start()

    def request_scan_selection(self, id):
        if not isinstance(id, int) or not 0 <= id <= 253:
            raise ValueError('Scan selection ID must be in 0..253')
        if not self.shutdown.is_set() and not self.cancel.is_set():
            self.scan_selection.request(id)

    def set_wakeup(self, callback):
        with self._wakeup_lock:
            self._wakeup = callback

    def _wake_ui(self):
        with self._wakeup_lock:
            if self._wakeup is not None:
                try:
                    self._wakeup()
                except Exception:
                    logging.exception('UI wakeup failed; timer fallback remains active')

    def post(self, name, *args):
        if name == 'shutdown':
            self.shutdown.set()
            return
        if self.shutdown.is_set() or self.finished.is_set():
            raise RuntimeError('Worker has shut down')
        self.commands.put_nowait((name, *deepcopy(args)))

    def _run(self):
        session = Session(self.events, self.cancel, self.shutdown)
        session.scan_selection = self.scan_selection
        try:
            while not self.shutdown.is_set():
                try:
                    name, *args = self.commands.get(timeout=.005)
                except Empty:
                    pass
                else:
                    if name == 'shutdown' or self.shutdown.is_set():
                        break
                    quiet = name in ('poll', 'page', 'response_level', 'sequence_update')
                    mutation = name in ('write', 'import', 'restore', 'calibrate', 'backup', 'upload')
                    if mutation:
                        session.stop_background(); session.emit('sequence_stopped')
                    try:
                        result = session.execute(name, *args)
                        ok = True
                    except Exception as exc:
                        ok, result = False, str(exc)
                    if self.shutdown.is_set():
                        break
                    if mutation and not ok:
                        session.device = None; session.parameter_cache.clear(); session.emit('device_cleared')
                        if session.bus:
                            try:
                                session.emit('connection_settings', session.bus.baud(), session.bus.parity())
                            except Exception:
                                pass
                    if mutation and ok and not session.cancelled():
                        session.parameter_poll = session.page == 1 and session.device is not None
                    if quiet:
                        if not ok:
                            session.emit('error', result)
                    else:
                        session.emit('done', ok, result)
                        self._wake_ui()
                if not self.shutdown.is_set():
                    session.tick()
        except Exception as exc:
            session.emit('error', f'Worker stopped: {exc}')
        finally:
            try:
                session.close()
            except Exception as exc:
                session.emit('error', f'Serial close failed: {exc}')
            self.finished.set()
            self._wake_ui()
