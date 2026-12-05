"""Compile current modules against the existing release cache; never fetch dependencies."""
from pathlib import Path
import os, subprocess, sys
workspace = Path(__file__).resolve().parents[3]
os.chdir(workspace)
os.environ["RUSTUP_HOME"] = str(workspace / "tools/rust/rustup")
os.environ["CARGO_HOME"] = str(workspace / "tools/rust/cargo")
root = workspace / "FD_rust/target/release/build"
check = Path(__file__).resolve().parent
args = ["--edition", "2021", "--test", str(check / "check.rs"), "-o", str(check / "check.exe"), "-C", "lto=thin", "-C", "opt-level=3", "-A", "dead_code"]
for directory in root.rglob("out"):
    if directory.is_dir(): args += ["-L", "dependency=" + str(directory)]
for crate in ["encoding_rs", "base64", "serde_json", "serde", "serialport", "ureq"]:
    library = next(root.rglob(f"lib{crate}-*.rlib"))
    args += ["--extern", f"{crate}={library}"]
native = next((workspace / "tools/rust/cargo/registry").rglob("windows.0.52.0.lib"))
args += ["-L", "native=" + str(native.parent)]
response = check / "rustc.args"
response.write_text("\n".join(args) + "\n", encoding="utf-8")
result = subprocess.run([str(workspace / "tools/rust/cargo/bin/rustc.exe"), "@" + str(response)], capture_output=True, text=True)
(check / "build.log").write_text(result.stdout + result.stderr, encoding="utf-8")
if result.returncode:
    print(result.stdout + result.stderr)
    sys.exit(result.returncode)
result = subprocess.run([str(check / "check.exe"), "worker::tests", "--nocapture"], capture_output=True, text=True)
(check / "results.txt").write_text(result.stdout + result.stderr, encoding="utf-8")
print(result.stdout + result.stderr)
sys.exit(result.returncode)
