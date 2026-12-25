# Write the firmware to the EVK's QSPI flash with a J-Link/J-Trace, then reset and run.
# Usage: .\scripts\flash.ps1 [-Preset debug|release] [-Speed 4000]
[CmdletBinding()]   # reject unknown options instead of ignoring them
param(
    [Alias("p")][ValidateSet("debug", "release")][string]$Preset = "debug",
    [int]$Speed = 4000   # SWD clock in kHz
)
$ErrorActionPreference = "Stop"
function Fail($msg) { Write-Host $msg -ForegroundColor Red; exit 1 }

$root = Split-Path -Parent $PSScriptRoot
$hex = Join-Path $root "build\$Preset\imxrt1176_blinky.hex"
if (-not (Test-Path $hex)) { Fail "No firmware at $hex. Run .\scripts\build.ps1 -Preset $Preset first." }

# SEGGER's folder comes before PATH: a Java JDK on PATH has its own jlink.exe.
$jlink = Get-ChildItem "C:\Program Files*\SEGGER\JLink*\JLink.exe" -ErrorAction SilentlyContinue |
    Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
if (-not $jlink) {
    $jlink = Get-Command JLink.exe -All -ErrorAction SilentlyContinue |
        Where-Object { $_.Source -like "*SEGGER*" } | Select-Object -First 1 -ExpandProperty Source
}
if (-not $jlink) { Fail "JLink.exe not found. Install the SEGGER J-Link software (see README.md > Flash)." }

# Runs J-Link commands on the EVK's Cortex-M7 core; the exit code is in $LASTEXITCODE.
function Invoke-JLink([string[]]$commands) {
    $cmds = [IO.Path]::GetTempFileName()
    try {
        $commands + "qc" | Set-Content -Encoding ascii $cmds
        & $jlink -NoGui 1 -ExitOnError 1 -AutoConnect 1 -Device MIMXRT1176xxxA_M7 -If SWD -Speed $Speed -CommandFile $cmds
    } finally {
        Remove-Item $cmds -ErrorAction SilentlyContinue
    }
}

# The probe is shared with the STM32 board, so check the core before writing:
# CPUID bits 15..4 are 0xC27 on a Cortex-M7 (EVK) and 0xC24 on a Cortex-M4 (STM32F407).
$log = @(Invoke-JLink "mem32 0xE000ED00, 1")
$cpuid = [regex]::Match(($log -join "`n"), 'E000ED00 = ([0-9A-Fa-f]{8})').Groups[1].Value
if (-not $cpuid) {
    $log | Select-Object -Last 15 | Write-Host
    Fail "No connection to the board, nothing was written. Is the probe plugged into this PC and the EVK, and the EVK powered?"
}
if ($cpuid -notmatch 'C27.$') { Fail "The probe is not on the EVK (CPUID $cpuid is no Cortex-M7). Nothing was written." }

Write-Host "Flashing build\$Preset\imxrt1176_blinky.hex to the EVK" -ForegroundColor Cyan
Invoke-JLink "r", "h", "loadfile `"$hex`"", "r", "g" |
    Tee-Object -FilePath (Join-Path $root "build\flash.log")
if ($LASTEXITCODE -ne 0) { Fail "Flashing failed (J-Link exit code $LASTEXITCODE)." }
Write-Host "Flashed, and the board was reset" -ForegroundColor Green
