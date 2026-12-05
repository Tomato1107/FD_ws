"""PyInstaller and source entry point."""
import sys
from pathlib import Path
if not getattr(sys,'frozen',False): sys.path.insert(0,str(Path(__file__).resolve().parent.parent))
from FD_python.native import run
if __name__ == '__main__':
    try: run()
    except Exception:
        import traceback, tempfile
        import win32gui
        error=traceback.format_exc()
        log=Path(tempfile.gettempdir())/'FD_python-startup-error.log'
        log.write_text(error,encoding='utf-8')
        win32gui.MessageBox(0,error+'\n'+str(log),'FD Python',16)
        raise
