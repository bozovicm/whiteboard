$ErrorActionPreference = "Stop"

$PROJECT_DIR = Get-Location
$BUILD_DIR = Join-Path $PROJECT_DIR "build\release"
$HOME_DIR = [Environment]::GetFolderPath("UserProfile")

Write-Host "project dir: $PROJECT_DIR"
Write-Host "build dir: $BUILD_DIR"

if (-not (Test-Path $BUILD_DIR)) {
    New-Item -ItemType Directory -Path $BUILD_DIR | Out-Null
}

$FILE_DIR = Read-Host "enter the shortcut location relative to user's directory"
$EXEC_FULL_PATH = Join-Path $HOME_DIR $FILE_DIR

$SHORTCUT_PATH = Join-Path $EXEC_FULL_PATH "whiteboard.lnk"

Write-Host "this will be the shortcut location: "
Write-Host $SHORTCUT_PATH

$ans = Read-Host "is this okay? [y/n] "

if ($ans -ne "y") {
    exit 1
}

if (-not (Test-Path $EXEC_FULL_PATH)) {
    Write-Host "directory $EXEC_FULL_PATH does not exist. reverting changes and exiting"
    Remove-Item -Recurse -Force $BUILD_DIR
    exit 1
}

Write-Host "configuring build..."

$env:CMAKE_PREFIX_PATH = "C:\Qt\6.10.2\mingw_64\lib\cmake"
$env:PATH += ";C:\Qt\6.10.2\mingw_64\bin"

cmake -S $PROJECT_DIR -B $BUILD_DIR -G "Ninja" -DCMAKE_BUILD_TYPE=Release
if ($LASTEXITCODE -ne 0) {
    Write-Host "configuration failed. reverting changes and exiting..."
    Remove-Item -Recurse -Force $BUILD_DIR
    exit 1
}

Write-Host "starting build..."
cmake --build $BUILD_DIR
if ($LASTEXITCODE -ne 0) {
    Write-Host "configuration failed. reverting changes and exiting..."
    Remove-Item -Recurse -Force $BUILD_DIR
    exit 1
}

Write-Host "creating start menu shortcut..."
$START_MENU = Join-Path ([Environment]::GetFolderPath("StartMenu")) "Programs"

$START_MENU_SHORTCUT = Join-Path $START_MENU "whiteboard.lnk"

$TARGET_EXE = Join-Path $BUILD_DIR "whiteboard.exe"
$ICON_PATH = Join-Path $PROJECT_DIR "res\whiteboard.ico"

Write-Host "creating shortcuts..."
$WshShell = New-Object -ComObject WScript.Shell

$Shortcut = $WshShell.CreateShortcut($START_MENU_SHORTCUT)
$Shortcut.TargetPath = $TARGET_EXE
$Shortcut.WorkingDirectory = Split-Path $TARGET_EXE
$Shortcut.IconLocation = $ICON_PATH
$Shortcut.Save()

$Shortcut = $WshShell.CreateShortcut($SHORTCUT_PATH)
$Shortcut.TargetPath = $TARGET_EXE
$Shortcut.WorkingDirectory = Split-Path $TARGET_EXE
$Shortcut.IconLocation = $ICON_PATH
$Shortcut.Save()

Write-Host "copying qt dlls to installation folder..."
$QtBin = "C:\Qt\6.10.2\mingw_64\bin"
& "$QtBin\windeployqt.exe" "$BUILD_DIR\whiteboard.exe"

Write-Host ""
Write-Host "installation finished. the application is available in the start menu and the chosen location."