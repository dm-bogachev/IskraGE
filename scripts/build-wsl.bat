@echo off
setlocal

set "CONFIG=Debug"
set "DISTRO="

:parse
if "%~1"=="" goto :build
if /I "%~1"=="-Config" (
    set "CONFIG=%~2"
    shift
    shift
    goto :parse
)
if /I "%~1"=="-Distro" (
    set "DISTRO=%~2"
    shift
    shift
    goto :parse
)
if "%CONFIG%"=="Debug" (
    set "CONFIG=%~1"
) else if "%DISTRO%"=="" (
    set "DISTRO=%~1"
)
shift
goto :parse

:build
if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" if /I not "%CONFIG%"=="RelWithDebInfo" (
    echo Invalid configuration: %CONFIG%
    echo Use Debug, Release, or RelWithDebInfo.
    exit /b 1
)

where wsl.exe >nul 2>nul
if errorlevel 1 (
    echo wsl.exe not found in PATH.
    exit /b 1
)

for %%I in ("%~dp0..") do set "ROOT=%%~fI"
set "WSL_ROOT=%ROOT:\=/%"

if not "%DISTRO%"=="" (
    set "DISTRO_ARGS=-d "%DISTRO%""
) else (
    set "DISTRO_ARGS="
)

set "WSL_PATH="
for /f "usebackq delims=" %%I in (`wsl.exe %DISTRO_ARGS% wslpath -a "%WSL_ROOT%"`) do set "WSL_PATH=%%I"
if "%WSL_PATH%"=="" (
    echo Failed to resolve the project path in WSL.
    exit /b 1
)

wsl.exe %DISTRO_ARGS% bash "%WSL_PATH%/scripts/build-wsl.sh" "%CONFIG%"
if errorlevel 1 (
    echo Build in WSL failed with an error.
    exit /b 1
)

exit /b 0
