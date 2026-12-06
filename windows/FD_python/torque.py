"""Read actual enable state, including failed and deferred command outcomes."""
from copy import copy
from . import device
from .protocol import Protocol, WriteMode


def read(bus, selected):
    address = 129 if bus.protocol == Protocol.MODBUS else selected.debug.torque_switch
    if not address:
        raise ValueError('设备未提供扭矩使能寄存器 / Torque enable register unavailable')
    data = bus.read(selected.id, address, 1)
    if len(data) != (2 if bus.protocol == Protocol.MODBUS else 1):
        raise ValueError('扭矩状态响应长度错误 / Incomplete torque state')
    value = int.from_bytes(data, 'little')
    if value not in (0, 1):
        raise ValueError(f'未知扭矩状态 / Unknown torque state: {value}')
    return bool(value)


def apply(bus, selected, on, mode, ids, cancelled=lambda: False):
    if (bus.protocol != Protocol.MODBUS and not selected.debug.torque_switch) or cancelled():
        return None, False, "扭矩操作不可用或已取消 / Torque unavailable or cancelled"
    failure = None
    try:
        device.torque(bus, selected, on, mode, ids)
    except Exception as error:
        failure = str(error)
    state, failures = None, []
    targets = list(ids) if failure is None and mode == WriteMode.SYNC else [selected.id]
    for ident in targets:
        if cancelled():
            failures.append("操作已取消；扭矩可能已改变 / Cancelled; torque may have changed"); break
        target = copy(selected); target.id = ident
        try:
            observed = read(bus, target)
            if ident == selected.id: state = observed
            if failure is None and mode != WriteMode.DEFERRED and observed != on:
                failures.append(f'ID {ident}: 扭矩状态与请求不符 / Torque state differs from request')
        except Exception as error:
            failures.append(f'ID {ident}: {error}')
    if not cancelled() and selected.id not in targets:
        try: state = read(bus, selected)
        except Exception: pass
    if failure is not None: failures.insert(0, failure)
    if failures: return state, False, '; '.join(failures)
    return state, True, ('扭矩指令已排队，等待异步执行 / Torque queued; waiting for Action'
                         if mode == WriteMode.DEFERRED else '扭矩使能状态已读回确认 / Torque enable state verified')
