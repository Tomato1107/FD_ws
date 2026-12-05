import pathlib,subprocess,os
root=pathlib.Path('FD_rust').resolve(); out=root/'evidence/protocol-check'; dep=out/'target/debug/build'
rs=pathlib.Path('tools/rust/rustup/toolchains/stable-x86_64-pc-windows-msvc/bin/rustc.exe').resolve()
encroot=pathlib.Path(os.environ['TEMP'])/'fd-formats-check/target/debug/build'
libnames=['serialport','serde','ureq','encoding_rs']; args=[]
for name in libnames:
 files=list((encroot if name=='encoding_rs' else dep).rglob('lib'+name+'-*.rlib')); assert files,name
 args += ['--extern', name+'='+str(files[0])]
for p in sorted({f.parent for d in (dep,encroot) for f in d.rglob('*.rlib')} | {f.parent for d in (dep,encroot) for f in d.rglob('*.dll')}): args+=['-L','dependency='+str(p)]
cmd=[str(rs),'--edition=2021','--test','--crate-name','fd_device_check',str(out/'src/lib.rs'),'-o',str(out/'device-check.exe')]+args
cmd += ['-L', 'native='+str(pathlib.Path('tools/rust/cargo/registry/src/index.crates.io-1949cf8c6b5b557f/windows_x86_64_msvc-0.52.6/lib').resolve())]
subprocess.run(cmd,check=True)
subprocess.run([str(out/'device-check.exe'),'device::','--nocapture'],check=True)

cmd=[a for a in cmd if a!='--test']
cmd[cmd.index('fd_device_check')]='fd_device_compare'
cmd[cmd.index(str(out/'src/lib.rs'))]=str(out/'src/device_compare.rs')
cmd[cmd.index(str(out/'device-check.exe'))]=str(out/'device-compare.exe')
subprocess.run(cmd+['-A','dead_code'],check=True)
