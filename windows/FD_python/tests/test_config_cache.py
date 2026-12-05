import base64
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
from FD_python import config_store
from FD_python.protocol import Protocol


class ConfigCacheTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.folder = Path(self.temp.name)
        self.bytes = Path('FD_python/assets/setup.log').read_bytes()
        self.logs = []
        self.patches = [patch('FD_python.config_store.directory',return_value=self.folder),
                        patch('FD_python.config_store._read_date',return_value=None),
                        patch('FD_python.config_store._write_date')]
        self.directory,self.read_date,self.write_date = [p.start() for p in self.patches]
        for p in self.patches: self.addCleanup(p.stop)

    def envelope(self,name='setup.log',date='000123',content=None):
        return json.dumps({'data':{'filename':name,'createdDate':date,
            'wenjian':base64.b64encode(self.bytes if content is None else content).decode()}}).encode()

    def update(self,responses):
        with patch('FD_python.firmware.fetch_online',side_effect=responses) as fetch:
            result = config_store.update(False,self.logs.append)
        return result,fetch

    def test_request_order_second_fetch_returned_filename_exact_date_partial_success(self):
        result,fetch = self.update([b'ignored when file missing',self.envelope('renamed.log'),OSError('offline'),OSError('offline')])
        self.assertTrue(result.startswith('1/3'))
        self.assertEqual([call.args[0] for call in fetch.call_args_list],['setup_modbus.log','setup_modbus.log','setup_pwm.log','setup.log'])
        self.assertEqual((self.folder/'renamed.log').read_bytes(),self.bytes)
        self.assertFalse((self.folder/'setup_modbus.log').exists())
        self.write_date.assert_called_once_with('setup_modbus.log','000123')
        self.assertFalse(list(self.folder.glob('*.date')))

    def test_date_match_needs_no_payload_and_no_second_request(self):
        (self.folder/'setup_modbus.log').write_bytes(self.bytes)
        self.read_date.return_value='000123'
        result,fetch=self.update([json.dumps({'data':json.dumps({'createdDate':'000123'})}).encode(),OSError('offline'),OSError('offline')])
        self.assertTrue(result.startswith('1/3'))
        self.assertEqual(fetch.call_count,3)
        self.write_date.assert_not_called()

    def test_null_retains_existing_cache_but_missing_cache_requests_again(self):
        (self.folder/'setup_modbus.log').write_bytes(self.bytes)
        result,fetch=self.update([b'{"data":null}',b'{"data":null}',b'{"data":null}',OSError('offline')])
        self.assertTrue(result.startswith('1/3'))
        self.assertEqual([c.args[0] for c in fetch.call_args_list],['setup_modbus.log','setup_pwm.log','setup_pwm.log','setup.log'])
        self.read_date.assert_not_called()
        self.write_date.assert_not_called()

    def test_all_failures_are_error_empty_response_does_not_retry(self):
        with patch('FD_python.firmware.fetch_online',return_value=b'') as fetch:
            with self.assertRaisesRegex(RuntimeError,'0/3'):
                config_store.update(False,self.logs.append)
        self.assertEqual(fetch.call_count,3)
        self.write_date.assert_not_called()
        self.assertEqual(list(self.folder.iterdir()),[])

    def test_changed_date_preserves_old_catalog_and_warns_on_registry_failure(self):
        path=self.folder/'setup_modbus.log'; path.write_bytes(self.bytes)
        self.read_date.return_value='old'
        self.write_date.side_effect=PermissionError('registry denied')
        result,fetch=self.update([b'{"data":{"createdDate":"new"}}',self.envelope('setup_modbus.log','new'),OSError('offline'),OSError('offline')])
        self.assertTrue(result.startswith('1/3'))
        self.assertEqual(path.with_suffix('.previous').read_bytes(),self.bytes)
        self.assertTrue(any('Date not saved' in line for line in self.logs))

    def test_invalid_catalog_and_path_leave_old_cache_and_date_unchanged(self):
        path=self.folder/'setup_modbus.log'; path.write_bytes(self.bytes)
        for file in [self.envelope('setup_modbus.log',content=b'invalid'),self.envelope('../escape.log')]:
            with patch('FD_python.firmware.fetch_online',side_effect=[b'{"data":{"createdDate":"new"}}',file,OSError('offline'),OSError('offline')]):
                with self.assertRaises(RuntimeError): config_store.update(False,self.logs.append)
            self.assertEqual(path.read_bytes(),self.bytes)
        self.write_date.assert_not_called()

    def test_import_order_and_dates_unchanged(self):
        source=self.folder/'source'; source.mkdir()
        names=['setup.log','setup_pwm.log','setup_modbus.log']
        for name in names: (source/name).write_bytes(self.bytes)
        original=config_store.store
        with patch('FD_python.config_store.store',side_effect=original) as store:
            config_store.import_catalog(source,False)
        self.assertEqual([c.args[0].name for c in store.call_args_list],names)
        self.write_date.assert_not_called()

    def test_directory_is_windows_gettemppath_root(self):
        import ctypes
        buffer=ctypes.create_unicode_buffer(32768)
        ctypes.windll.kernel32.GetTempPathW(len(buffer),buffer)
        self.patches[0].stop()
        self.assertEqual(config_store.directory(),Path(buffer.value))


if __name__=='__main__': unittest.main()
