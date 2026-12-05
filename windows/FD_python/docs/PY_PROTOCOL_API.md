# Python protocol and firmware API

Native Python implementation; no Rust subprocess at runtime. Import as `from FD_python.protocol import ...` (standalone modules also support local imports).

`Protocol(str, Enum)`: SC="ScServo", PWM="Pwm", MODBUS="Modbus". `WriteMode`: NORMAL="Normal", SYNC="Sync", DEFERRED="Deferred".

`Bus(port, protocol)` / `Bus.from_port(port, protocol)` accept a pyserial-compatible injected transport. `Bus.open(port, baud, parity, timeout_ms, protocol)` configures physical 8 data bits and 1 stop bit, parity 0/1/2 = None/Odd/Even and original baud allowance. `.port` is the serial instance. Attributes: protocol, tx_bytes, rx_bytes, last_status. Methods: close(), set_response_level(bool), baud(), parity(), timeout_ms(), set_baud(int), set_parity(int), set_timeout(ms), set_dtr(bool), set_rts(bool), clear_rx(), read_raw(size)->bytes, write_raw(bytes), read(id,address,count)->bytes, write(id,address,data,mode=WriteMode.NORMAL), write_mode(same args), write_registers(id,address,data), sync_write(ids,address,data), action(id), command(id,instruction). Modbus read/write data at API boundary is little-endian pairs; wire is big-endian. Exceptions report invalid requests, timeout and bad replies.

Frame functions: sc_frame, sc_read_frame, sc_write_frame, sc_sync_frame, parse_sc_response, crc16_modbus, modbus_read_frame, modbus_write_single_frame, modbus_write_frame, parse_modbus_read, parse_modbus_ack, ports(). All output bytes except parsers documented by Rust names.

`FirmwareMode`: BUS="Bus", PWM="Pwm", MODBUS="Modbus", OPEN="Open". `SerialSettings(baud,parity,timeout_ms)`; `UploadOptions(device_id=1,mode=BUS,binary=True,max_retries=10)` dataclasses.

`upload(transport,image,options=None,cancel=None,progress=None)`: image may be raw bytes with explicit options or a FirmwareImage dataclass. cancel is threading.Event; callback receives acknowledged,total blocks. Serial baud/parity/timeout are restored on every exit; Bus also snapshots/restores RTS/DTR and raw pyserial read/write timeouts. FirmwareImage remains in formats.py. Helpers: crc16_xmodem, make_frame(payload,sequence,binary,open,last), firmware_identifier, parameter_identifier, online_url, fetch_online(identifier)->bytes.

Firmware transport methods implemented by Bus: settings(), configure(settings), boot_command(mode,id), read_byte()->int|None, exchange(data,pwm)->int, delay(seconds), set_dtr/rts/clear_rx. Optional snapshot_settings()/restore_settings(snapshot) preserve additional serial settings; upload uses configure(saved) for simple scripted transports.

HTTP uses urllib, forbids redirects, restricts identifier to one ASCII path segment, enforces 2MiB body, 3s socket operations and a 10s response deadline. System DNS resolution is OS-controlled. No request occurs on import.
