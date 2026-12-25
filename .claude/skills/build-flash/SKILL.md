---
name: build-flash
description: Build the i.MX RT1176 firmware with Arm GCC/CMake/Ninja and flash it to the EVK. Use whenever code under src/ changed and must be compiled, checked for warnings, or put on the hardware.
---

# Build and flash

## Build

`./scripts/build.sh -i` incremental (default), `-r` full rebuild (use before declaring a spec done).
If tools are missing, run `./scripts/setup_linux.sh` once.

- Output: `build/debug/imxrt1176_blinky.elf/.hex/.map`.
- Each step prints `[OK]`, `[WARNING]` or `[ERROR]`. Treat any `[WARNING]` as a failure:
  fix it, do not suppress it with pragmas or by removing `-Wextra`.
- Configure errors about includes come from `cmake/include_rules.cmake`: use bare header
  names (`#include "Led.h"`) and keep header names unique.
- The memory table shows FLASH/RAM use. Report it if RAM grows by more than 2 KB.

## Flash

`./scripts/flash.sh`, or build and flash with `./scripts/build.sh -i -f`.

- First make sure the probe is on the EVK: the same J-Trace is also used for the STM32 board.
- Uses the SEGGER J-Link software, or pyOCD for the EVK's own USB debugger (`-t pyocd`).
- No tool, no probe or no board power is an environment problem: report it and stop. Do not
  change scripts or code because of it.

## Done when

Build exits 0 with no `[WARNING]` lines, and (if flashed) the flash script exits 0.
