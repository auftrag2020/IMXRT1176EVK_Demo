---
name: rtt-monitor
description: Read the EVK's printf/RTT output - capture it to a file for analysis, or open a live terminal for a human. Use when debugging behaviour, checking what the firmware prints, or when the user wants to watch the output.
---

# RTT output

The firmware prints with `printf` (`src/Segger/rtt_printf.c`) into the SEGGER RTT buffer,
channel 0, in DTCM. The probe reads it while the CPU runs; no UART is involved. Needs the
SEGGER J-Link software and a J-Link/J-Trace on the EVK.

- For Claude: the `hil-test` skill leaves the raw capture in `build/hil/<spec>.rtt.txt`.
- For a human: `./scripts/monitor.sh` opens the RTT Viewer window, `-t` prints in the terminal.
- Globals such as `g_blinks` or `g_os_task_overruns` can be read without stopping the CPU:
  address from `arm-none-eabi-nm build/debug/imxrt1176_blinky.elf`, then J-Link Commander
  `mem32 <addr> <count>`.
- Text written while no host reads is dropped once the 1 KB buffer is full.
- At most 127 characters per printf call; no `%f`.
