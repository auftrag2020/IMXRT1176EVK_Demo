# i.MX RT1176 EVK demo

Live camera picture, GUI demo and LED blink for the NXP i.MX RT1170 EVK (MIMXRT1176, Cortex-M7 and Cortex-M4 core). Same
structure as the STM32F407_Eval project: FreeRTOS V11.3.3 with static allocation only,
bare-metal registers. Only the camera, display, touch and clock setup use NXP SDK drivers, and the
GUI uses the emWin library.

The user LED (pad GPIO_AD_04) toggles once per second, and each toggle prints a heartbeat
over RTT (`blink N @ T ms, LED=1`). The Cortex-M7 runs at 996 MHz.

## Two cores

There is one program for both cores, and one table that says which core runs which task,
[`src/Config/SystemConfig.c`](src/Config/SystemConfig.c):

```c
/* name     init             run              period prio stack  core  uses */
{ "1s",     NULL,            App_Task1s,       1000, 3,   384u, CM7, USES_NOTHING },
{ "Blink",  NULL,            App_Blink,        1000, 2,   256u, CM4, USES_LED },
```

To blink the LED from the Cortex-M7, change `CM4` to `CM7` there and rebuild. App and drivers do not change.

| Part | Knows the core? | Names | Runs from |
|------|-----------------|-------|-----------|
| App, drivers | no | `Led_Toggle` | flash, one copy for both cores |
| FreeRTOS, start-up, main | yes, one per core | `cm7_vTaskDelay`, `cm4_vTaskDelay` | M7: flash; M4: its RAM |

Camera, display and GUI are the exception: NXP's drivers and emWin are made for the M7, so their task
must stay there. The M7 boots first and starts the M4:

![Startup of both cores](docs/dual-core-startup.svg)

`printf` works on both cores; the M4's text goes through shared memory to the M7, which prints it.
If the M4 stops, the M7 prints `no blink for N s` and keeps running.

## Camera

The display shows the live picture of the OV5640 camera on J2 (1280 x 720, 30 pictures per
second). `CAMERA_ROTATION` in `src/Config/DisplayConfig.h` turns it the other way round if it is
upside down, and `CAMERA_MAINS_HZ` (50 or 60) keeps lamps from making the picture flicker.
Instead of a picture the display can show one colour:

| Colour | Meaning |
|--------|---------|
| red | no camera found, or not an OV5640 |
| yellow | camera found, but no picture arrives; the camera is restarted every 2 seconds until one does |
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
`cm7_Reset_Handler`:

| Address | Content |
|---------|---------|
| `0x30000400` | flash configuration: NXP's values for the EVK, 4-bit read at 133 MHz (the newer EVKB has a different flash chip) |
| `0x30001000` | image vector table: where to start, and the SDRAM setup (`dcd.c`) that the boot ROM runs first |
| `0x30002000` | interrupt vectors, then the code, run in place |

The M7's data, stacks and the RTT buffer are in DTCM (`0x20000000`, 256 KB), the frame buffers of
display and camera in the external SDRAM (`0x80000000`, 64 MB). The M4's data is at `0x20240000` and
the variables of App and drivers, which both cores can reach, at `0x20260000` (128 KB each).

## Layout

```
linker/                       MIMXRT1176.ld and its parts: memory map, flash, each core's RAM, shared RAM, SDRAM
src/Startup/                  boot header; per core: vectors and start-up (cm7_startup.c, cm4_startup.c)
src/cm7_main.c, cm4_main.c    per core: init, create tasks, start scheduler
src/App/                      App_Task1ms/10ms/100ms/1s and App_Blink, user LED, camera view (Camera/), GUI demo (Gui/)
src/McuDrv/                   start of the M4 (Cm4/), clock, GPIO, camera, display, PXP and touch drivers; Nxp/ has the SDK files they use
src/Os/                       Os.h for App and drivers; task runner, hooks and FreeRTOS kernel, built for each core
src/Config/                   task table (SystemConfig.c), FreeRTOS configuration, display type, what is shown
src/Segger/                   RTT output and printf, emWin library
docs/                         diagrams (boot sequence, startup of both cores)
example/                      NXP SDK demos, design reference only, not built
```

Every `.c`/`.h` under `src/` is built. Include project headers by bare name
(`#include "Led.h"`); `cmake/include_rules.cmake` enforces it.
