param([switch]$Test, [switch]$Check)
$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
$workspaceRoot = Split-Path $projectRoot -Parent
$env:CARGO_HOME = Join-Path $workspaceRoot 'tools/rust/cargo'
$env:RUSTUP_HOME = Join-Path $workspaceRoot 'tools/rust/rustup'
$msvcRoot = 'C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.44.35207'
$sdkRoot = 'C:/Program Files (x86)/Windows Kits/10'
$sdkVersion = '10.0.26100.0'
$env:Path = "$env:CARGO_HOME/bin;$msvcRoot/bin/Hostx64/x64;$sdkRoot/bin/$sdkVersion/x64;$env:Path"
$env:LIB = "$msvcRoot/lib/x64;$sdkRoot/Lib/$sdkVersion/um/x64;$sdkRoot/Lib/$sdkVersion/ucrt/x64"
$env:INCLUDE = "$msvcRoot/include;$sdkRoot/Include/$sdkVersion/ucrt;$sdkRoot/Include/$sdkVersion/shared;$sdkRoot/Include/$sdkVersion/um"
$cargoAction = if ($Test) { 'test' } elseif ($Check) { 'check' } else { 'build' }
& cargo $cargoAction --manifest-path (Join-Path $projectRoot 'Cargo.toml') --release
if ($LASTEXITCODE -ne 0) { throw "cargo $cargoAction failed with exit code $LASTEXITCODE" }
