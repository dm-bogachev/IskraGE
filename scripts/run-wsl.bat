@echo off
setlocal

for %%I in ("%~f0") do set "SCRIPT_DIR=%%~dpI"
set "CONFIG="
set "DISTRO="

:parse
if "%~1"=="" goto :run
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
shift
goto :parse

:run
where wsl.exe >nul 2>nul
if errorlevel 1 (
    echo wsl.exe not found in PATH.
    exit /b 1
)

for %%I in ("%SCRIPT_DIR%..") do set "ROOT=%%~fI"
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

wsl.exe %DISTRO_ARGS% bash -lc "test -x '%WSL_PATH%/build/wsl/iskra' && cd '%WSL_PATH%/build/wsl' && exec ./iskra"
exit /b %errorlevel%
