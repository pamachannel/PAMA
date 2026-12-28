param(
    [string]$BuildDir = "build",
    [switch]$UserInstall,
    [switch]$Uninstall
)

$ErrorActionPreference = "Stop"
$bundleName = "PAMA VOX.vst3"

$destination = if ($UserInstall) {
    Join-Path $env:LOCALAPPDATA "Programs\Common\VST3"
} else {
    Join-Path $env:ProgramFiles "Common Files\VST3"
}

if (-not (Test-Path $BuildDir)) {
    throw "Build directory '$BuildDir' was not found. Run CMake and compile PAMAVOX_VST3 first."
}

$bundles = @(Get-ChildItem -LiteralPath $BuildDir -Filter "*.vst3" -Recurse -Directory |
    Where-Object { $_.Name -eq $bundleName })

if ($bundles.Count -eq 0) {
    throw "PAMA VOX.vst3 was not found below '$BuildDir'. Compile target PAMAVOX_VST3 first."
}

$source = $bundles | Sort-Object LastWriteTimeUtc -Descending | Select-Object -First 1
$target = Join-Path $destination $bundleName

if ($Uninstall) {
    if (Test-Path $target) {
        Remove-Item -LiteralPath $target -Recurse -Force
        Write-Host "Removed $target"
    } else {
        Write-Host "PAMA VOX is not installed at $target"
    }
    exit 0
}

New-Item -ItemType Directory -Force -Path $destination | Out-Null
if (Test-Path $target) {
    Remove-Item -LiteralPath $target -Recurse -Force
}
Copy-Item -LiteralPath $source.FullName -Destination $target -Recurse -Force
Write-Host "Installed PAMA VOX to $target"
Write-Host "Rescan plugins in your DAW."
