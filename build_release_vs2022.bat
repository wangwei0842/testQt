@echo off
setlocal

set "QMAKE=D:\Qt\5.15.2\msvc2019_64\bin\qmake.exe"
set "WINDEPLOYQT=D:\Qt\5.15.2\msvc2019_64\bin\windeployqt.exe"

if "%OPENCV_DIR%"=="" (
    set "OPENCV_DIR=C:/opencv/build"
)

if not exist "%QMAKE%" (
    echo qmake not found: %QMAKE%
    exit /b 1
)

where nmake >nul 2>nul
if errorlevel 1 (
    echo nmake not found. Run this script in "x64 Native Tools Command Prompt for VS 2022".
    exit /b 1
)

pushd "%~dp0"

"%QMAKE%" ImageViewer.pro -spec win32-msvc "CONFIG+=release"
if errorlevel 1 (
    popd
    exit /b 1
)

nmake release
if errorlevel 1 (
    popd
    exit /b 1
)

if exist "%WINDEPLOYQT%" (
    "%WINDEPLOYQT%" --release "release\QtImageViewer.exe"
)

popd
endlocal
