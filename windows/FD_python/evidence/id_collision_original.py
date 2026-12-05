"""Execute original FD 0x4054C0 over synthetic cached rows; no target process or UART."""
import hashlib
import json
from pathlib import Path
import random
import struct
import sys
from types import SimpleNamespace
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ECX, UC_X86_REG_ESP, UC_X86_REG_EAX, UC_X86_REG_EIP

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root))
from FD_python.parameters import check_id_collision
from FD_python.protocol import Protocol
from FD_python.tests.test_data import selected

original = root / 'FD1985-250729' / 'FD.exe'
digest = hashlib.sha256(original.read_bytes()).hexdigest()
assert digest == '8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a'
image = pefile.PE(str(original)).get_memory_mapped_image()
u = Uc(UC_ARCH_X86, UC_MODE_32)
u.mem_map(0x400000, (len(image) + 4095) & ~4095)
u.mem_write(0x400000, image)
u.mem_map(0x1000000, 0x10000)
obj, stack, sentinel = 0x1000000, 0x100e000, 0x100fff0

def original_result(ids, index, new_id):
    u.mem_write(obj, bytes(4096))
    for row, device_id in enumerate(ids):
        u.mem_write(obj + 253 + row * 9, bytes([device_id]))
    u.mem_write(obj + 888 * 4, struct.pack('<Ii', len(ids), index))
    u.mem_write(stack, struct.pack('<II', sentinel, new_id & 255))
    u.reg_write(UC_X86_REG_ECX, obj)
    u.reg_write(UC_X86_REG_ESP, stack)
    u.emu_start(0x4054c0, sentinel, count=10000)
    assert u.reg_read(UC_X86_REG_EIP) == sentinel
    return bool(u.reg_read(UC_X86_REG_EAX))

cases = [([], -1, 2), ([1], 0, 1), ([1], -1, 1), ([1,2], 0, 2), ([1,2], 0, 3), ([1,1], 0, 1), ([1,1], 1, 1)]
for n in [0, 1, 127, 247, 253, 254, 255]:
    cases.extend([([n], 0, n), ([n], -1, n), ([n,n], 1, n), ([n], -1, n+256)])
rng = random.Random(0x4054c0)
for _ in range(500):
    ids = [rng.randrange(256) for _ in range(rng.randrange(0, 255))]
    index = rng.randrange(-1, len(ids)+1)
    target = rng.choice(ids) if ids and rng.randrange(2) else rng.randrange(256)
    cases.append((ids, index, target))
profiles = {p: selected(p) for p in Protocol}
compared = 0
original_cases = []
for ids, index, target in cases:
    expected = original_result(ids, index, target)
    original_cases.append({"ids": ids, "selected_index": index, "value": target, "collision": expected})
    for protocol, device in profiles.items():
        address = next(r.address for r in device.profile.registers if r.name.lower() == 'id')
        try:
            check_id_collision(protocol, device, address, target, [SimpleNamespace(id=x) for x in ids], index if index >= 0 else None)
            actual = False
        except ValueError as error:
            assert 'FD_DUPLICATE_ID' in str(error)
            actual = True
        assert actual == expected, (protocol, ids, index, target, expected, actual)
        compared += 1
(root / "FD_rust/evidence/parameters-check/id-collision-cases.json").write_text(json.dumps(original_cases) + "\n", encoding="utf-8")
report = {
    'original_sha256': digest,
    'original_function': '0x4054C0',
    'engine': 'Unicorn x86-32',
    'original_cases': len(cases),
    'protocols': [p.value for p in Protocol],
    'comparisons': compared,
    'matched': compared,
    'code_substitutions': [],
    'modelled_inputs': ['Synthetic discovered rows', 'Selected row index', 'Destination ID low byte'],
    'python_source_sha256': hashlib.sha256((root / 'FD_python/parameters.py').read_bytes()).hexdigest(),
    'limitations': 'Only the complete cached-list helper executes. Parent write entry gates were traced statically and tested separately. No original GUI process, UART, hardware or vendor network executes. Unlisted devices remain unknown.',
}
output = Path(__file__).with_name('id-collision-original.json')
output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
print(json.dumps(report, indent=2))
