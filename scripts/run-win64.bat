@echo off
setlocal

for %%I in ("%~f0") do set "SCRIPT_DIR=%%~dpI"
set "CONFIG=Debug"

:parse
if "%~1"=="" goto :run
if /I "%~1"=="-Config" (
    set "CONFIG=%~2"
    shift
    shift
    goto :parse
)
if /I "%~1"=="Debug" set "CONFIG=Debug" & shift & goto :parse
if /I "%~1"=="Release" set "CONFIG=Release" & shift & goto :parse
if /I "%~1"=="RelWithDebInfo" set "CONFIG=RelWithDebInfo" & shift & goto :parse
goto :run

:run
if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" if /I not "%CONFIG%"=="RelWithDebInfo" (
    echo Invalid configuration: %CONFIG%
    echo Use Debug, Release, or RelWithDebInfo.
    exit /b 1
)

for %%I in ("%SCRIPT_DIR%..") do set "ROOT=%%~fI"
set "EXE=%ROOT%\build\win64\%CONFIG%\iskra.exe"

if not exist "%EXE%" (
    echo Executable not found: %EXE%
    echo Build it first with scripts\build-win64.bat %CONFIG%
    exit /b 1
)

"%EXE%"
exit /b %errorlevel%
