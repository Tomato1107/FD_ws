#!/usr/bin/env bash
# Ubuntu 22.04: prevent BRLTTY's shared USB ID rule from claiming CH340 adapters.
set -euo pipefail
if (( EUID != 0 )); then
    echo "请在本机终端运行：sudo bash $0" >&2
    exit 1
fi

python3 - <<'PY'
from pathlib import Path
import os
import re
import shutil
import tempfile

vendor = Path('/usr/lib/udev/rules.d/85-brltty.rules')
override = Path('/etc/udev/rules.d/85-brltty.rules')
if override.is_symlink():
    raise SystemExit('已有符号链接覆盖规则，请先检查 /etc/udev/rules.d/85-brltty.rules。')
source = override if override.exists() else vendor
text = source.read_text()
pattern = r'(?m)^ENV\{PRODUCT\}=="1a86/7523/\*"[^\n]*$'
updated, count = re.subn(pattern, lambda m: '# FD CH340 exclusion: ' + m.group(0), text)
if count == 0 and '# FD CH340 exclusion:' not in text:
    raise SystemExit('未找到预期的 CH340 误匹配规则，未改动系统文件。')
if count:
    override.parent.mkdir(parents=True, exist_ok=True)
    backup = override.with_suffix('.rules.before-fd-ch340')
    if not backup.exists():
        shutil.copy2(source, backup)
    fd, temp = tempfile.mkstemp(prefix='.fd-brltty-', dir=override.parent)
    with os.fdopen(fd, 'w') as stream:
        stream.write(updated)
    os.chmod(temp, 0o644)
    os.replace(temp, override)
    print('已排除 1a86:7523 的 BRLTTY 自动匹配；其他 USB ID 规则保留。')
PY

udevadm control --reload-rules
systemctl stop brltty-udev.service
modprobe ch341
python3 - <<'PY'
from pathlib import Path

# Reattach only currently unbound CH340 interfaces; do not open serial ports.
for device in Path('/sys/bus/usb/devices').glob('*'):
    vendor, product = device / 'idVendor', device / 'idProduct'
    if not vendor.exists() or not product.exists():
        continue
    if (vendor.read_text().strip(), product.read_text().strip()) != ('1a86', '7523'):
        continue
    for interface in device.parent.glob(device.name + ':*'):
        if (interface / 'driver').exists():
            continue
        try:
            Path('/sys/bus/usb/drivers/ch341/bind').write_text(interface.name)
            print('已重新绑定 CH340 驱动：', interface.name)
        except OSError as error:
            print('重新绑定失败，请重新插拔 USB 转串口：', error)
PY
udevadm settle
if compgen -G '/dev/ttyUSB*' >/dev/null; then
    ls -l /dev/ttyUSB*
    echo '端口已恢复。请在 FD 的端口下拉框中点击“刷新端口”，选择 /dev/ttyUSB0。'
else
    echo '请重新插拔 USB 转串口，再在 FD 中刷新端口。' >&2
    exit 1
fi
