# -*- mode: python ; coding: utf-8 -*-


a = Analysis(
    ['F:\\HT_workspace\\ida_ws\\FD_python\\launcher.py'],
    pathex=['F:\\HT_workspace\\ida_ws'],
    binaries=[],
    datas=[('F:\\HT_workspace\\ida_ws\\FD_python/assets', 'FD_python/assets')],
    hiddenimports=[],
    hookspath=[],
    hooksconfig={},
    runtime_hooks=[],
    excludes=[],
    noarchive=False,
    optimize=0,
)
pyz = PYZ(a.pure)

exe = EXE(
    pyz,
    a.scripts,
    a.binaries,
    a.datas,
    [],
    name='FD_python',
    debug=False,
    bootloader_ignore_signals=False,
    strip=False,
    upx=True,
    upx_exclude=[],
    runtime_tmpdir=None,
    console=False,
    disable_windowed_traceback=False,
    argv_emulation=False,
    target_arch=None,
    codesign_identity=None,
    entitlements_file=None,
    icon=['F:\\HT_workspace\\ida_ws\\FD_python\\assets\\fd.ico'],
    manifest='F:\\HT_workspace\\ida_ws\\FD_python\\assets\\app.manifest',
)
