$ErrorActionPreference = "Stop"

$root = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$qtRoot = Join-Path $root ".qt\6.8.3\mingw_64"
$mingwRoot = Join-Path $root ".qt\Tools\mingw1310_64"
$outputDir = Join-Path $root "build\qt"
$outputExe = Join-Path $outputDir "ElevatorQt.exe"

function Invoke-Step([string]$label, [scriptblock]$Step) {
    & $Step
    if ($LASTEXITCODE -ne 0) {
        throw "$label failed with exit code $LASTEXITCODE"
    }
}

if (-not (Test-Path $qtRoot)) {
    throw "Qt SDK not found at $qtRoot"
}

if (-not (Test-Path $mingwRoot)) {
    throw "Qt MinGW toolchain not found at $mingwRoot"
}

New-Item -ItemType Directory -Force -Path $outputDir | Out-Null
$env:PATH = "$($qtRoot)\bin;$($mingwRoot)\bin;$env:PATH"

$sources = @(
    (Join-Path $root "src\main.cpp"),
    (Join-Path $root "src\backend\Elevator.cpp"),
    (Join-Path $root "src\backend\ElevatorController.cpp"),
    (Join-Path $root "src\frontend\ElevatorDoorWidget.cpp"),
    (Join-Path $root "src\frontend\MainWindow.cpp")
)

$includeFlags = @(
    "-I$(Join-Path $root 'include')",
    "-I$(Join-Path $qtRoot 'include')",
    "-I$(Join-Path $qtRoot 'include\QtWidgets')",
    "-I$(Join-Path $qtRoot 'include\QtGui')",
    "-I$(Join-Path $qtRoot 'include\QtCore')",
    "-I$(Join-Path $qtRoot 'mkspecs\win32-g++')"
)

$compileArgs = @(
    "-std=c++17",
    "-O2",
    "-Wall",
    "-Wextra",
    "-finput-charset=UTF-8",
    "-DUNICODE",
    "-DQT_WIDGETS_LIB",
    "-DQT_GUI_LIB",
    "-DQT_CORE_LIB"
) + $includeFlags + $sources + @(
    "-L$(Join-Path $qtRoot 'lib')",
    "-o", $outputExe,
    "-lQt6Widgets",
    "-lQt6Gui",
    "-lQt6Core",
    "-lshell32",
    "-lole32",
    "-luuid",
    "-lcomdlg32",
    "-ladvapi32",
    "-lgdi32",
    "-lwinmm",
    "-lws2_32",
    "-mwindows"
)

Invoke-Step "g++ build" { & (Join-Path $mingwRoot 'bin\g++.exe') @compileArgs }
Invoke-Step "windeployqt" { & (Join-Path $qtRoot 'bin\windeployqt.exe') --release --no-translations $outputExe }

Write-Host "Build succeeded:" $outputExe
