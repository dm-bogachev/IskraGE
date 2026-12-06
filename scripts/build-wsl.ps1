param(
    [string] $Config = 'Debug',
    [string] $Distro = ''          # empty = default WSL distro, otherwise the name of the distro to use (e.g. Ubuntu-22.04)
)
$ErrorActionPreference = 'Stop'

# wslpath works best with forward slashes: the shell consumes backslashes
$root = (Split-Path $PSScriptRoot -Parent) -replace '\\', '/'

$wslArgs = @()
if ($Distro) { $wslArgs += @('-d', $Distro) }

$wslRoot = (& wsl.exe @wslArgs wslpath -a $root).Trim()
& wsl.exe @wslArgs bash "$wslRoot/scripts/build-wsl.sh" $Config
if ($LASTEXITCODE -ne 0) { throw "Build in WSL failed with an error." }