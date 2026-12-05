param([switch]$Test)
$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
$workspaceRoot = Split-Path $projectRoot -Parent
Push-Location $workspaceRoot
try {
    if ($Test) {
        & python -m pytest (Join-Path $projectRoot 'tests') -q
        if ($LASTEXITCODE -ne 0) { throw 'Python tests failed' }
    } else {
        & python -m PyInstaller --noconfirm --clean --onefile --windowed --name FD_python --paths $workspaceRoot --add-data "$projectRoot/assets;FD_python/assets" --icon (Join-Path $projectRoot 'assets/fd.ico') --manifest (Join-Path $projectRoot 'assets/app.manifest') --distpath (Join-Path $projectRoot 'dist') --workpath (Join-Path $projectRoot 'build') --specpath $projectRoot (Join-Path $projectRoot 'launcher.py')
        if ($LASTEXITCODE -ne 0) { throw 'PyInstaller build failed' }
    }
} finally { Pop-Location }
