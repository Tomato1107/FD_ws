"""GBK configuration tables and original signed register conversions."""
from dataclasses import dataclass, field
from pathlib import Path
from .protocol import Protocol


def _int(text, low=0, high=65535):
    if not text or text.strip() != text or any(c not in '+-0123456789' for c in text):
        raise ValueError(f'Invalid configuration integer: {text!r}')
    value = int(text)
    if not low <= value <= high:
        raise ValueError(f'Configuration integer outside {low}..{high}: {value}')
    return value


def _signed(value, bits=16):
    value &= (1 << bits) - 1
    return value - (1 << bits) if value & (1 << (bits - 1)) else value


@dataclass
class Model:
    major: int
    minor_start: int
    minor_end: int
    endian: int
    name: str


@dataclass
class Register:
    address: int
    name: str
    width: int
    default: int | None
    sign_bit: int
    region: str
    access: str
    min: int | None
    max: int | None

    def writable(self):
        return self.access in ('rw', '读写')

    def default_only(self):
        return self.access in ('d', '默认')

    def decode_value(self, raw, protocol):
        if protocol == Protocol.MODBUS:
            return _signed(raw) if self.sign_bit == -2 else raw
        raw &= 255 if self.width == 1 else 65535
        if self.sign_bit == -2 and self.width == 1:
            return _signed(raw, 8)
        if self.sign_bit >= 0 and raw & (1 << self.sign_bit):
            return _signed(-(raw & ~(1 << self.sign_bit)))
        return _signed(raw) if self.width == 2 else raw

    def encode_value(self, value, protocol):
        if (self.min is not None and value < self.min) or (self.max is not None and value > self.max):
            raise ValueError(f'{self.name}: value {value} is outside configured limits {self.min}..{self.max}')
        bits = 16 if protocol == Protocol.MODBUS else self.width * 8
        if not -(1 << (bits - 1)) <= value < (1 << bits):
            raise ValueError(f'{self.name}: value does not fit {bits} bits')
        if protocol != Protocol.MODBUS and self.sign_bit >= 0:
            mask = 1 << self.sign_bit
            if abs(value) & mask:
                raise ValueError(f'{self.name}: magnitude overlaps its direction bit')
            return abs(value) | (mask if value < 0 else 0)
        return value & ((1 << bits) - 1)

    def decode_bytes(self, data, protocol, endian):
        width = 2 if protocol == Protocol.MODBUS else self.width
        if len(data) != width:
            raise ValueError(f'{self.name}: expected {width} bytes, received {len(data)}')
        if width == 2 and endian not in (0, 1):
            raise ValueError('A concrete device byte order is required')
        return self.decode_value(int.from_bytes(data, 'little' if endian == 0 else 'big'), protocol)

    def encode_bytes(self, value, protocol, endian):
        raw = self.encode_value(value, protocol)
        if protocol != Protocol.MODBUS and self.width == 1:
            return bytes([raw & 255])
        if endian not in (0, 1):
            raise ValueError('A concrete device byte order is required')
        return raw.to_bytes(2, 'little' if endian == 0 else 'big')


@dataclass
class Profile:
    major: int
    minor_start: int
    minor_end: int
    endian: int
    registers: list[Register] = field(default_factory=list)

    def register(self, address):
        return next((r for r in self.registers if r.address == address), None)

    def region_span(self, region):
        rows = [r for r in self.registers if r.region == region]
        if not rows:
            return None
        start, end = rows[0].address, rows[-1].address + rows[-1].width
        return (start, end - start) if start <= end <= 65535 else None


@dataclass
class DebugProfile:
    major: int
    minor_start: int
    minor_end: int
    endian: int
    feedback_start: int
    feedback_end: int
    control_start: int
    position_scale: int
    speed_scale: int
    target_position: int
    torque_switch: int
    reserved: tuple[int, int]


@dataclass
class Catalog:
    models: list[Model] = field(default_factory=list)
    profiles: list[Profile] = field(default_factory=list)
    debug: list[DebugProfile] = field(default_factory=list)

    @classmethod
    def desktop(cls, protocol, english):
        base = cls.embedded(protocol, False)
        return base.translated(cls.embedded(protocol, True)) if english else base

    def translated(self, labels):
        import copy, json
        result = copy.deepcopy(self)
        fallback = json.loads((Path(__file__).parent/'assets/register-labels-en.json').read_text(encoding='utf-8'))
        for model in result.models:
            label = next((m for m in labels.models if
                (m.major,m.minor_start,m.minor_end,m.endian)==(model.major,model.minor_start,model.minor_end,model.endian)),None)
            if label: model.name = label.name
        for profile in result.profiles:
            for register in profile.registers:
                label = next((r for p in labels.profiles if p.major==profile.major
                    and p.minor_start<=profile.minor_start and p.minor_end>=profile.minor_end
                    and (p.endian==255 or profile.endian==255 or p.endian==profile.endian)
                    for r in p.registers if r.address==register.address and r.width==register.width),None)
                register.name = label.name if label else fallback.get(register.name, register.name)
        return result

    @classmethod
    def embedded(cls, protocol, english):
        name = {Protocol.SC: 'setup', Protocol.PWM: 'setup_pwm', Protocol.MODBUS: 'setup_modbus'}[protocol]
        return cls.parse_gbk((Path(__file__).parent / 'assets' / (name + ('_en' if english else '') + '.log')).read_bytes())

    @classmethod
    def parse_gbk(cls, data):
        if len(data) > 1024 * 1024:
            raise ValueError('Configuration exceeds 1 MiB')
        return cls.parse(data.decode('gbk', errors='strict'))

    @classmethod
    def parse(cls, text):
        catalog, section, profile, terminated = cls(), '', None, False
        endings = {'[调试]': '[调试结束]', '[型号]': '[型号结束]', '[内存]': '[内存结束]'}
        for line, raw in enumerate(text.splitlines(), 1):
            row = raw.strip().lstrip('\ufeff')
            if not row:
                continue
            try:
                if row.startswith('['):
                    if row in endings:
                        if section:
                            raise ValueError('Nested section')
                        section, terminated = row, False
                    elif row in endings.values():
                        if row != endings.get(section):
                            raise ValueError('Unexpected section end')
                        if section == '[内存]':
                            if profile is None:
                                raise ValueError('Missing profile header')
                            catalog.profiles.append(profile)
                            profile = None
                        section = ''
                    else:
                        raise ValueError(f'Unknown section {row}')
                    continue
                if not section or terminated:
                    continue
                fields = [f.strip() for f in row.split(',')]
                if fields[0] == 'NULL':
                    terminated = True
                    continue
                is_header = section != '[内存]' or profile is None
                if is_header:
                    needed = {'[型号]': 5, '[调试]': 13, '[内存]': 4}[section]
                    if len(fields) != needed:
                        raise ValueError(f'Expected {needed} fields')
                    major, first, last, endian = [_int(v) for v in fields[:4]]
                    if first > last or endian not in (0, 1, 255):
                        raise ValueError('Invalid version range or byte order')
                    header = (major, first, last, endian)
                    if section == '[型号]':
                        catalog.models.append(Model(*header, fields[4]))
                    elif section == '[调试]':
                        values = [_int(v) for v in fields[4:]]
                        if values[0] > values[1]:
                            raise ValueError('Reversed feedback range')
                        catalog.debug.append(DebugProfile(*header, *values[:7], tuple(values[7:])))
                    else:
                        profile = Profile(*header)
                else:
                    if len(fields) != 9:
                        raise ValueError('Register needs 9 fields')
                    width, sign = _int(fields[2], 1, 2), _int(fields[4], -2, 15)
                    optional = lambda s: None if s == '' else _int(s, -2147483648, 2147483647)
                    low, high = optional(fields[7]), optional(fields[8])
                    low = None if low == -1 else low
                    high = None if high == -1 else high
                    if low is not None and high is not None and low > high:
                        raise ValueError('Reversed value limits')
                    profile.registers.append(Register(_int(fields[0]), fields[1], width, optional(fields[3]), sign, fields[5], fields[6], low, high))
            except ValueError as error:
                raise ValueError(f'Configuration line {line}: {error}') from error
        if section:
            raise ValueError('Configuration ends before its section terminator')
        if not catalog.profiles:
            raise ValueError('Configuration has no memory profiles')
        return catalog

    @staticmethod
    def _find(rows, major, minor, endian=None, wildcard=True):
        return next((r for r in rows if r.major == major and r.minor_start <= minor <= r.minor_end and (endian is None or r.endian == endian or (wildcard and r.endian == 255))), None)

    def profile(self, major, minor):
        return self._find(self.profiles, major, minor)

    def profile_for_endian(self, major, minor, endian):
        return self._find(self.profiles, major, minor, endian)

    def model_name(self, major, minor):
        model = self._find(self.models, major, minor)
        return model.name if model else None

    def model_for_endian(self, major, minor, endian):
        return self._find(self.models, major, minor, endian)

    def debug_profile(self, major, minor):
        return self._find(self.debug, major, minor)

    def debug_profile_for_endian(self, major, minor, endian):
        return self._find(self.debug, major, minor, endian, False)
