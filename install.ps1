$ErrorActionPreference = "Stop"

$ProjectDir = Resolve-Path .
$BuildDir   = Join-Path $ProjectDir "build\release"

Write-Host "project dir: $ProjectDir"
Write-Host "build dir: $BuildDir"

function Find-QtPrefix {
    if ($env:Qt6_DIR) {
        return Split-Path $env:Qt6_DIR -Parent
    }

    $qmake = Get-Command qmake -ErrorAction SilentlyContinue
    if ($qmake) {
        return Split-Path (Split-Path $qmake.Source -Parent) -Parent
    }

    if (Test-Path "C:\Qt") {
        $config = Get-ChildItem "C:\Qt" -Recurse -Filter Qt6Config.cmake -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($config) {
            return Split-Path (Split-Path $config.FullName -Parent) -Parent
        }
    }

    return $null
}

$QtPrefix = Find-QtPrefix
if (-not $QtPrefix) {
    Write-Error "qt 6 not found. make sure qt is installed and qmake is in PATH or Qt6_DIR is set."
    exit 1
}

Write-Host "using Qt prefix: $QtPrefix"

cmake -S $ProjectDir -B $BuildDir `
    -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH="$QtPrefix"

if ($LASTEXITCODE -ne 0) {
    Write-Error "build configuration failed"
    exit 1
}

cmake --build $BuildDir
if ($LASTEXITCODE -ne 0) {
    Write-Error "build failed"
    exit 1
}

# --- Runtime Qt deployment (CRITICAL) ---
$Exe = Join-Path $BuildDir "whiteboard.exe"

$windeployqt = Join-Path $QtPrefix "bin\windeployqt.exe"
if (-not (Test-Path $windeployqt)) {
    Write-Error "windeployqt not found under qt prefix"
    exit 1
}

& $windeployqt $Exe
if ($LASTEXITCODE -ne 0) {
    Write-Error "windeployqt failed"
    exit 1
}

Write-Host "installation successful"
