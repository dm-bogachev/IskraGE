param(
    [string] $Config = 'Debug',
    [string] $Distro = ''          # empty = дистрибутив WSL по умолчанию
)
$ErrorActionPreference = 'Stop'

# wslpath works best with forward slashes: the shell consumes backslashes
$root = (Split-Path $PSScriptRoot -Parent) -replace '\\', '/'

$wslArgs = @()
if ($Distro) { $wslArgs += @('-d', $Distro) }

$wslRoot = (& wsl.exe @wslArgs wslpath -a $root).Trim()
& wsl.exe @wslArgs bash "$wslRoot/scripts/build-wsl.sh" $Config
if ($LASTEXITCODE -ne 0) { throw "Build in WSL failed with an error." }