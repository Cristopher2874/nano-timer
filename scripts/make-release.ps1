Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$projectRoot = Resolve-Path (Join-Path $scriptDir "..")

$releaseRoot = Join-Path $projectRoot "release"
$stagingDir = Join-Path $releaseRoot "nano-timer"
$zipPath = Join-Path $releaseRoot "nano-timer-windows-x64.zip"
$exePath = Join-Path $stagingDir "nano-timer.exe"

if (Test-Path $stagingDir) {
    Remove-Item -Path $stagingDir -Recurse -Force
}

if (Test-Path $zipPath) {
    Remove-Item -Path $zipPath -Force
}

New-Item -Path $stagingDir -ItemType Directory -Force | Out-Null

$sources = @(
    "src/config.cpp",
    "src/input.cpp",
    "src/main.cpp",
    "src/render.cpp",
    "src/sound.cpp",
    "src/timer.cpp",
    "src/winmain.cpp"
)

$compileArgs = @(
    "-Os",
    "-s",
    "-DNDEBUG",
    "-ffunction-sections",
    "-fdata-sections",
    "-Wl,--gc-sections",
    "-std=c++17",
    "-mwindows",
    "-municode"
) + $sources + @(
    "-Iinclude",
    "-o",
    $exePath
)

Push-Location $projectRoot
try {
    & g++ @compileArgs
    if ($LASTEXITCODE -ne 0) {
        throw "g++ failed with exit code $LASTEXITCODE"
    }
}
finally {
    Pop-Location
}

# Copy only common runtime DLLs when they exist to keep package portable and lightweight.
$gpp = (Get-Command g++ -ErrorAction Stop).Source
$toolchainBin = Split-Path -Parent $gpp
$runtimeCandidates = @(
    "libstdc++-6.dll",
    "libgcc_s_seh-1.dll",
    "libgcc_s_dw2-1.dll",
    "libwinpthread-1.dll"
)

foreach ($dllName in $runtimeCandidates) {
    $dllPath = Join-Path $toolchainBin $dllName
    if (Test-Path $dllPath) {
        Copy-Item -Path $dllPath -Destination (Join-Path $stagingDir $dllName) -Force
    }
}

$configPath = Join-Path $stagingDir "config.ini"
@(
    "focus=25",
    "short=5",
    "long=15"
) | Set-Content -Path $configPath -Encoding ASCII

$releaseReadmePath = Join-Path $stagingDir "README.txt"
@(
    "Nano-Timer",
    "",
    "Quick start:",
    "1) Double click nano-timer.exe",
    "2) Set minutes and click Start",
    "3) Config is saved in config.ini",
    "",
    "This package contains only required files for runtime."
) | Set-Content -Path $releaseReadmePath -Encoding ASCII

Compress-Archive -Path (Join-Path $stagingDir "*") -DestinationPath $zipPath -CompressionLevel Optimal

$exeSizeKB = [math]::Round(((Get-Item $exePath).Length / 1KB), 1)
$zipSizeKB = [math]::Round(((Get-Item $zipPath).Length / 1KB), 1)

Write-Host "Release ready"
Write-Host "Folder: $stagingDir"
Write-Host "Exe:    $exePath ($exeSizeKB KB)"
Write-Host "Zip:    $zipPath ($zipSizeKB KB)"