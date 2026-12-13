[CmdletBinding()]
param(
    [string]$BuildDirectory = '.build\windows-vs2022',
    [string]$Version = '1.0.0',
    [string]$OutputDirectory = '.build\release',
    [ValidateSet('Debug', 'Release', 'RelWithDebInfo', 'MinSizeRel')]
    [string]$Configuration = 'RelWithDebInfo',
    [switch]$AllowDirtySource
)

. (Join-Path $PSScriptRoot 'ABCFrameworkTools.ps1')
$abcTool = Resolve-ABCFrameworkTool 'tools/package_release.ps1'
& $abcTool -ProductRoot (Split-Path -Parent $PSScriptRoot) -BrandPrefix 'backlane' -BrandPascal 'Backlane' -BuildDirectory $BuildDirectory -Version $Version -OutputDirectory $OutputDirectory -Configuration $Configuration -AllowDirtySource:$AllowDirtySource
exit $LASTEXITCODE
