@echo off
setlocal

set "NAME=%~1"
set "ARCH=%~2"
set "CONFIG=%~3"
set "GENERATOR=%~4"

if "%NAME%"=="" goto :usage
if "%ARCH%"=="" goto :usage
if "%CONFIG%"=="" set "CONFIG=Debug"

for %%I in ("%~dp0..") do set "ROOT=%%~fI"
set "BUILD=%ROOT%\build\%NAME%"

where cmake >nul 2>nul
if errorlevel 1 (
    echo cmake not found in PATH. Please install CMake ^>= 3.24.
    exit /b 1
)

echo ==^> Configuration: %NAME% ^(%ARCH%^)
if not "%GENERATOR%"=="" (
    cmake -S "%ROOT%" -B "%BUILD%" -A "%ARCH%" -G "%GENERATOR%"
) else (
    cmake -S "%ROOT%" -B "%BUILD%" -A "%ARCH%"
)
if errorlevel 1 (
    echo CMake configuration failed.
    exit /b 1
)

echo ==^> Build: %CONFIG%
cmake --build "%BUILD%" --config "%CONFIG%" --parallel
if errorlevel 1 (
    echo CMake build failed.
    exit /b 1
)

echo ==^> Done: %BUILD%\%CONFIG%\iskra.exe
exit /b 0

:usage
echo Usage: lib-build.bat ^<name^> ^<arch^> [config] [generator]
exit /b 1
