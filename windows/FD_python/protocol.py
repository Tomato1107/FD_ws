"""FD 1.9.8.5 serial protocols. Modbus API data uses little-endian pairs."""
from __future__ import annotations

from enum import Enum
import sys
import time


class Protocol(str, Enum):
    SC = "ScServo"
    PWM = "Pwm"
    MODBUS = "Modbus"


class WriteMode(str, Enum):
    NORMAL = "Normal"
    SYNC = "Sync"
    DEFERRED = "Deferred"


def _integer(value, low, high, label):
    if not isinstance(value, int) or not low <= value <= high:
        raise ValueError(f"{label} must be an integer in {low}..{high}")


def _sc_id(device_id, broadcast=True):
    _integer(device_id, 0, 254 if broadcast else 253, "SCServo ID")


def _mb_id(device_id, broadcast=True):
    _integer(device_id, 0 if broadcast else 1, 247, "Modbus ID")


def _span(address, count, maximum):
    _integer(address, 0, maximum, "Register address")
    _integer(count, 1, maximum + 1, "Register count")
    if address + count > maximum + 1:
        raise ValueError("Register range exceeds the protocol address space")


def sc_frame(device_id, instruction, parameters=b""):
    _sc_id(device_id)
    _integer(instruction, 0, 255, "Instruction")
    parameters = bytes(parameters)
    if len(parameters) > 253:
        raise ValueError("SCServo parameters exceed 253 bytes")
    frame = bytes([255, 255, device_id, len(parameters) + 2, instruction]) + parameters
    return frame + bytes([~sum(frame[2:]) & 255])


def sc_read_frame(device_id, address, count):
    _sc_id(device_id, False)
    _span(address, count, 255)
    if count > 253:
        raise ValueError("SCServo reads are limited to 253 bytes")
    return sc_frame(device_id, 2, bytes([address, count]))


def sc_write_frame(device_id, address, data, deferred=False):
    data = bytes(data)
    _span(address, len(data), 255)
    if len(data) > 252:
        raise ValueError("SCServo writes are limited to 252 bytes")
    return sc_frame(device_id, 4 if deferred else 3, bytes([address]) + data)


def sc_sync_frame(ids, address, data):
    ids, data = list(ids), bytes(data)
    _span(address, len(data), 255)
    if not ids or len(data) > 250 or len(ids) > 251 // (len(data) + 1):
        raise ValueError("SCServo sync packet is too long or has no IDs")
    if len(set(ids)) != len(ids):
        raise ValueError("Sync-write IDs must be unique")
    parameters = bytearray([address, len(data)])
    for device_id in ids:
        _sc_id(device_id, False)
        parameters.extend(bytes([device_id]) + data)
    return sc_frame(254, 0x83, parameters)


def parse_sc_response(frame, device_id, count):
    frame = bytes(frame)
    if not 0 <= count <= 253 or len(frame) != count + 6 or frame[:2] != b"\xff\xff":
        raise ValueError("SCServo response has an invalid header or length")
    if frame[2] != device_id:
        raise ValueError(f"SCServo response ID {frame[2]} differs from {device_id}")
    if frame[3] != count + 2:
        raise ValueError("SCServo response length does not match request")
    if sum(frame[2:]) & 255 != 255:
        raise ValueError("SCServo response checksum failed")
    return frame[4], frame[5:-1]


def crc16_modbus(data):
    crc = 0xffff
    for byte in data:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ (0xa001 if crc & 1 else 0)
    return crc


def _mb_crc(frame):
    frame = bytes(frame)
    return frame + crc16_modbus(frame).to_bytes(2, "little")


def modbus_read_frame(device_id, address, count):
    _mb_id(device_id)
    _span(address, count, 65535)
    if count > 29:
        raise ValueError("FD Modbus reads are limited to 29 registers")
    return _mb_crc(bytes([device_id, 3]) + address.to_bytes(2, "big") + count.to_bytes(2, "big"))


def modbus_write_single_frame(device_id, address, value):
    _mb_id(device_id)
    _integer(address, 0, 65535, "Register address")
    _integer(value, 0, 65535, "Register value")
    return _mb_crc(bytes([device_id, 6]) + address.to_bytes(2, "big") + value.to_bytes(2, "big"))


def modbus_write_frame(device_id, address, data):
    _mb_id(device_id)
    data = bytes(data)
    if len(data) % 2:
        raise ValueError("Modbus data must contain complete 16-bit registers")
    _span(address, len(data) // 2, 65535)
    if len(data) > 54:
        raise ValueError("FD Modbus writes are limited to 27 registers")
    wire = b"".join(data[i:i+2][::-1] for i in range(0, len(data), 2))
    return _mb_crc(bytes([device_id, 16]) + address.to_bytes(2, "big") + bytes([0, len(data)//2, len(data)]) + wire)


def _check_modbus(frame, device_id, function):
    if not 5 <= len(frame) <= 64:
        raise ValueError("Modbus response length is outside 5..64 bytes")
    if crc16_modbus(frame[:-2]) != int.from_bytes(frame[-2:], "little"):
        raise ValueError("Modbus response CRC failed")
    if device_id != 0 and frame[0] != device_id:
        raise ValueError(f"Modbus response ID {frame[0]} differs from {device_id}")
    if frame[1] == function | 0x80:
        if len(frame) != 5:
            raise ValueError("Modbus exception has invalid length")
        raise ValueError(f"Modbus exception 0x{frame[2]:02X} for function 0x{function:02X}")
    if frame[1] != function:
        raise ValueError("Modbus response function differs from request")


def parse_modbus_read(frame, device_id, count):
    frame = bytes(frame)
    _check_modbus(frame, device_id, 3)
    size = count * 2
    if not 1 <= count <= 29 or len(frame) != size + 5 or frame[2] != size:
        raise ValueError("Modbus response byte count differs from request")
    return b"".join(frame[i:i+2][::-1] for i in range(3, 3 + size, 2))


def parse_modbus_ack(frame, request):
    if len(request) < 8 or request[1] not in (6, 16):
        raise ValueError("Invalid Modbus write request")
    _check_modbus(frame, request[0], request[1])
    if len(frame) != 8 or frame[:6] != request[:6]:
        raise ValueError("Modbus acknowledgement does not echo address and value/count")


def _prefer_single_usb(names, usb):
    candidates = set(usb).intersection(names)
    if len(candidates) == 1:
        selected = candidates.pop()
        names.remove(selected)
        names.insert(0, selected)
    return names


def ports():
    if sys.platform == "win32":
        import winreg
        names = []
        try:
            with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, r"HARDWARE\DEVICEMAP\SERIALCOMM") as key:
                index = 0
                while True:
                    try:
                        _, value, kind = winreg.EnumValue(key, index)
                    except OSError:
                        break
                    index += 1
                    if kind == winreg.REG_SZ and isinstance(value, str):
                        value = value.split("\0", 1)[0]
                        if value:
                            names.append(value)
        except OSError:
            return []
        # Original 0x405570/0x405D00 insert each registry entry at combo index zero.
        names.reverse()
        from serial.tools import list_ports
        try:
            usb = [port.device for port in list_ports.comports()
                   if port.vid is not None and port.pid is not None]
        except OSError:
            usb = []
        return _prefer_single_usb(names, usb)
    from serial.tools import list_ports
    names = {port.device for port in list_ports.comports()}
    return sorted(names, key=lambda s: (0, int(s[3:])) if s.startswith("COM") and s[3:].isdigit() else (1, s))


def _parity(value):
    _integer(value, 0, 2, "Parity")
    return ("N", "O", "E")[value]


class Bus:
    def __init__(self, port, protocol=Protocol.SC):
        self.port = port
        self.protocol = Protocol(protocol)
        self.tx_bytes = self.rx_bytes = self.last_status = 0
        self.response_level = True
        self._timeout = max(float(port.timeout if port.timeout is not None else 0.001), 0.001)
        self.port.timeout = self._timeout

    @classmethod
    def from_port(cls, port, protocol=Protocol.SC):
        return cls(port, protocol)

    @classmethod
    def open(cls, port, baud, parity, timeout_ms, protocol=Protocol.SC):
        import serial
        protocol = Protocol(protocol)
        _integer(baud, 1, 0xffffffff, "Baud rate")
        _integer(timeout_ms, 0, 0xffffffff, "Timeout")
        timeout = max(1, timeout_ms + 0x157c00 // baud) / 1000
        connection = serial.Serial(port=None, baudrate=baud, bytesize=8, parity=_parity(parity), stopbits=1,
                                   timeout=timeout, write_timeout=timeout, xonxoff=False, rtscts=False, dsrdtr=False)
        try:
            connection.dtr, connection.rts = True, False
            connection.port = port
            connection.open()
            connection.reset_input_buffer()
            connection.reset_output_buffer()
            return cls(connection, protocol)
        except BaseException:
            connection.close()
            raise

    def close(self):
        self.port.close()

    def set_response_level(self, enabled):
        self.response_level = bool(enabled)

    def baud(self):
        return self.port.baudrate

    def parity(self):
        try:
            return ("N", "O", "E").index(self.port.parity)
        except ValueError as error:
            raise ValueError("Serial parity must be None, Odd, or Even") from error

    def timeout_ms(self):
        return round(self._timeout * 1000)

    def set_baud(self, baud):
        _integer(baud, 1, 0xffffffff, "Baud rate")
        self.port.baudrate = baud

    def set_parity(self, value):
        self.port.parity = _parity(value)

    def set_timeout(self, milliseconds):
        _integer(milliseconds, 0, 0xffffffff, "Timeout")
        timeout = max(milliseconds, 1) / 1000
        self.port.timeout = timeout
        self.port.write_timeout = timeout
        self._timeout = timeout

    def set_dtr(self, asserted):
        self.port.dtr = bool(asserted)

    def set_rts(self, asserted):
        self.port.rts = bool(asserted)

    def clear_rx(self):
        self.port.reset_input_buffer()

    def read_raw(self, size):
        _integer(size, 0, 0x10000, "Read size")
        try:
            data = bytes(self.port.read(size))
        except (TimeoutError, BlockingIOError):
            return b""
        if len(data) > size:
            raise OSError("Serial transport returned more bytes than requested")
        self.rx_bytes += len(data)
        return data

    def write_raw(self, data):
        data = memoryview(bytes(data))
        deadline = time.monotonic() + self._timeout
        previous = getattr(self.port, "write_timeout", None)
        try:
            while data:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise TimeoutError("Serial write timed out")
                self.port.write_timeout = max(remaining, 0.001)
                try:
                    size = self.port.write(data)
                except InterruptedError:
                    continue
                if not size or size < 0 or size > len(data):
                    raise OSError("Serial write returned an invalid byte count")
                self.tx_bytes += size
                data = data[size:]
            if hasattr(self.port, "out_waiting"):
                while self.port.out_waiting:
                    remaining = deadline - time.monotonic()
                    if remaining <= 0:
                        raise TimeoutError("Serial output drain timed out")
                    time.sleep(min(remaining, 0.001))
            else:
                self.port.flush()
        finally:
            self.port.write_timeout = previous

    def _read_exact(self, size, deadline):
        result = bytearray()
        while len(result) < size:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise TimeoutError(f"Serial response timed out after {len(result)}/{size} bytes")
            previous = self.port.timeout
            try:
                self.port.timeout = max(remaining, 0.001)
                part = self.read_raw(size - len(result))
            finally:
                self.port.timeout = previous
            if not part:
                raise TimeoutError(f"Serial response timed out after {len(result)}/{size} bytes")
            result.extend(part)
        return bytes(result)

    def _sc_response(self, device_id, count):
        deadline, previous = time.monotonic() + self._timeout, 0
        for _ in range(4096):
            byte = self._read_exact(1, deadline)[0]
            if previous == byte == 255:
                header = self._read_exact(2, deadline)
                if header[1] < 2: raise ValueError("SCServo response has an invalid length")
                frame = b"\xff\xff" + header + self._read_exact(header[1], deadline)
                # Optional Action ACKs may arrive after the following read starts.
                if count > 0 and header[1] == 2 and parse_sc_response(frame, device_id, 0)[0] == 0:
                    previous = 0
                    continue
                status, data = parse_sc_response(frame, device_id, count)
                self.last_status = status
                return data
            previous = byte
        raise ValueError("SCServo response header was not found within 4096 bytes")

    def _mb_response(self):
        deadline = time.monotonic() + self._timeout
        header = self._read_exact(3, deadline)
        if header[1] & 0x80:
            size = 5
        elif header[1] == 3:
            size = header[2] + 5
        elif header[1] in (6, 16):
            size = 8
        else:
            raise ValueError("Unsupported Modbus response function")
        if not 5 <= size <= 64:
            raise ValueError("Modbus response exceeds FD's 64-byte capacity")
        return header + self._read_exact(size - 3, deadline)

    def read(self, device_id, address, count):
        frame = modbus_read_frame(device_id, address, count) if self.protocol == Protocol.MODBUS else sc_read_frame(device_id, address, count)
        self.clear_rx()
        self.write_raw(frame)
        return parse_modbus_read(self._mb_response(), device_id, count) if self.protocol == Protocol.MODBUS else self._sc_response(device_id, count)

    def write(self, device_id, address, data, mode=WriteMode.NORMAL):
        mode, data = WriteMode(mode), bytes(data)
        if mode == WriteMode.SYNC:
            return self.sync_write([device_id], address, data)
        if self.protocol == Protocol.MODBUS:
            if mode == WriteMode.DEFERRED:
                raise ValueError("Modbus does not support deferred writes")
            frame = modbus_write_single_frame(device_id, address, int.from_bytes(data, "little")) if len(data) == 2 else modbus_write_frame(device_id, address, data)
            return self._mb_write(frame)
        frame = sc_write_frame(device_id, address, data, mode == WriteMode.DEFERRED)
        self.clear_rx()
        self.write_raw(frame)
        if device_id != 254 and self.response_level:
            self._sc_response(device_id, 0)

    write_mode = write

    def write_registers(self, device_id, address, data):
        if self.protocol != Protocol.MODBUS:
            raise ValueError("write_registers requires Modbus")
        self._mb_write(modbus_write_frame(device_id, address, data))

    def _mb_write(self, frame):
        self.clear_rx()
        self.write_raw(frame)
        if frame[0] != 0:
            parse_modbus_ack(self._mb_response(), frame)

    def sync_write(self, ids, address, data):
        if self.protocol == Protocol.MODBUS:
            raise ValueError("Modbus does not support SCServo sync-write packets")
        frame = sc_sync_frame(ids, address, data)
        self.clear_rx()
        self.write_raw(frame)

    def action(self, device_id):
        self.command(device_id, 5)

    def command(self, device_id, instruction):
        if self.protocol == Protocol.MODBUS:
            if instruction != 65:
                raise ValueError("Only the observed Modbus boot command 0x41 is supported")
            _mb_id(device_id)
            frame = _mb_crc(bytes([device_id, 65]))
        else:
            if instruction not in (1, 5, 6, 8, 9, 11, 13):
                raise ValueError("Unsupported parameterless SCServo instruction")
            frame = sc_frame(device_id, instruction)
        self.clear_rx()
        self.write_raw(frame)
        if self.protocol != Protocol.MODBUS and instruction in (1, 6, 9, 11) and device_id != 254 and self.response_level:
            self._sc_response(device_id, 0)

    def settings(self):
        try:
            from .firmware import SerialSettings
        except ImportError:
            from firmware import SerialSettings
        return SerialSettings(self.baud(), self.parity(), self.timeout_ms())

    def snapshot_settings(self):
        return {"baudrate": self.port.baudrate, "parity": self.port.parity, "timeout": self.port.timeout,
                "write_timeout": getattr(self.port, "write_timeout", None), "dtr": self.port.dtr,
                "rts": self.port.rts, "_timeout": self._timeout}

    def restore_settings(self, snapshot):
        errors = []
        for key, value in snapshot.items():
            try:
                setattr(self if key == "_timeout" else self.port, key, value)
            except Exception as error:
                errors.append(f"{key}: {error}")
        if errors:
            raise OSError("Serial settings restoration failed: " + "; ".join(errors))

    def configure(self, settings):
        self.set_baud(settings.baud)
        self.set_parity(settings.parity)
        self.set_timeout(settings.timeout_ms)

    def boot_command(self, mode, device_id):
        value = getattr(mode, "value", mode)
        if value == "Bus":
            frame = sc_frame(device_id, 8)
        elif value == "Pwm":
            frame = sc_frame(254, 13)
        elif value == "Modbus":
            _mb_id(device_id)
            frame = _mb_crc(bytes([device_id, 65]))
        else:
            raise ValueError("Open bootloaders use DTR/RTS entry, not a packet")
        self.clear_rx()
        self.write_raw(frame)

    def read_byte(self):
        value = self.read_raw(1)
        return value[0] if value else None

    def exchange(self, data, pwm=False):
        self.clear_rx()
        self.write_raw(data)
        response = self._read_exact(7 if pwm else 1, time.monotonic() + self._timeout)
        return response[5 if pwm else 0]

    @staticmethod
    def delay(seconds):
        time.sleep(seconds)
