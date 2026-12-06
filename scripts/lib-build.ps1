# Common logic for building on Windows (Visual Studio generator).
# Connected via dot-sourcing: . "$PSScriptRoot\lib-build.ps1"

function Invoke-IskraBuild {
    param(
        [Parameter(Mandatory)] [string] $Name,    # name of the build folder: win64, win32
        [Parameter(Mandatory)] [string] $Arch,    # platform of VS: x64 or Win32
        [string] $Config = 'Debug',
        [string] $Generator = ''                  # empty = CMake will select the found Visual Studio
    )

    $ErrorActionPreference = 'Stop'

    $root  = Split-Path $PSScriptRoot -Parent
    $build = Join-Path $root "build\$Name"

    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
        throw "cmake not found in PATH. Please install CMake >= 3.24."
    }

    $cfgArgs = @('-S', $root, '-B', $build, '-A', $Arch)
    if ($Generator) { $cfgArgs += @('-G', $Generator) }

    Write-Host "==> Configuration: $Name ($Arch)" -ForegroundColor Cyan
    & cmake @cfgArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed." }

    Write-Host "==> Build: $Config" -ForegroundColor Cyan
    & cmake --build $build --config $Config --parallel
    if ($LASTEXITCODE -ne 0) { throw "CMake build failed." }

    Write-Host "==> Done: $build\$Config\iskra.exe" -ForegroundColor Green
}