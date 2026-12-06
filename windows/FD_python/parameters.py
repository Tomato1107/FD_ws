"""Validated parameter plans; all validation precedes device writes."""
from dataclasses import dataclass
import time
from .protocol import Protocol, WriteMode
from .formats import ParameterKind, ParameterFile, Segment
from .device import identity


def unit(protocol):
    return 2 if protocol == Protocol.MODBUS else 1


def wire_endian(protocol, device):
    return 0 if protocol == Protocol.MODBUS else device.endian


def named(profile, names):
    names = [n.lower() for n in names]
    return next((r for r in profile.registers if r.name.lower() in names), None)


def lock_address(protocol, device):
    register = named(device.profile, ['Lock','EPROM Lock Sign','锁标志'])
    return 133 if protocol == Protocol.MODBUS else register.address if register else None


def baud_settings(value, protocol):
    rates = [256000,128000,115200,57600,56000,38400,19200,14400,9600,4800] if protocol == Protocol.MODBUS else [1000000,500000,250000,128000,115200,76800,57600,38400,19200,14400,9600,4800]
    parity = value >> 4
    if not 0 <= parity <= 2 or value & 15 >= len(rates):
        raise ValueError('Parameter specifies an unsupported baud-rate or parity code')
    return rates[value & 15], parity


def spans(profile):
    result, seen = [], set()
    for register in profile.registers:
        if register.region in seen:
            continue
        seen.add(register.region)
        span = profile.region_span(register.region)
        if not span or not span[1]:
            raise ValueError(f'Invalid {register.region} memory range')
        result.append((register.region, *span))
    return result


def read_range(bus, device_id, address, count):
    maximum, data = (29 if bus.protocol == Protocol.MODBUS else 253), bytearray()
    for offset in range(0, count, maximum):
        chunk = min(count - offset, maximum)
        if address + offset > 65535:
            raise ValueError('Read address overflow')
        value = bus.read(device_id, address + offset, chunk)
        if len(value) != chunk * unit(bus.protocol):
            raise ValueError('Incomplete parameter read')
        data.extend(value)
    return bytes(data)


def _decode_regions(protocol, device, regions):
    result = []
    for register in device.profile.registers:
        if register.name == 'NULL' or register.region not in regions:
            continue
        start,data = regions[register.region]
        offset = (register.address - start) * unit(protocol)
        length = register.width * unit(protocol)
        if offset < 0 or offset + length > len(data):
            raise ValueError('Register exceeds its memory range')
        value = register.decode_bytes(data[offset:offset+length],protocol,wire_endian(protocol,device))
        result.append((register.address,value))
    return result


def _response_level(bus, device, values):
    register = named(device.profile,['Ack Level','Status Return Level','应答状态级别'])
    if register:
        for address,value in values:
            if address == register.address:
                bus.set_response_level(value != 0)
                break


def read_all(bus, device):
    regions = {region:(address,read_range(bus,device.id,address,count)) for region,address,count in spans(device.profile)}
    result = _decode_regions(bus.protocol,device,regions)
    _response_level(bus,device,result)
    return result


@dataclass
class PollResult:
    values: list
    any_success: bool
    failures: list


def read_poll(bus, device):
    order = ['INFO','EPROM','SRAM','RONLY','DEFAULT'] if bus.protocol == Protocol.MODBUS else ['EPROM1','SRAM1','EPROM','SRAM','DEFAULT']
    ranges = {region:(address,count) for region,address,count in spans(device.profile)}
    unknown = set(ranges) - set(order)
    if unknown:
        raise ValueError('Unknown parameter regions: '+ ', '.join(sorted(unknown)))
    regions,failures,any_success = {},[],False
    for region in order:
        if region not in ranges:
            continue
        address,count = ranges[region]
        try:
            data = read_range(bus,device.id,address,count)
        except Exception as error:
            failures.append((region,str(error)))
            continue
        regions[region] = (address,data)
        any_success |= bus.protocol == Protocol.MODBUS or region != 'DEFAULT'
    values = _decode_regions(bus.protocol,device,regions)
    _response_level(bus,device,values)
    return PollResult(values,any_success,failures)


def save_regions(protocol):
    return {Protocol.PWM:['EPROM'], Protocol.MODBUS:['INFO','EPROM','DEFAULT'], Protocol.SC:['EPROM','DEFAULT','EPROM1']}[protocol]


def save(bus, device):
    segments = []
    for region in save_regions(bus.protocol):
        span = device.profile.region_span(region)
        if span:
            address,count = span
            data = read_range(bus,device.id,address,count)
            size = unit(bus.protocol)
            values = [int.from_bytes(data[i:i+size],'little') for i in range(0,len(data),size)]
            segments.append(Segment(address,values))
        elif region != 'EPROM1':
            segments.append(Segment(0,[]))
    result = ParameterFile({Protocol.PWM:ParameterKind.DAT,Protocol.SC:ParameterKind.XDAT,Protocol.MODBUS:ParameterKind.MDAT}[bus.protocol],segments)
    result.encode()
    return result


@dataclass
class Operation:
    kind: str
    address: int = 0
    data: bytes = b''
    bulk: bool = False
    value: object = None


def write(address, raw, protocol):
    return Operation('write',address,raw.to_bytes(2,'little') if protocol == Protocol.MODBUS else bytes([raw & 255]))


def bulk(address, data, protocol, operations):
    maximum = 54 if protocol == Protocol.MODBUS else 252
    for offset in range(0,len(data),maximum):
        target = address + offset // unit(protocol)
        if target > 65535:
            raise ValueError('Write address overflow')
        operations.append(Operation('write',target,data[offset:offset+maximum],protocol == Protocol.MODBUS))


def unlock(operations, protocol, device, factory):
    if protocol != Protocol.MODBUS:
        torque = named(device.profile,['Torque Enable','扭矩开关'])
        if torque:
            operations.append(write(torque.address,0,protocol))
    lock = lock_address(protocol,device)
    if lock is not None:
        operations.append(write(lock,128 if factory and protocol == Protocol.MODBUS else 0,protocol))


def relock(operations, protocol, device):
    lock = lock_address(protocol,device)
    if lock is not None:
        operations.append(write(lock,1,protocol))


def segment_bytes(segment, protocol):
    return b''.join(v.to_bytes(unit(protocol),'little') for v in segment.values)


def validate_identity(protocol, device, file):
    if protocol == Protocol.PWM:
        values = file.segments[0].values
        if len(values) < 4:
            raise ValueError('PWM parameter file has no complete identity')
        version = [values[2],values[1],device.endian,values[0],device.identity[4]]
    else:
        version = file.identity(device.endian)
    profile = device.profile
    if not version or version[0] != profile.major or not profile.minor_start <= version[1] <= profile.minor_end or version[2] != device.endian or list(version[3:5]) != list(device.identity[3:5]):
        marker = 'FD_PARAMETER_MISMATCH: ' if protocol != Protocol.PWM and version else ''
        raise ValueError(f'{marker}Parameter identity {version} does not match device {device.identity}')


def import_plan(protocol, device, file):
    file.encode()
    if file.kind != {Protocol.PWM:ParameterKind.DAT,Protocol.MODBUS:ParameterKind.MDAT,Protocol.SC:ParameterKind.XDAT}[protocol]:
        raise ValueError('Parameter format does not match the selected protocol')
    validate_identity(protocol,device,file)
    operations = []
    for region,segment in zip(save_regions(protocol),file.segments):
        span = device.profile.region_span(region)
        if not segment.values:
            if span:
                raise ValueError(f'Missing {region} parameter data')
            continue
        if span is None:
            raise ValueError(f'Device has no {region} region')
        start,count = span
        if segment.address != start or len(segment.values) != count:
            raise ValueError(f'{region} segment does not match the selected device complete memory range')
        adjusted = Segment(segment.address,list(segment.values))
        id_register = named(device.profile,['ID'])
        if id_register and id_register.region == region:
            adjusted.values[id_register.address-start] = device.id
        baud = named(device.profile,['baud rate','波特率'])
        settings = baud_settings(adjusted.values[baud.address-start],protocol) if baud and baud.region == region else None
        response = named(device.profile,['Ack Level','Status Return Level','应答状态级别'])
        response = adjusted.values[response.address-start] != 0 if response and response.region == region else None
        unlock(operations,protocol,device,region in ('INFO','DEFAULT'))
        if response is not None:
            operations.append(Operation('response',value=response))
        bulk(start,segment_bytes(adjusted,protocol),protocol,operations)
        if settings:
            operations.append(Operation('settings',value=settings))
        relock(operations,protocol,device)
    if protocol == Protocol.MODBUS:
        operations.extend([write(133,64,protocol),write(134,16,protocol),Operation('command',value=65)])
    elif protocol == Protocol.SC:
        unlock(operations,protocol,device,False)
        operations.extend([Operation('command',value=9),Operation('command',value=8)])
    return operations


def write_plan(protocol, device, address, value, allow_defaults=False):
    register = device.profile.register(address)
    if register is None:
        raise ValueError('Address is not in the selected device profile')
    if not (register.writable() or allow_defaults and register.default_only()):
        raise ValueError('Factory/default-only registers require the restricted-edit switch' if register.default_only() else 'Register is read-only')
    data = register.encode_bytes(value,protocol,wire_endian(protocol,device))
    is_id = register.name.lower() == 'id'
    if is_id and not (1 if protocol == Protocol.MODBUS else 0) <= value <= (247 if protocol == Protocol.MODBUS else 253):
        raise ValueError('Invalid device ID')
    settings = baud_settings(value,protocol) if register.name.lower() == 'baud rate' or register.name == '波特率' else None
    persistent = register.region in ('EPROM','EPROM1','DEFAULT','INFO')
    operations = []
    if persistent:
        unlock(operations,protocol,device,register.region in ('INFO','DEFAULT'))
    elif protocol != Protocol.MODBUS:
        torque = named(device.profile,['Torque Enable','扭矩开关'])
        if torque:
            operations.append(write(torque.address,0,protocol))
    if register.name.lower() in ('ack level', 'status return level') or register.name == '应答状态级别':
        operations.append(Operation('response',value=value != 0))
    operations.append(Operation('write',address,data))
    if is_id:
        operations.append(Operation('id',value=value))
    if settings:
        operations.append(Operation('settings',value=settings))
    if persistent:
        relock(operations,protocol,device)
    return operations


def verify_device(bus, device):
    protocol = bus.protocol
    data = read_range(bus,device.id,0,5 if protocol == Protocol.SC else 4)
    version = identity(protocol,data)
    if protocol != Protocol.SC:
        version[2] = device.endian
    if protocol == Protocol.PWM:
        version[4] = device.identity[4]
    if list(version) != list(device.identity):
        raise ValueError('Connected device identity changed; search and select the device again before writing')


def execute(bus, device, operations):
    device_id, previous = device.id, bus.timeout_ms()
    bus.set_timeout(500)
    error = None
    try:
        for operation in operations:
            if operation.kind == 'write':
                if operation.bulk:
                    bus.write_registers(device_id,operation.address,operation.data)
                else:
                    bus.write(device_id,operation.address,operation.data,WriteMode.NORMAL)
                time.sleep(0.1)
            elif operation.kind == 'settings':
                bus.set_baud(operation.value[0])
                bus.set_parity(operation.value[1])
            elif operation.kind == 'response':
                bus.set_response_level(operation.value)
            elif operation.kind == 'id':
                device_id = operation.value
            elif operation.kind == 'command':
                bus.command(device_id,operation.value)
            else:
                raise ValueError(f'Unknown parameter operation {operation.kind}')
    except Exception as failure:
        error = RuntimeError(f'Parameter operation failed: {failure}. Device parameters may be partly changed; read them again.')
        lock = lock_address(bus.protocol,device)
        if lock is not None:
            try:
                bus.write(device_id,lock,b'\x01\0' if bus.protocol == Protocol.MODBUS else b'\x01',WriteMode.NORMAL)
            except Exception as cleanup:
                error = RuntimeError(f'{error} Re-lock also failed: {cleanup}')
    try:
        bus.set_timeout(previous)
    except Exception as restore:
        error = RuntimeError(f'{error or "Parameters written"}; timeout restoration failed: {restore}')
    if error is not None:
        raise error


def apply(bus, device, file):
    operations = import_plan(bus.protocol,device,file)
    verify_device(bus,device)
    execute(bus,device,operations)


def check_id_collision(protocol, device, address, value, devices, selected_index):
    """Match FD 0x4054C0: exclude the selected row, without probing the bus."""
    id_register = named(device.profile, ['ID'])
    is_id = address == 10 if protocol == Protocol.MODBUS else id_register is not None and address == id_register.address
    if is_id and any(index != selected_index and other.id == (value & 255) for index, other in enumerate(devices)):
        raise ValueError('FD_DUPLICATE_ID: The current ID servo already exists in the bus')


def write_value(bus, device, address, value):
    write_value_with_defaults(bus,device,address,value,False)


def write_value_with_defaults(bus, device, address, value, allow_defaults):
    operations = write_plan(bus.protocol,device,address,value,allow_defaults)
    verify_device(bus,device)
    execute(bus,device,operations)


def changed_id(device, address, value):
    register = device.profile.register(address)
    return value if register and register.name.lower() == 'id' and 0 <= value <= 253 else None
