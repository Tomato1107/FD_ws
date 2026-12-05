"""Independent Python FD firmware transfer, traced to original 0x40E930..0x40EDBF."""
from __future__ import annotations

from dataclasses import dataclass
from enum import Enum
import binascii
import http.client
import re
import socket
import threading
import time
import urllib.error
import urllib.request

BLOCK_SIZE = 64
FRAME_SIZE = 70
MAX_FIRMWARE_SIZE = 65535
MAX_ONLINE_RESPONSE = 2 * 1024 * 1024
ONLINE_ENDPOINT = "http://www.scservo.com:9048/ftgetzuixinwenjian/"


class FirmwareMode(str, Enum):
    BUS = "Bus"
    PWM = "Pwm"
    MODBUS = "Modbus"
    OPEN = "Open"


@dataclass(frozen=True)
class SerialSettings:
    baud: int
    parity: int
    timeout_ms: int


@dataclass
class UploadOptions:
    device_id: int = 1
    mode: FirmwareMode = FirmwareMode.BUS
    binary: bool = True
    max_retries: int = 10


class UploadCancelled(RuntimeError):
    pass


def crc16_xmodem(data):
    return binascii.crc_hqx(bytes(data), 0)


def make_frame(payload, sequence, binary, open, last):
    payload = bytes(payload)
    if not 1 <= len(payload) <= BLOCK_SIZE:
        raise ValueError("Firmware block must contain 1 to 64 bytes")
    if not isinstance(sequence, int) or not 0 <= sequence <= 255:
        raise ValueError("Firmware sequence must be 0..255")
    frame = bytearray([255] * FRAME_SIZE)
    frame[:3] = bytes([sequence, sequence ^ 255, int(bool(binary))])
    frame[3:3+len(payload)] = payload
    crc = crc16_xmodem(frame[3:67] if open else frame[:64])
    frame[67:69] = crc.to_bytes(2, "big")
    frame[69] = 4 if last else 6
    return bytes(frame)


def _cancelled(cancel):
    if cancel is not None and cancel.is_set():
        raise UploadCancelled("Firmware upgrade cancelled; the device may remain in its bootloader")


def _prepare(transport, options, saved, cancel):
    _cancelled(cancel)
    settings = SerialSettings(saved.baud if options.mode == FirmwareMode.PWM else 500000, 0, 500)
    if options.mode == FirmwareMode.OPEN:
        transport.configure(SerialSettings(settings.baud, 0, 50))
        transport.set_dtr(False)
        transport.set_rts(True)
        transport.delay(0.1)
        transport.set_dtr(True)
        transport.set_rts(False)
        _cancelled(cancel)
        transport.clear_rx()
        for _ in range(20):
            _cancelled(cancel)
            if transport.read_byte() == ord("C"):
                break
        else:
            raise TimeoutError("Open bootloader did not send 'C' within 20 reads")
        transport.configure(settings)
    else:
        transport.boot_command(options.mode, 254 if options.mode == FirmwareMode.PWM else options.device_id)
        if options.mode != FirmwareMode.PWM:
            transport.delay(0.015)
        _cancelled(cancel)
        transport.configure(settings)
        transport.delay(0.1)
    _cancelled(cancel)


def upload(transport, image, options=None, cancel=None, progress=None):
    """Send bytes or a FirmwareImage. Restore settings on success, error and cancellation."""
    if hasattr(image, "data"):
        if options is None:
            options = UploadOptions(mode=FirmwareMode(image.mode), binary=image.binary)
        image = image.data
    image = bytes(image)
    options = options or UploadOptions()
    options = UploadOptions(options.device_id, FirmwareMode(options.mode), bool(options.binary), options.max_retries)
    if not 1 <= len(image) <= MAX_FIRMWARE_SIZE:
        raise ValueError(f"Firmware size must be 1 to {MAX_FIRMWARE_SIZE} bytes")
    if not isinstance(options.device_id, int) or not 0 <= options.device_id <= 254:
        raise ValueError("Device ID must be 0..254")
    if options.mode == FirmwareMode.BUS and options.device_id >= 254:
        raise ValueError("Bus firmware requires device ID 0..253")
    if options.mode == FirmwareMode.MODBUS and not 1 <= options.device_id <= 247:
        raise ValueError("Modbus firmware requires device ID 1..247")
    if not isinstance(options.max_retries, int) or not 0 <= options.max_retries <= 65535:
        raise ValueError("Retry limit must be 0..65535")
    _cancelled(cancel)
    saved = transport.settings()
    snapshot = transport.snapshot_settings() if hasattr(transport, "snapshot_settings") else None
    failure = None
    try:
        total = (len(image) + 63) // 64
        if progress:
            progress(0, total)
        _prepare(transport, options, saved, cancel)
        pwm, open_mode = options.mode == FirmwareMode.PWM, options.mode == FirmwareMode.OPEN
        if not pwm:
            transport.exchange(b"ABV1f" if open_mode else b"1fBVA", False)
        _cancelled(cancel)
        transport.exchange(b"\x01", pwm)
        sequence = 1
        for index, offset in enumerate(range(0, len(image), 64)):
            retries = 0
            while True:
                _cancelled(cancel)
                frame = make_frame(image[offset:offset+64], sequence, options.binary, open_mode, index+1 == total)
                sequence = (sequence + 1) & 255
                response = transport.exchange(frame, pwm)
                if response == 6:
                    if progress:
                        progress(index+1, total)
                    break
                if response != 21:
                    raise OSError(f"Block {index+1} returned unexpected byte 0x{response:02X}")
                if retries >= options.max_retries:
                    raise OSError(f"Block {index+1} exceeded {options.max_retries} NAK retries")
                retries += 1
    except BaseException as error:
        failure = error
    try:
        if snapshot is not None:
            transport.restore_settings(snapshot)
        else:
            transport.configure(saved)
    except Exception as error:
        if failure is not None:
            raise RuntimeError(f"{failure}; serial settings could not be restored: {error}") from failure
        raise RuntimeError(f"Firmware sent, but serial settings could not be restored: {error}") from error
    if failure is not None:
        raise failure


def firmware_identifier(major, minor, channel=None):
    for part in (major, minor):
        if not isinstance(part, int) or not 0 <= part <= 255:
            raise ValueError("Model identity must contain bytes")
    if channel is None or channel == " ":
        return f"{major}.{minor}"
    if isinstance(channel, str) and channel.lower() in ("t", "u", "y"):
        return f"{channel.lower()}{major}.{minor}"
    raise ValueError("Firmware channel must be T, U, Y or the default channel")


def parameter_identifier(major, minor):
    return "s" + firmware_identifier(major, minor)


def online_url(identifier):
    if not isinstance(identifier, str) or not 1 <= len(identifier) <= 128 or ".." in identifier or re.fullmatch(r"[A-Za-z0-9._-]+", identifier) is None:
        raise ValueError("Online identifier must be one ASCII name without paths or query parameters")
    return ONLINE_ENDPOINT + identifier


class _NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, req, fp, code, msg, headers, newurl):
        raise urllib.error.HTTPError(req.full_url, code, "Redirects are disabled", headers, fp)


class _DeadlineResponse(http.client.HTTPResponse):
    def __init__(self, sock, *args, deadline, **kwargs):
        self._fd_socket = sock
        self._fd_deadline = deadline
        super().__init__(sock, *args, **kwargs)
        # Interrupt trickled response headers as well as body reads at the deadline.
        def expire():
            try:
                sock.shutdown(socket.SHUT_RDWR)
            except OSError:
                pass
        self._fd_timer = threading.Timer(max(0, deadline-time.monotonic()), expire)
        self._fd_timer.daemon = True
        self._fd_timer.start()

    def close(self):
        timer = getattr(self, "_fd_timer", None)
        if timer is not None:
            timer.cancel()
        super().close()

    def _remaining(self):
        remaining = self._fd_deadline - time.monotonic()
        if remaining <= 0:
            raise TimeoutError("Online response exceeded its overall deadline")
        self._fd_socket.settimeout(min(3.0, remaining))

    def _read_status(self):
        self._remaining()
        return super()._read_status()

    def read1(self, size=-1):
        if self.fp is None:
            return b""
        self._remaining()
        return super().read1(size)


class _DeadlineHTTP(urllib.request.HTTPHandler):
    def __init__(self, deadline):
        super().__init__()
        self.deadline = deadline

    def http_open(self, request):
        def connection(host, **kwargs):
            conn = http.client.HTTPConnection(host, **kwargs)
            conn.response_class = lambda sock, *args, **kw: _DeadlineResponse(sock, *args, deadline=self.deadline, **kw)
            return conn
        return self.do_open(connection, request)


def _read_bounded(response, deadline):
    length = response.headers.get("Content-Length")
    if length is not None:
        try:
            declared = int(length)
        except (ValueError, TypeError) as error:
            raise ValueError("Invalid online Content-Length") from error
        if declared < 0 or declared > MAX_ONLINE_RESPONSE:
            raise ValueError(f"Online response exceeds {MAX_ONLINE_RESPONSE} bytes")
    chunks, size = [], 0
    while True:
        if time.monotonic() >= deadline:
            raise TimeoutError("Online response exceeded its overall deadline")
        part = response.read1(min(65536, MAX_ONLINE_RESPONSE + 1 - size))
        if not part:
            break
        chunks.append(part)
        size += len(part)
        if size > MAX_ONLINE_RESPONSE:
            raise ValueError(f"Online response exceeds {MAX_ONLINE_RESPONSE} bytes")
    if not size:
        raise ValueError("Online server returned an empty response")
    if length is not None and size != declared:
        raise ValueError("Online response is shorter than its Content-Length")
    return b"".join(chunks)


def fetch_online(identifier):
    """Explicit online action: 3s socket timeout, 10s body deadline, no redirects, 2MiB."""
    url = online_url(identifier)
    deadline = time.monotonic() + 10.0
    opener = urllib.request.build_opener(_NoRedirect(), _DeadlineHTTP(deadline))
    request = urllib.request.Request(url, headers={"Accept": "application/json", "Accept-Encoding": "identity"})
    with opener.open(request, timeout=3.0) as response:
        if response.status != 200:
            raise OSError(f"Online server returned HTTP {response.status}")
        return _read_bounded(response, deadline)
