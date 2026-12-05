"""Copy FD dialog bytes and reconstruct its icon without executing FD.exe."""
import hashlib
import json
from pathlib import Path
import struct
import pefile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT.parent / 'FD1985-250729' / 'FD.exe'
EXPECTED = '8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a'
ASSETS = ROOT / 'assets'
EVIDENCE = ROOT / 'evidence'

def sha(data):
    return hashlib.sha256(data).hexdigest()

class Reader:
    def __init__(self, data):
        self.data, self.offset = data, 0

    def read(self, fmt):
        fields = struct.unpack_from('<' + fmt, self.data, self.offset)
        self.offset += struct.calcsize('<' + fmt)
        return fields[0] if len(fields) == 1 else fields

    def name(self):
        first = self.read('H')
        if first == 0:
            return ''
        if first == 0xffff:
            return {'ordinal': self.read('H')}
        words = [first]
        while (word := self.read('H')) != 0:
            words.append(word)
        return struct.pack('<' + 'H' * len(words), *words).decode('utf-16le')

    def align(self):
        self.offset = (self.offset + 3) & ~3

def dialog(data):
    r = Reader(data)
    extended = data[:4] == b'\x01\x00\xff\xff'
    if extended:
        version, signature, help_id, exstyle, style, count, x, y, cx, cy = r.read('HHIIIHhhhh')
    else:
        style, exstyle, count, x, y, cx, cy = r.read('IIHhhhh')
        help_id = None
    result = dict(extended=extended, help_id=help_id, style=f'0x{style:08X}',
                  exstyle=f'0x{exstyle:08X}', rect_dlu=[x, y, cx, cy],
                  control_count=count, menu=r.name(), window_class=r.name(), title=r.name())
    if style & 0x40:
        font = {'point_size': r.read('H')}
        if extended:
            font['weight'], font['italic'], font['charset'] = r.read('HBB')
        font['face'] = r.name()
        result['font'] = font
    result['controls'] = []
    for _ in range(count):
        r.align()
        offset = r.offset
        if extended:
            help_id, exstyle, style, x, y, cx, cy, cid = r.read('IIIhhhhI')
        else:
            style, exstyle, x, y, cx, cy, cid = r.read('IIhhhhH')
            help_id = None
        klass, text = r.name(), r.name()
        size = r.read('H')
        extra_len = size if extended else max(0, size - 2)
        extra = data[r.offset:r.offset + extra_len]
        assert len(extra) == extra_len
        r.offset += extra_len
        result['controls'].append(dict(id=cid, window_class=klass, text=text,
            rect_dlu=[x, y, cx, cy], style=f'0x{style:08X}', exstyle=f'0x{exstyle:08X}',
            help_id=help_id, resource_offset=offset, extra_bytes=extra.hex()))
    assert r.offset <= len(data)
    assert not any(data[r.offset:]), 'Unexpected nonzero bytes after dialog controls'
    result['trailing_padding_bytes'] = len(data) - r.offset
    return result

def main():
    binary = SOURCE.read_bytes()
    assert sha(binary) == EXPECTED, 'Original FD.exe identity changed'
    pe = pefile.PE(data=binary)
    resources = {}
    for kind in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for name in kind.directory.entries:
            for language in name.directory.entries:
                entry = language.data.struct
                offset = pe.get_offset_from_rva(entry.OffsetToData)
                data = binary[offset:offset + entry.Size]
                assert len(data) == entry.Size
                resources[kind.id, name.id, language.id] = (data, offset, entry.OffsetToData)
    ASSETS.mkdir(exist_ok=True)
    report = {'source': str(SOURCE), 'sha256': EXPECTED, 'evidence_type': 'static PE resource extraction',
              'dialogs': [], 'runtime_verified': False}
    for cid in (103, 129, 130, 131):
        for language in (1033, 2052):
            data, offset, rva = resources[5, cid, language]
            path = ASSETS / f'dialog_{cid}_{language}.bin'
            path.write_bytes(data)
            assert path.read_bytes() == data
            record = dict(id=cid, language=language, file=str(path.relative_to(ROOT)),
                pe_offset=offset, rva=rva, length=len(data), sha256=sha(data), byte_equal=True)
            record.update(dialog(data))
            assert dialog(path.read_bytes()) == dialog(data)
            report['dialogs'].append(record)
    group, offset, rva = resources[14, 187, 2052]
    reserved, kind, count = struct.unpack_from('<HHH', group)
    assert reserved == 0 and kind == 1 and len(group) == 6 + 14 * count
    icon = bytearray(struct.pack('<HHH', reserved, kind, count))
    chunks = []
    icon_offset = 6 + 16 * count
    icon_records = []
    for i in range(count):
        width, height, colors, reserved, planes, bits, size, rid = struct.unpack_from('<BBBBHHIH', group, 6 + 14 * i)
        data, data_offset, data_rva = resources[3, rid, 2052]
        assert len(data) == size
        icon.extend(struct.pack('<BBBBHHII', width, height, colors, reserved, planes, bits, size, icon_offset))
        chunks.append(data)
        icon_records.append(dict(id=rid, language=2052, pe_offset=data_offset, rva=data_rva,
            width=width or 256, height=height or 256, bits=bits, size=size, sha256=sha(data), ico_offset=icon_offset))
        icon_offset += size
    icon.extend(b''.join(chunks))
    icon_path = ASSETS / 'fd.ico'
    icon_path.write_bytes(icon)
    saved = icon_path.read_bytes()
    for record, original in zip(icon_records, chunks):
        start = record['ico_offset']
        assert saved[start:start + record['size']] == original
        record['payload_byte_equal'] = True
    report['icon'] = dict(file='assets/fd.ico', group_id=187, group_language=2052,
        group_sha256=sha(group), sha256=sha(saved), images=icon_records)
    manifest, offset, rva = resources[24, 1, 1033]
    assert manifest.count(b'processorArchitecture="x86"') == 1
    updated = manifest.replace(b'processorArchitecture="x86"', b'processorArchitecture="*"')
    manifest_path = ASSETS / 'app.manifest'
    manifest_path.write_bytes(updated)
    assert manifest_path.read_bytes().replace(b'processorArchitecture="*"', b'processorArchitecture="x86"') == manifest
    report['manifest'] = dict(file='assets/app.manifest', id=1, language=1033, pe_offset=offset,
        original_sha256=sha(manifest), saved_sha256=sha(updated), requested_execution_level='asInvoker',
        common_controls='6.0.0.0', change='processorArchitecture: x86 -> *', other_bytes_equal=True)
    report['checks'] = dict(dialogs_equal=8, dialog_control_records=sum(d['control_count'] for d in report['dialogs']),
        icon_payloads_equal=count, manifest_changes=1)
    (EVIDENCE / 'ui-resources.json').write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding='utf-8')
    print(json.dumps(report['checks']))

if __name__ == '__main__':
    main()

