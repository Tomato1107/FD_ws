"""Device identity, feedback and control operations translated from traced handlers."""
from dataclasses import dataclass
import math
from .catalog import Catalog, Profile, DebugProfile, _signed
from .protocol import Protocol, WriteMode


@dataclass
class Device:
    id: int
    identity: list[int]
    endian: int
    name: str
    profile: Profile
    debug: DebugProfile


@dataclass
class Feedback:
    values: list[float]
    status: int
    goal_speed: float
    raw_csv: list[int] | None


@dataclass
class Motion:
    position: int
    acceleration: int
    speed: int
    torque: int


def identity(protocol, data):
    if protocol == Protocol.SC and len(data) == 5:
        return list(data)
    if protocol == Protocol.PWM and len(data) == 4:
        return [data[2], data[1], 255, data[0], 255]
    if protocol == Protocol.MODBUS and len(data) == 8:
        firmware, model = int.from_bytes(data[:2], 'little'), int.from_bytes(data[2:4], 'little')
        if firmware // 100 > 255 or model // 100 > 255:
            raise ValueError('Device version does not fit the original identity format')
        return [firmware // 100, firmware % 100, 255, model // 100, model % 100]
    raise ValueError('Device identity response has the wrong length')


def _model_matches(model, version):
    return model.major == version[3] and (version[2] == 255 or model.endian == version[2] and model.minor_start <= version[4] <= model.minor_end)


def resolve(device_id, version, catalog):
    version = list(version)
    model = next((m for m in catalog.models if _model_matches(m, version)), None)
    if model is None:
        raise ValueError(f'Unknown device model {version[3]}.{version[4]} / byte order {version[2]}')
    if version[2] == 255:
        version[2] = model.endian
    endian = version[2]
    if endian not in (0, 1):
        raise ValueError('Device byte order could not be established')
    profile = catalog.profile_for_endian(version[0], version[1], endian)
    debug = catalog.debug_profile_for_endian(version[0], version[1], endian)
    if profile is None or debug is None:
        raise ValueError(f'No memory/debug profile for firmware {version[0]}.{version[1]} / byte order {endian}')
    if debug.position_scale == 0:
        raise ValueError('Device configuration has a zero position scale')
    return Device(device_id, version, endian, model.name, profile, debug)


def identify(bus, device_id, catalog):
    return resolve(device_id, identity(bus.protocol, bus.read(device_id, 0, 5 if bus.protocol == Protocol.SC else 4)), catalog)


def identify_auto(bus, device_id, english):
    return identify_auto_with_catalogs(bus, device_id, *(Catalog.embedded(p, english) for p in (Protocol.SC, Protocol.PWM, Protocol.MODBUS)))


def identify_auto_with_catalogs(bus, device_id, sc, pwm, modbus):
    previous = bus.protocol
    bus.protocol = Protocol.SC
    try:
        try:
            data = bus.read(device_id, 0, 9)
        except Exception as sc_error:
            if device_id > 247:
                raise
            bus.protocol = Protocol.MODBUS
            try:
                version = identity(Protocol.MODBUS, bus.read(device_id, 0, 4))
                version[2] = 1
                device = resolve(device_id, version, modbus)
                return Protocol.MODBUS, device
            except Exception as error:
                raise ValueError(f'SCServo: {sc_error}; Modbus: {error}') from error
        version = identity(Protocol.SC, data[:5])
        if any(_model_matches(m, version) for m in sc.models):
            device, protocol = resolve(device_id, version, sc), Protocol.SC
        else:
            device, protocol = resolve(device_id, identity(Protocol.PWM, data[:4]), pwm), Protocol.PWM
        bus.protocol = protocol
        return protocol, device
    except Exception:
        bus.protocol = previous
        raise


def signed_magnitude(value, bit):
    mask = 1 << bit
    return _signed(-(value & ~mask) if value & mask else value)


def decode_feedback(protocol, endian, data, packet_status):
    if endian not in (0, 1):
        raise ValueError('Device byte order is unknown')
    def word(offset, sign=None):
        if offset + 2 > len(data):
            return math.nan
        raw = int.from_bytes(data[offset:offset + 2], 'little' if protocol == Protocol.MODBUS or endian == 0 else 'big')
        return float(signed_magnitude(raw, sign) if sign is not None else _signed(raw))
    def byte(offset):
        return float(data[offset]) if offset < len(data) else math.nan
    def unsigned(offset):
        return float(int.from_bytes(data[offset:offset + 2], 'little')) if offset + 2 <= len(data) else math.nan
    if protocol == Protocol.SC:
        values = [word(0,15),word(11,15),word(4,10),word(2,15),word(13,15),byte(7),byte(6)/10,byte(10)]
        status, speed, error = packet_status, word(15,15), byte(9)
    elif protocol == Protocol.PWM:
        values = [word(0),word(6),word(4),word(2),word(10),byte(8),byte(9)/10,byte(12)]
        status, speed, error = packet_status, word(14), byte(13)
    else:
        values = [word(2),word(16),word(6),word(4),word(14),unsigned(10),unsigned(8)/10,unsigned(12)]
        status, speed, error = data[0] if data else 0, word(18), word(0)
    csv = values.copy()
    csv[6], csv[7] = csv[6] * 10, error
    raw_csv = [max(-32768,min(32767,int(v))) for v in csv] if all(math.isfinite(v) for v in csv) else None
    return Feedback(values, status, speed, raw_csv)


def feedback(bus, device):
    count = device.debug.feedback_end - device.debug.feedback_start + 1
    if not 1 <= count <= 65535:
        raise ValueError('Invalid configured feedback range')
    data = bus.read(device.id, device.debug.feedback_start, min(count, 29 if bus.protocol == Protocol.MODBUS else 17))
    return decode_feedback(bus.protocol, device.endian, data, bus.last_status)


def _bounded(value, low, high, name):
    if not low <= value <= high:
        raise ValueError(f'{name} must be in {low}..{high}')
    return value


def _magnitude(value, bit, name):
    if abs(value) >= 1 << bit:
        raise ValueError(f'{name} magnitude exceeds its {bit}-bit field')
    return abs(value) | ((1 << bit) if value < 0 else 0)


def _word(value, endian):
    if endian not in (0, 1):
        raise ValueError('Device byte order is unknown')
    return (value & 65535).to_bytes(2, 'little' if endian == 0 else 'big')


def motion_payload(protocol, device, motion):
    position = _bounded(motion.position, -30719, 30719, 'Position')
    if protocol == Protocol.PWM:
        return device.debug.target_position, _word(position, device.endian)
    if protocol == Protocol.MODBUS:
        speed = _bounded(motion.speed, -32768, 32767, 'Speed')
        acceleration = _bounded(motion.acceleration, 0, 65535, 'Acceleration')
        values = [position] if speed == 0 or acceleration == 0 else [position, 1, acceleration, speed]
        return 128, b''.join(_word(v, 0) for v in values)
    data = bytes([_bounded(motion.acceleration, 0, 255, 'Acceleration')])
    data += b''.join(_word(_magnitude(v,b,n),device.endian) for v,b,n in [(position,15,'Position'),(motion.torque,10,'Torque'),(motion.speed,15,'Speed')])
    return device.debug.control_start, data


def _compatible_mode(protocol, mode):
    if protocol != Protocol.SC and mode != WriteMode.NORMAL:
        raise ValueError('The original supports synchronized/deferred motion only for SCServo devices')


def motion(bus, device, value, mode=WriteMode.NORMAL, ids=()):
    _compatible_mode(bus.protocol, mode)
    address, data = motion_payload(bus.protocol, device, value)
    if mode == WriteMode.SYNC:
        bus.sync_write(ids, address, data)
    else:
        bus.write(device.id, address, data, mode)


def torque(bus, device, on, mode=WriteMode.NORMAL, ids=()):
    _compatible_mode(bus.protocol, mode)
    address, data = (129, bytes([bool(on), 0])) if bus.protocol == Protocol.MODBUS else (device.debug.torque_switch, bytes([bool(on)]))
    if mode == WriteMode.SYNC:
        bus.sync_write(ids, address, data)
    else:
        bus.write(device.id, address, data, mode)


def named_address(device, names):
    return next((r.address for r in device.profile.registers if r.name in names), None)


def temporary_timeout(bus, action):
    previous = bus.timeout_ms()
    bus.set_timeout(500)
    error = None
    try:
        action(bus)
    except Exception as failure:
        error = failure
    try:
        bus.set_timeout(previous)
    except Exception as restore_error:
        raise RuntimeError(f'{error or "Operation finished"}; restoring serial timeout failed: {restore_error}') from restore_error
    if error is not None:
        raise error


def unlock(bus, device):
    torque_address = named_address(device, ['扭矩开关','Torque Enable'])
    lock = named_address(device, ['锁标志','Lock','EPROM Lock Sign'])
    for address in [torque_address, lock]:
        if address is not None:
            bus.write(device.id, address, b'\0', WriteMode.NORMAL)
    return torque_address


def calibrate(bus, device):
    if bus.protocol == Protocol.PWM:
        raise ValueError('The original does not provide median calibration for PWM devices')
    def action(bus):
        if bus.protocol == Protocol.MODBUS:
            bus.write(device.id, 134, b'\x04\0', WriteMode.NORMAL)
        else:
            address = unlock(bus, device)
            bus.command(device.id, 11)
            if address is not None:
                bus.write(device.id, address, b'\x80', WriteMode.NORMAL)
    temporary_timeout(bus, action)


def _internal(bus, device, mb_value, instruction):
    def action(bus):
        if bus.protocol == Protocol.MODBUS:
            bus.write(device.id, 133, b'\x40\0', WriteMode.NORMAL)
            bus.write(device.id, 134, bytes([mb_value,0]), WriteMode.NORMAL)
        else:
            unlock(bus, device)
            bus.command(device.id, instruction)
    temporary_timeout(bus, action)


def restore(bus, device):
    _internal(bus, device, 8, 6)


def backup(bus, device):
    _internal(bus, device, 16, 9)
