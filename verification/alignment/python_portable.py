"""Run portable tests only; native Win32 tests require a separate Windows run."""
import os,sys,unittest
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.chdir(ROOT/'windows');sys.path.insert(0,str(ROOT/'windows'))
# Load the host pyserial backend before existing tests simulate Windows enumeration.
import serial.tools.list_ports
names=['protocol','data','firmware','worker','parameter_poll','id_collision','config_cache','alignment']
suite=unittest.defaultTestLoader.loadTestsFromNames(['FD_python.tests.test_'+n for n in names])
def flatten(s):
    for item in s:
        if isinstance(item,unittest.TestSuite):yield from flatten(item)
        else:yield item
cases=[t for t in flatten(suite) if os.name=='nt' or not t.id().endswith('test_directory_is_windows_gettemppath_root')]
result=unittest.TextTestRunner(verbosity=1).run(unittest.TestSuite(cases))
raise SystemExit(not result.wasSuccessful())
