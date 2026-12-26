# SPEC-004: Blink the user LED from the Cortex-M4

| Field    | Value |
|----------|-------|
| Status   | Verified on the board (HIL checks, R6, R7); AC5 picture and AC7 LED still to be seen by Siwei |
| Owner    | Siwei |
| Depends  | SPEC-001, SPEC-003 |
| HIL file | `specs/SPEC-004-cm4-led-blink.hil.json` |

**Changed by SPEC-005:** there is now one program for both cores. The separate M4 program (`src_cm4/`),
its linker script and `Cm4Shared.h` are gone, and R3, R4 and the Interfaces below no longer apply.
In R5 the second line is now `no blink for <n> s`. The criteria stay the same.

## Goal

Show how the two cores of the RT1176 are started and run side by side: the Cortex-M4 blinks the
user LED with its own FreeRTOS, while the Cortex-M7 keeps running camera and display.
The startup sequence is in `docs/dual-core-startup.svg`.

## Requirements

- **R1** The M7 shall set up both cores' clocks (M4: 392.7 MHz) and the LED pin, copy the M4
  program from flash into the M4's code memory, and only then release the M4 from reset. It shall
  not wait for the M4.
- **R2** The M4 shall run its own FreeRTOS from its own memory, with one task that toggles the
  user LED every 1000 ms. The LED shall start off.
- **R3** After each toggle the M4 shall write its FreeRTOS time, the LED state and the number of
  toggles to the shared memory (`Cm4Shared.h`), the number last.
- **R4** The M7 shall print every toggle once, in the format of SPEC-001 R2. `<t>` is now the M4's time.
- **R5** The M7 shall print `CM4: running, CPUID <id>` once the M4 runs, where the M4 itself has read
  `<id>`, and `CM4: no blink for <n> s` each second when the M4 has not blinked for 3 s or longer.
- **R6** The debugger's normal reset (J-Link `r`, as in `flash.ps1`) shall restart both cores.
- **R7** A fault on the M4 shall not stop or reset the M7.
- **R8** Both programs shall be in one `.hex` file; build and flash commands stay the same.

## Interfaces

- `src_cm4/`: the M4 program. `linker/MIMXRT1176_cm4.ld`: its memory.
- `src/McuDrv/Cm4/`: `Cm4_Start()`, `Cm4_Read()` and the shared memory, used by the M7.
- RTT lines, printed by the M7: `blink <n> @ <t> ms, LED=<s>` from the 100 ms task, the `CM4: ...` lines
  of R5, and `overruns ...` (SPEC-001 R3, the M7's tasks) from the 1 s task.

## Constraints

- Static allocation only, on both cores. After the release the M4 changes no clock or pin setup,
  and writes the LED pin only through the GPIO's TOGGLE register, because the M7 uses other pins
  of the same GPIO.
- `boot_header.c` and the M7's linker script do not change. SPEC-003 stays valid.

## Acceptance criteria

| ID  | Criterion | Verified by |
|-----|-----------|-------------|
| AC1 | The M4 runs (a Cortex-M4 CPUID is 410FC24x) | HIL: `M4 runs` |
| AC2 | Blinks every 1000 ms +- 1 ms, on for odd `<n>` | HIL: `LED reported`, `1 s period`, `LED toggles each 1 s` |
| AC3 | The M4 does not stop | HIL: `M4 keeps blinking` |
| AC4 | The M7 boots once, without fault or missed deadline | HIL: `boots exactly once`, `no assert/fault`, `no overruns` |
| AC5 | The camera still works | HIL: `camera found`, `pictures arrive`; manual: look at the display |
| AC6 | Builds with 0 warnings | build |
| AC7 | The green LED blinks | manual: look at the board |

## Notes

The M4's start address must be the bus address of its code memory, 0x20200000. With 0x1FFE0000, the
M4's own address of the same memory, it fails to read its first vectors and locks up (seen on the board).

## Out of scope

Messages from the M7 to the M4, interrupts between the cores (MU), restarting only one core, debugging the M4 with the probe.
