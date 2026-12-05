"""Original parameter/firmware formats with complete pre-write validation."""
from dataclasses import dataclass
from enum import Enum
import base64
import json
import re


@dataclass
class FirmwareImage:
    data: bytes
    mode: object
    binary: bool
    base_address: int = 0

    @classmethod
    def decode(cls, extension, data, hex_mode):
        from .firmware import FirmwareMode, MAX_FIRMWARE_SIZE
        ext = extension.lstrip('.').lower()
        modes = {'bin': FirmwareMode.BUS, 'fbin': FirmwareMode.PWM, 'mbin': FirmwareMode.MODBUS, 'xbin': FirmwareMode.OPEN, 'hex': hex_mode}
        if ext not in modes:
            raise ValueError(f'Unsupported firmware extension: {ext}')
        mode = modes[ext]
        if ext == 'hex':
            if mode == FirmwareMode.OPEN:
                raise ValueError('The original HEX transfer does not support open mode')
            address, payload = decode_hex(data)
            return cls(payload, mode, False, address)
        if not 1 <= len(data) <= MAX_FIRMWARE_SIZE:
            raise ValueError(f'Binary firmware must contain 1 to {MAX_FIRMWARE_SIZE} bytes')
        return cls(bytes(data), mode, True)


def decode_hex(data):
    from .firmware import MAX_FIRMWARE_SIZE
    if len(data) > 1024 * 1024:
        raise ValueError('HEX file exceeds 1 MiB')
    records = []
    for line, row in enumerate(data.decode('ascii').splitlines(), 1):
        if not re.fullmatch(r':[0-9a-fA-F]{10,}', row) or len(row) % 2 != 1:
            raise ValueError(f'HEX line {line}: invalid record syntax')
        value = bytes.fromhex(row[1:])
        count, address, kind = value[0], int.from_bytes(value[1:3], 'big'), value[3]
        if len(value) != count + 5 or sum(value) % 256:
            raise ValueError(f'HEX line {line}: count or checksum mismatch')
        payload = value[4:-1]
        if kind == 0:
            if not 1 <= count <= 16 or address + count > 65536:
                raise ValueError(f'HEX line {line}: unsupported data range')
            records.append((address, payload))
        elif kind == 1 and count == 0 and address == 0:
            pass
        elif kind in (2, 4) and count == 2 and address == 0 and payload == b'\0\0':
            pass
        elif kind in (3, 5) and count == 4 and address == 0:
            pass
        else:
            raise ValueError(f'HEX line {line}: unsupported record or extended address')
    if not records:
        raise ValueError('HEX file has no data records')
    records.sort(key=lambda row: row[0])
    start, end = records[0][0], max(a + len(b) for a, b in records)
    if end - start > MAX_FIRMWARE_SIZE:
        raise ValueError('HEX image exceeds the original 16-bit transfer length')
    output = bytearray(b'\xff' * (end - start))
    for address, payload in records:
        output[address - start:address - start + len(payload)] = payload
    return start, bytes(output)


class ParameterKind(Enum):
    DAT = 'dat'
    XDAT = 'xdat'
    MDAT = 'mdat'

    @classmethod
    def from_extension(cls, extension):
        return cls(extension.lstrip('.').lower())

    def extension(self):
        return self.value


@dataclass
class Segment:
    address: int
    values: list[int]


@dataclass
class ParameterFile:
    kind: ParameterKind
    segments: list[Segment]

    @classmethod
    def decode(cls, extension, data, dat_address=0):
        kind = ParameterKind.from_extension(extension)
        if not 1 <= len(data) <= 512:
            raise ValueError('Parameter file must contain 1 to 512 bytes')
        segments = []
        if kind == ParameterKind.DAT:
            segments = [Segment(dat_address, list(data))]
        else:
            unit, cursor = (2 if kind == ParameterKind.MDAT else 1), 0
            while cursor < len(data):
                if len(segments) == 3 or cursor + 2 * unit > len(data):
                    raise ValueError('Extra or truncated parameter segment header')
                address = int.from_bytes(data[cursor:cursor + unit], 'little')
                count = int.from_bytes(data[cursor + unit:cursor + 2 * unit], 'little')
                cursor += 2 * unit
                end = cursor + count * unit
                if end > len(data):
                    raise ValueError('Truncated parameter segment payload')
                segments.append(Segment(address, [int.from_bytes(data[i:i + unit], 'little') for i in range(cursor, end, unit)]))
                cursor = end
        result = cls(kind, segments)
        result.validate()
        return result

    def validate(self):
        if len(self.segments) not in {ParameterKind.DAT: (1,), ParameterKind.XDAT: (2, 3), ParameterKind.MDAT: (3,)}[self.kind]:
            raise ValueError(f'Invalid segment count for {self.kind.value}')
        limit = 65536 if self.kind == ParameterKind.MDAT else 256
        count_limit = {ParameterKind.DAT: 256, ParameterKind.XDAT: 255, ParameterKind.MDAT: 65535}[self.kind]
        for segment in self.segments:
            if not 0 <= segment.address < limit or len(segment.values) > count_limit or segment.address + len(segment.values) > limit:
                raise ValueError('Parameter segment exceeds its address or length range')
            if any(not 0 <= v < limit for v in segment.values):
                raise ValueError('Parameter value outside file range')
        if not self.segments[0].values:
            raise ValueError('The first parameter segment is empty')

    def encode(self):
        self.validate()
        unit = 2 if self.kind == ParameterKind.MDAT else 1
        output = bytearray()
        for segment in self.segments:
            if self.kind != ParameterKind.DAT:
                output.extend(segment.address.to_bytes(unit, 'little'))
                output.extend(len(segment.values).to_bytes(unit, 'little'))
            for value in segment.values:
                output.extend(value.to_bytes(unit, 'little'))
        if len(output) > 512:
            raise ValueError('Parameter file exceeds the original 512-byte file buffer')
        return bytes(output)

    def identity(self, device_endian):
        self.validate()
        values = self.segments[0].values
        if self.kind == ParameterKind.DAT:
            return None
        if self.kind == ParameterKind.XDAT:
            if len(values) < 5:
                raise ValueError('XDAT has no complete identity in its first segment')
            return list(values[:5])
        if len(values) < 2 or values[0] // 100 > 255 or values[1] // 100 > 255:
            raise ValueError('MDAT has no valid identity in its first segment')
        return [values[0] // 100, values[0] % 100, device_endian, values[1] // 100, values[1] % 100]


@dataclass
class OnlineFile:
    filename: str
    data: bytes
    version: str | None = None
    model: str | None = None
    created_date_ms: int | None = None


def _text(obj, name):
    value = obj.get(name)
    if value is None or isinstance(value, str):
        return value
    if isinstance(value, (int, float)) and not isinstance(value, bool):
        return str(value)
    raise ValueError(f'Online response field {name} must be text or a number')


def parse_online_response(text, max_bytes):
    if len(text.encode('utf-8')) > max_bytes * 3 + 65536:
        raise ValueError('Online response exceeds the configured size limit')
    def invalid_constant(value):
        raise ValueError(f'Invalid JSON number: {value}')
    outer = json.loads(text, parse_constant=invalid_constant)
    if not isinstance(outer, dict) or 'data' not in outer:
        raise ValueError('Online response has no data field')
    data = outer['data']
    if data is None or isinstance(data, str) and data.strip() in ('', 'null'):
        return None
    if isinstance(data, str):
        data = json.loads(data, parse_constant=invalid_constant)
    if not isinstance(data, dict):
        raise ValueError('Online response data must be an object')
    name = _text(data, 'filename')
    if not name or name in ('.', '..') or name.endswith(('.', ' ')) or any(ord(c) < 32 or 127 <= ord(c) <= 159 or c in '/\\:*?"<>|' for c in name):
        raise ValueError('Online response filename is not a safe basename')
    encoded = data.get('wenjian')
    if not isinstance(encoded, str):
        raise ValueError('Online response has no Base64 wenjian string')
    encoded = encoded.replace('\r', '').replace('\n', '')
    if len(encoded) > ((max_bytes + 2) // 3) * 4:
        raise ValueError('Online file exceeds the configured size limit')
    payload = base64.b64decode(encoded, validate=True)
    if base64.b64encode(payload).decode('ascii') != encoded:
        raise ValueError('Invalid online file Base64 padding or trailing bits')
    if len(payload) > max_bytes:
        raise ValueError('Online file exceeds the configured size limit')
    date = _text(data, 'createdDate')
    if date is not None and not re.fullmatch(r'[+-]?[0-9]+', date):
        raise ValueError('createdDate is not an integer timestamp in milliseconds')
    date = None if date is None else int(date)
    if date is not None and not -(1 << 63) <= date < (1 << 63):
        raise ValueError('createdDate is outside the integer timestamp range')
    return OnlineFile(name, payload, _text(data, 'banben'), _text(data, 'xinghao'), date)
