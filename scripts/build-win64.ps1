param(
    [ValidateSet('Debug', 'Release', 'RelWithDebInfo')] [string] $Config = 'Debug',
    [string] $Generator = ''
)
. "$PSScriptRoot\lib-build.ps1"
Invoke-IskraBuild -Name win64 -Arch x64 -Config $Config -Generator $Generator