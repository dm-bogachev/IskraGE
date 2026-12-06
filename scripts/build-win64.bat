@echo off
setlocal

for %%I in ("%~f0") do set "SCRIPT_DIR=%%~dpI"
set "CONFIG=Debug"
set "GENERATOR="
set "SEEN_CONFIG="

:parse
if "%~1"=="" goto :build
if /I "%~1"=="-Config" (
    set "CONFIG=%~2"
    set "SEEN_CONFIG=1"
    shift
    shift
    goto :parse
)
if /I "%~1"=="-Generator" (
    set "GENERATOR=%~2"
    shift
    shift
    goto :parse
)
if not defined SEEN_CONFIG (
    set "CONFIG=%~1"
    set "SEEN_CONFIG=1"
) else if "%GENERATOR%"=="" (
    set "GENERATOR=%~1"
)
shift
goto :parse

:build
if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" if /I not "%CONFIG%"=="RelWithDebInfo" (
    echo Invalid configuration: %CONFIG%
    echo Use Debug, Release, or RelWithDebInfo.
    exit /b 1
)

call "%SCRIPT_DIR%lib-build.bat" win64 x64 "%CONFIG%" "%GENERATOR%"
exit /b %errorlevel%
