# i.MX RT1176 EVK demo

Live camera picture, GUI demo and LED blink for the NXP i.MX RT1170 EVK (MIMXRT1176, Cortex-M7 core). Same
structure as the STM32F407_Eval project: FreeRTOS V11.3.3 with static allocation only,
bare-metal registers. Only the camera, display, touch and clock setup use NXP SDK drivers, and the
GUI uses the emWin library.

The user LED (pad GPIO_AD_04) toggles once per second, and each toggle prints a heartbeat
over RTT (`blink N @ T ms, LED=1`). The core runs at 996 MHz.

## Camera

The display shows the live picture of the OV5640 camera on J2 (1280 x 720, 30 pictures per
second). `CAMERA_ROTATION` in `src/Config/DisplayConfig.h` turns it the other way round if it is
upside down, and `CAMERA_MAINS_HZ` (50 or 60) keeps lamps from making the picture flicker.
Instead of a picture the display can show one colour:

| Colour | Meaning |
|--------|---------|
| red | no camera found, or not an OV5640 |
| yellow | camera found, but no picture arrives |
| blue | setup error in the chip |

The reason is also printed over RTT (`CAM: ...`); `.\scripts\check.ps1` shows it.
The red LED shares its pad with the camera's power-down, so it must stay off.

## Display

**Camera or GUI:** `DEMO_SCREEN` in `src/Config/DisplayConfig.h` selects what is shown,
0 = camera, 1 = GUI.

The GUI is NXP's emWin demo (`example/evkmimxrt1170_emwin_gui_demo_cm7`): two pages with
buttons, sliders and shapes, used by touch. Connect the display to J48.

**Another display:** change `DEMO_PANEL` in `src/Config/DisplayConfig.h` and rebuild.

Without a display the LED still blinks. The GUI reports its start over RTT (`GUI: ...`).

## Build (Linux)

```bash
./scripts/setup_linux.sh     # once: GCC 14.2, CMake, Ninja into toolchain/ (not in git)
./scripts/build.sh -r        # full rebuild; -i for incremental
```

Output: `build/debug/imxrt1176_blinky.elf`, `.hex`, `.map`.

## Build (Windows)

```powershell
.\scripts\build.ps1          # incremental build
.\scripts\build.ps1 -r       # full rebuild; -Preset release for the release build
```

The script finds the tools itself, no `PATH` setup needed. Install them once:

| Tool | Version | Found in |
|------|---------|----------|
| Arm GNU Toolchain (arm-none-eabi) | 14.2.Rel1 | `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\` |
| CMake | 3.29 or newer | Visual Studio ("C++ CMake tools for Windows"), or `C:\Program Files\CMake\` |
| Ninja | any recent | Visual Studio (same component) |

Tools already on `PATH` are used first, and `ARM_GCC_ROOT` can name another compiler folder.
The output is the same as on Linux.

If Windows says that running scripts is disabled, allow local scripts for your user once:
`Set-ExecutionPolicy -Scope CurrentUser RemoteSigned`.

## Flash (Windows)

```powershell
.\scripts\flash.ps1          # or .\scripts\build.ps1 -i -f to build and flash
```

Needs a J-Link/J-Trace on the EVK's debug header and the SEGGER J-Link software in
`C:\Program Files\SEGGER\`. The script stops without writing if
the probe is on the STM32 board. Flashing overwrites the program that is in the EVK's flash.
If the firmware does not run, `.\scripts\check.ps1` shows the state of the board without
changing it. Testing on the board (HIL gate, monitor) has Linux scripts only for now.

## Flash (Linux)

```bash
./scripts/flash.sh           # or ./scripts/build.sh -i -f
```

It uses the SEGGER J-Link software if installed (J-Link/J-Trace on the debug header),
otherwise pyOCD (the board's own USB debugger). OpenOCD, used by the STM32 project, comes
without support for this chip. The board must be set to boot from its QSPI flash.

## Test on the board (Linux)

```bash
./scripts/hil_test.sh -s specs/SPEC-001-led-blink.hil.json -b   # build, flash, capture, check
./scripts/monitor.sh                                            # watch the printf output
```

Both need the SEGGER J-Link software and a J-Link/J-Trace on the EVK. Exit codes of the test:
0 pass, 1 fail, 2 setup error.

## Spec-driven work with Claude

Copy `specs/_TEMPLATE.md` and `specs/_TEMPLATE.hil.json` to `specs/SPEC-NNN-<slug>.*`, fill them
in, and ask Claude to implement the spec. The rules are in `CLAUDE.md`, the roles in
`.claude/agents/`, the procedures in `.claude/skills/`.

## How it boots

![Boot sequence](docs/boot-sequence.svg)

The boot ROM reads two blocks from flash (`src/Startup/boot_header.c`), then jumps to
`Reset_Handler`:

| Address | Content |
|---------|---------|
| `0x30000400` | flash configuration: NXP's values for the EVK, 4-bit read at 133 MHz (the newer EVKB has a different flash chip) |
| `0x30001000` | image vector table: where to start, and the SDRAM setup (`dcd.c`) that the boot ROM runs first |
| `0x30002000` | interrupt vectors, then the code, run in place |

Data, stacks and the RTT buffer are in DTCM (`0x20000000`, 256 KB), the frame buffers of
display and camera in the external SDRAM (`0x80000000`, 64 MB).

## Layout

```
linker/MIMXRT1176_cm7.ld      memory map
src/Startup/                  boot header; vectors, watchdogs, MPU, cache, .data/.bss
src/main.c                    init, create tasks, start scheduler
src/App/                      App_Task1ms/10ms/100ms/1s bodies, user LED, camera view (Camera/), GUI demo (Gui/)
src/McuDrv/                   clock, GPIO, camera, display, PXP and touch drivers; Nxp/ has the SDK files they use
src/Os/                       periodic tasks, GUI task, FreeRTOS hooks, FreeRTOS kernel (ARM_CM7 port)
src/Config/                   FreeRTOS configuration, display type, what is shown
src/Segger/                   RTT output and printf, emWin library
docs/                         diagrams (boot sequence as SVG and PNG)
example/                      NXP SDK demos, design reference only, not built
```

Every `.c`/`.h` under `src/` is built. Include project headers by bare name
(`#include "Led.h"`); `cmake/include_rules.cmake` enforces it.
