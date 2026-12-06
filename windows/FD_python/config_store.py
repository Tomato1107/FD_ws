"""Original FD cache paths and dates, with validated atomic file replacement."""
from dataclasses import dataclass
from enum import Enum
from pathlib import Path
import json
import os
import shutil
import tempfile
from .catalog import Catalog
from .protocol import Protocol


class Source(str, Enum):
    EMBEDDED = 'Embedded'
    CACHE = 'Cache'
    CURRENT_DIRECTORY = 'CurrentDirectory'
    CACHED = 'Cache'
    LOCAL = 'CurrentDirectory'


@dataclass
class Catalogs:
    sc: Catalog
    pwm: Catalog
    modbus: Catalog

    def get(self, protocol):
        return {Protocol.SC:self.sc,Protocol.PWM:self.pwm,Protocol.MODBUS:self.modbus}[protocol]


def directory():
    if os.name == 'nt':
        import ctypes
        buffer = ctypes.create_unicode_buffer(32768)
        length = ctypes.windll.kernel32.GetTempPathW(len(buffer),buffer)
        if not 0 < length < len(buffer):
            raise OSError('Windows temporary directory is unavailable')
        return Path(buffer.value)
    return Path(tempfile.gettempdir())


def _read_date(name):
    if os.name != 'nt':
        return None
    import winreg
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,r'Software\FD') as key:
            value,kind = winreg.QueryValueEx(key,name)
        return value if kind == winreg.REG_SZ else None
    except OSError:
        return None


def _write_date(name,date):
    if os.name != 'nt':
        return
    import winreg
    with winreg.CreateKey(winreg.HKEY_CURRENT_USER,r'Software\FD') as key:
        winreg.SetValueEx(key,name,0,winreg.REG_SZ,date)


def filename(protocol, english):
    return {Protocol.SC:'setup',Protocol.PWM:'setup_pwm',Protocol.MODBUS:'setup_modbus'}[protocol] + ('_en' if english else '') + '.log'


def load(protocol, english, source=Source.CACHE):
    base = _load_raw(protocol, False, source)
    if not english: return base
    labels = _load_raw(protocol, True, source)
    return base.translated(labels)


def _load_raw(protocol, english, source=Source.CACHE):
    source = Source(source)
    if source == Source.EMBEDDED:
        return Catalog.embedded(protocol,english)
    path = (directory() if source == Source.CACHE else Path.cwd()) / filename(protocol,english)
    try:
        return Catalog.parse_gbk(path.read_bytes())
    except FileNotFoundError:
        if source == Source.CACHE:
            return Catalog.embedded(protocol,english)
        if english:
            return Catalog.embedded(protocol, True)
        return Catalog.parse_gbk((Path.cwd()/filename(protocol,True)).read_bytes())


def all(english, source=Source.CACHE):
    return Catalogs(*(load(p,english,source) for p in [Protocol.SC,Protocol.PWM,Protocol.MODBUS]))


def store(path, data):
    path = Path(path)
    Catalog.parse_gbk(data)
    path.parent.mkdir(parents=True,exist_ok=True)
    temporary = path.with_suffix('.new')
    temporary.write_bytes(data)
    if path.exists():
        shutil.copyfile(path,path.with_suffix('.previous'))
    os.replace(temporary,path)


def import_catalog(folder, english):
    files = []
    for protocol in [Protocol.SC,Protocol.PWM,Protocol.MODBUS]:
        canonical,translation = filename(protocol,False),filename(protocol,True)
        path = Path(folder)/canonical
        if not path.exists(): path = Path(folder)/translation
        data = path.read_bytes()
        Catalog.parse_gbk(data)
        files.append((canonical,data))
        path = Path(folder)/translation
        if path.exists():
            data = path.read_bytes()
            Catalog.parse_gbk(data)
            files.append((translation,data))
    for name,data in files:
        store(directory()/name,data)
    return '三个协议的离线配置已导入 / Imported all three offline catalogs'


def _readable(path):
    try:
        with path.open('rb'):
            return True
    except OSError:
        return False


def _metadata(response):
    if len(response) > 51200 * 3 + 65536:
        raise ValueError('Online response exceeds the configured size limit')
    def invalid_constant(value):
        raise ValueError(f'Invalid JSON number: {value}')
    outer = json.loads(response,parse_constant=invalid_constant)
    if not isinstance(outer,dict) or 'data' not in outer:
        raise ValueError('Online response has no data field')
    data = outer['data']
    if data is None or isinstance(data,str) and data.strip() in ('','null'):
        return None
    if isinstance(data,str):
        data = json.loads(data,parse_constant=invalid_constant)
    if not isinstance(data,dict):
        raise ValueError('Online response data must be an object')
    return data


def _date(data):
    value = data.get('createdDate')
    if value is None:
        return ''
    if isinstance(value,bool) or not isinstance(value,(str,int,float)) or '\0' in str(value):
        raise ValueError('Configuration date must be text or a number without NUL')
    return str(value)


def update(english, report):
    from .firmware import fetch_online
    from .formats import parse_online_response
    failures,successes = [],0
    folder = directory()
    languages = [False,True] if english else [False]
    total = len(languages)*3
    for protocol,language in [(p,l) for l in languages for p in [Protocol.MODBUS,Protocol.PWM,Protocol.SC]]:
        name = filename(protocol,language)
        try:
            response = fetch_online(name)
            path = folder/name
            if not response:
                raise ValueError('Empty online response')
            exists = _readable(path)
            metadata = _metadata(response) if exists else None
            if exists and metadata is None:
                message = '缓存保留 / Cache retained'
            elif exists and _read_date(name) == _date(metadata):
                message = '缓存日期一致 / Cache date matches'
            else:
                metadata = _metadata(fetch_online(name))
                if metadata is None:
                    raise ValueError('服务器未返回配置 / No server catalog')
                date = _date(metadata)
                # Cache dates use exact server text; firmware timestamps use integers.
                payload = {key:value for key,value in metadata.items() if key != 'createdDate'}
                file = parse_online_response(json.dumps({'data':payload}),51200)
                store(folder/file.filename,file.data)
                message = '已更新 / Updated'
                try:
                    _write_date(name,date)
                except OSError as error:
                    message += f'; 日期未保存 / Date not saved: {error}'
            successes += 1
            report(f'{name}: {message}')
        except Exception as error:
            report(f'{name}: {error}')
            failures.append(f'{name}: {error}')
    if not successes:
        raise RuntimeError(f'{successes}/{total} 配置检查成功；其余保留现有数据 / Existing data retained: '+ '; '.join(failures))
    return f'{successes}/{total} 配置更新检查完成 / Catalog checks complete' + ('; '+ '; '.join(failures) if failures else '')
