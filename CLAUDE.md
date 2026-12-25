# CLAUDE.md: IMXRT1176EVK_Demo

Standing rules for Claude in this repo. Same way of working as STM32F407_Eval.
README.md has the build, flash and boot details.

An **agent** (`.claude/agents/`) is *who* does the work, a **skill** (`.claude/skills/`) is
*how* a step is done, a **spec** (`specs/SPEC-NNN-<slug>.md`) is *what* must be true when it is
done, and its `.hil.json` file is how the board proves it.

## Target and toolchain

- Board: NXP i.MX RT1170 EVK, **MIMXRT1176**, Cortex-M7 core at 24 MHz (crystal, no PLL).
  The Cortex-M4 core is unused.
- Code runs in place from QSPI flash (`0x30000000`); all data is in DTCM (256 KB).
- User LED (green, D6): pad GPIO_AD_04 = GPIO9_IO03, high = on. Red user LED (D34): pad
  GPIO_AD_26 = GPIO9_IO25, high = on; switched off at start.
- Toolchain: Arm GNU Toolchain 14.2.Rel1, CMake + Ninja, from `toolchain/`
  (`./scripts/setup_linux.sh`, not in git). On Windows `build.ps1` and `flash.ps1` use the
  installed tools (see README.md); the HIL gate and monitor are Linux only.
- OS: FreeRTOS V11.3.3 in `src/Os/FreeRTOS-Kernel` (third-party, do not edit).
- Probe: the J-Trace is shared with the STM32 board. **Before flashing, make sure it is on the
  EVK**; ask if you cannot tell. OpenOCD has no support for this chip.

## Reference examples

`example/` holds three NXP SDK demos (MCUXpresso projects), kept **only as design reference**:
GPIO LED on the CM7, GPIO LED on the CM4, and LVGL on the CM7. Read them to see how NXP sets up
clocks, pins and drivers. They are not part of our firmware: do not build, edit or include them,
and do not copy SDK code into `src/`.

## Commands

| Step | Command |
|------|---------|
| Build | `./scripts/build.sh -i` (incremental) or `-r` (rebuild) |
| Build on Windows | `.\scripts\build.ps1 -i` or `-r` |
| Flash + run | `./scripts/flash.sh` |
| Flash + run on Windows | `.\scripts\flash.ps1`, or `.\scripts\build.ps1 -i -f` |
| HIL gate | `./scripts/hil_test.sh -s specs/<spec>.hil.json [-b] [-n]`: exit 0 PASS, 1 FAIL, 2 setup error |
| Watch output (human) | `./scripts/monitor.sh` |

A HIL exit code 2 (no probe, no power) is an environment problem: report it, never "fix" it in code.

## Coding rules

- C11, bare-metal registers, **no NXP SDK, no CMSIS**. Take addresses and bits from the
  reference manual or NXP's device header, never from memory.
- **Static allocation only.** No `malloc`, no FreeRTOS dynamic APIs. printf comes from
  `src/Segger/rtt_printf.c` (no `%f`).
- Every `.c`/`.h` under `src/` is built. Include project headers **by bare name**, and keep
  header names unique; `cmake/include_rules.cmake` enforces this.
- Layering: `App/` -> `McuDrv/` -> registers. `Os/` owns tasks. App code never touches registers.
- Periodic work goes into `App_Task1ms/10ms/100ms/1s()` (`src/App/App.c`). Change task periods
  and priorities (`src/Os/os_tasks.c`) only if a spec says so.
- The MPU forbids all memory except DTCM, flash and `0x40000000..0x40FFFFFF`. To use other
  memory, add a region in `src/Startup/startup.c`.
- Changing `src/Startup/boot_header.c` or the linker script can stop the board from booting:
  only do it when a spec asks for it.
- Builds must have **0 warnings** (`-Wall -Wextra`).
- An RTT line the HIL gate parses is an interface: its format is defined in the spec.

## Definition of done (for any spec)

1. Every requirement R<n> is implemented.
2. `./scripts/build.sh -r` succeeds with 0 warnings.
3. `./scripts/hil_test.sh -s specs/<spec>.hil.json -b` exits 0.
4. The reviewer agent found no blocking issue.
5. The spec's Status is updated, and README/CLAUDE.md if behaviour or commands changed.
6. Work is on a branch `spec/SPEC-NNN-<slug>`, messages `SPEC-NNN: <what>`. Never commit to
   `main`, never force-push. Siwei approves and merges the pull request.

## Working without a human

When given a spec to implement, do not stop to ask. Delegate: `firmware-dev` implements,
`hil-tester` runs the gate, `reviewer` reviews. Loop firmware-dev <-> hil-tester until PASS (at
most 5 rounds), then reviewer. Stop and report only if the spec contradicts itself or these
rules, the probe may be on another board, the HIL gate returns 2, or 5 rounds did not reach PASS.
