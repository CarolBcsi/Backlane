param(
    [string]$RuntimeDirectory = '.\Backlane',
    [string]$Output = ".\backlane-diagnostics-$((Get-Date).ToString('yyyyMMdd-HHmmss')).zip"
)

. (Join-Path $PSScriptRoot 'ABCFrameworkTools.ps1')
$abcTool = Resolve-ABCFrameworkTool 'tools/collect_diagnostics.ps1'
& $abcTool -ProductRoot (Split-Path -Parent $PSScriptRoot) -BrandPrefix 'backlane' -GameId 'sp' -RuntimeDirectory $RuntimeDirectory -Output $Output
exit $LASTEXITCODE
