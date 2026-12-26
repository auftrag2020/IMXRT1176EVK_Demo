# Show what the board is doing, to find out why the firmware does not run.
# Read-only: writes no flash and does not reset; the core stops for a moment only.
# The output is also saved to build\check.log.
# Usage: .\scripts\check.ps1 [-Speed 4000]
[CmdletBinding()]
param([int]$Speed = 4000)   # SWD clock in kHz
$ErrorActionPreference = "Stop"
$jlink = Get-ChildItem "C:\Program Files*\SEGGER\JLink*\JLink.exe" -ErrorAction SilentlyContinue |
    Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
if (-not $jlink) { Write-Host "JLink.exe not found (see README.md > Flash)." -ForegroundColor Red; exit 1 }

# Addresses from NXP's MIMXRT1176_cm7.h. The flash comes last: reading it fails if the
# boot ROM did not set it up.
$commands = @(
    "mem32 0xE000ED00, 1"    # CPUID: xxxxC27x = Cortex-M7
    "mem32 0x40C04008, 3"    # SRC SBMR1, SBMR2, SRSR: boot switches, reset cause
    "h"                      # halt: prints PC, SP, IPSR
    "mem32 0xE000ED08, 1"    # VTOR: 30002000 = our firmware
    "mem32 0xE000ED14, 1"    # CCR: bit 17 = instruction cache on
    "mem32 0xE000ED28, 5"    # CFSR, HFSR, DFSR, MMFAR, BFAR: fault cause
    "mem32 0x40038000, 3"    # RTWDOG3 CS, CNT, TOVAL: CS bit 7 = still on
    "mem32 0x40C10000, 3"    # RTWDOG4
    "mem32 0x400E811C, 1"    # LED pad mux: A = GPIO9
    "mem32 0x40C64000, 2"    # GPIO9 DR, GDIR: bit 3 = LED
    "mem32 0x400CC000, 4"    # FlexSPI1 MCR0..2, AHBCR
    "g"
    "sleep 1500"
    "mem32 0x40C64000, 1"    # LED level again, 1.5 s later
    "mem32 0x40C04010, 1"    # SRSR again
    "h"
    "mem32 0x30000400, 4"    # flash: FCB, starts 42464346
    "mem32 0x30001000, 8"    # flash: IVT, starts 412000D1
    "mem32 0x30002000, 4"    # flash: vector table, starts 20040000
    "g"
    "qc"
)
$build = Join-Path (Split-Path -Parent $PSScriptRoot) "build"
New-Item -ItemType Directory -Force $build | Out-Null
$log = Join-Path $build "check.log"
$cmds = [IO.Path]::GetTempFileName()

# The firmware's printf text waits in RAM (rtt.c) until a debugger reads it. Without one
# the buffer keeps the first 1024 characters, so the start-up messages are there.
$text = [IO.Path]::GetTempFileName()
$map = Join-Path $build "debug\imxrt1176_blinky.map"
if ((Test-Path $map) -and ((Get-Content -Raw $map) -match '\.bss\.s_up_buf\s+(0x[0-9a-fA-F]+)\s+0x400\s')) {
    $commands = @("savebin `"$text`", $($Matches[1]), 0x400") + $commands
}
try {
    $commands | Set-Content -Encoding ascii $cmds
    & $jlink -NoGui 1 -ExitOnError 0 -AutoConnect 1 -Device MIMXRT1176xxxA_M7 -If SWD -Speed $Speed -CommandFile $cmds |
        Tee-Object -FilePath $log
    if ((Get-Item $text).Length -gt 0) {
        $printed = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($text)).Trim([char]0)
        "", "Printed by the firmware:", $printed | Tee-Object -FilePath $log -Append
    }
} finally {
    Remove-Item $cmds, $text -ErrorAction SilentlyContinue
}
