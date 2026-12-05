param([switch]$InstallDependencies)
$ErrorActionPreference = 'Stop'
$checkRoot = $PSScriptRoot
$workspace = (Resolve-Path (Join-Path $checkRoot '../../..')).Path
$env:RUSTUP_HOME = Join-Path $workspace 'tools/rust/rustup'
$env:CARGO_HOME = Join-Path $workspace 'tools/rust/cargo'
$env:Path = (Join-Path $env:CARGO_HOME 'bin') + ';' + $env:Path
$pythonPackages = Join-Path $checkRoot 'python-packages'
if ($InstallDependencies) {
    & python -m pip install --disable-pip-version-check --target $pythonPackages -r (Join-Path $checkRoot 'requirements.txt')
    if ($LASTEXITCODE -ne 0) { throw 'Python dependency installation failed' }
}
if (Test-Path $pythonPackages) { $env:PYTHONPATH = $pythonPackages + ';' + $env:PYTHONPATH }
& cargo build --locked --manifest-path (Join-Path $checkRoot 'Cargo.toml') --bins
if ($LASTEXITCODE -ne 0) { throw 'Rust comparison build failed' }
& cargo test --locked --manifest-path (Join-Path $checkRoot 'Cargo.toml') --lib
if ($LASTEXITCODE -ne 0) { throw 'Rust firmware unit tests failed' }
$target = Join-Path $workspace 'FD1985-250729/FD.exe'
& python (Join-Path $checkRoot 'compare.py') $target (Join-Path $checkRoot 'target/debug/fd-firmware-compare.exe') (Join-Path $checkRoot 'frame-results.json')
if ($LASTEXITCODE -ne 0) { throw 'Original machine-code frame comparison failed' }
& python (Join-Path $checkRoot 'compare_loop.py') $target (Join-Path $checkRoot 'target/debug/fd-firmware-loop.exe') (Join-Path $checkRoot 'loop-results.json')
if ($LASTEXITCODE -ne 0) { throw 'Original machine-code upload-loop comparison failed' }
& python (Join-Path $checkRoot 'extract_message_maps.py')
if ($LASTEXITCODE -ne 0) { throw 'MFC message-map extraction failed' }
