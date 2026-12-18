# Gera a build Windows em Builds\JamHubbers_v<versao>_<data>, com um .zip ao lado.
# Uso:  .\Tools\build.ps1 -Version 0.1.0              (Development: log e teste -JamSmoke)
#       .\Tools\build.ps1 -Version 1.0.0 -Shipping    (entrega final)
param(
    [Parameter(Mandatory = $true)][string]$Version,
    [switch]$Shipping,
    [switch]$NoZip
)
$ErrorActionPreference = 'Stop'

$root = Split-Path $PSScriptRoot -Parent
$project = Join-Path $root 'Jam_Hubbers.uproject'
$uat = 'C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\RunUAT.bat'
$config = if ($Shipping) { 'Shipping' } else { 'Development' }
$name = "JamHubbers_v${Version}_$(Get-Date -Format 'yyyyMMdd-HHmm')"
if (-not $Shipping) { $name += '_dev' }
$output = Join-Path $root "Builds\$name"

New-Item -ItemType Directory -Force $output | Out-Null
$timer = [Diagnostics.Stopwatch]::StartNew()
& $uat BuildCookRun "-project=$project" -noP4 -utf8output -platform=Win64 "-clientconfig=$config" `
    -build -cook -stage -pak -iostore -compressed -prereqs -archive "-archivedirectory=$output" |
    Tee-Object -FilePath "$output.log" | Select-String -Pattern 'Error:|error C|BUILD |Success - |LogCook: Display: Cooked packages'
if ($LASTEXITCODE -ne 0) {
    Write-Host "FALHOU (codigo $LASTEXITCODE). Log completo: $output.log"
    exit $LASTEXITCODE
}

if (-not $NoZip) {
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    [IO.Compression.ZipFile]::CreateFromDirectory($output, "$output.zip")
}
$size = (Get-ChildItem $output -Recurse -File | Measure-Object Length -Sum).Sum / 1MB
Write-Host ("OK em {0:n0} s | {1:n0} MB | {2}" -f $timer.Elapsed.TotalSeconds, $size, $output)
