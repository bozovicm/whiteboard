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
    $qt6Folder = Get-ChildItem "C:\Qt" -Directory | Where-Object { $_.Name -match '^6\.\d+\.\d+$' } | Select-Object -First 1
    if ($qt6Folder) {
        # Construct the mingw_64 path
        $mingwPath = Join-Path $qt6Folder.FullName "mingw_64"
        if (Test-Path $mingwPath) {
            return $mingwPath
        }
    }
}

    return $null
}

$QtPrefix = Find-QtPrefix
if (-not $QtPrefix) {
    Write-Error "qt 6 not found. make sure qt is installed and qmake is in PATH or Qt6_DIR is set."
    exit 1
}

if (Test-Path $BuildDir) {
    Remove-Item -Recurse -Force $BuildDir
}

Write-Host "using Qt prefix: $QtPrefix"
cmake -S . -B build\release -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH="$QtPrefix" `
    -DQt6_DIR="$QtPrefix\lib" `
    -DBUILD_TESTING=OFF `
    -DENABLE_TESTS=OFF

if ($LASTEXITCODE -ne 0) {
    Write-Error "build configuration failed"
    Remove-Item -Recurse -Force $BUILD_DIR
    exit 1
}

cmake --build $BuildDir --target whiteboard --verbose
if ($LASTEXITCODE -ne 0) {
    Write-Error "build failed"
    Remove-Item -Recurse -Force $BUILD_DIR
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

Write-Host "creating start menu shortcut"
$START_MENU = Join-Path ([Environment]::GetFolderPath("StartMenu")) "Programs"
$START_MENU_SHORTCUT = Join-Path $START_MENU "whiteboard.lnk"

$WshShell = New-Object -ComObject WScript.Shell

$ICON_PATH = "$ProjectDir\res\whiteboard.ico"

$Shortcut = $WshShell.CreateShortcut($START_MENU_SHORTCUT)
$Shortcut.TargetPath = $Exe
$Shortcut.WorkingDirectory = Split-Path $Exe
$Shortcut.IconLocation = $ICON_PATH
$Shortcut.Save()

$DesktopPath = [Environment]::GetFolderPath("Desktop")
$SHORTCUT_PATH = Join-Path $DesktopPath "whiteboard.lnk"
Write-Host "creating desktop shortcut"
$Shortcut = $WshShell.CreateShortcut($SHORTCUT_PATH)
$Shortcut.TargetPath = $Exe
$Shortcut.WorkingDirectory = Split-Path $Exe
$Shortcut.IconLocation = $ICON_PATH
$Shortcut.Save()

Write-Host "installation successful"
