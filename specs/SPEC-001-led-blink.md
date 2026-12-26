# SPEC-001: Blink the user LED once per second

| Field    | Value |
|----------|-------|
| Status   | Implemented; not yet verified on the board |
| Owner    | Siwei |
| Depends  | none |
| HIL file | `specs/SPEC-001-led-blink.hil.json` |

Since SPEC-005 `App_Blink()` toggles the LED, on the core chosen in `SystemConfig.c`; `<t>` is that
core's time. The line of R3 ends with one more counter, `Blink=<e>`. All criteria stay the same.

## Goal

Prove that the firmware boots from the EVK's flash and that FreeRTOS runs its tasks on time.

## Requirements

- **R1** The user LED (pad GPIO_AD_04) shall start off and toggle every 1000 ms from `App_Task1s()`.
- **R2** After each toggle it shall print `blink <n> @ <t> ms, LED=<s>`: `<n>` counts from 1,
  `<t>` is the FreeRTOS tick time in ms, `<s>` the state read back with `Led_Get()` (1 = on).
- **R3** It shall then print `overruns 1ms=<a> 10ms=<b> 100ms=<c> 1s=<d>`.
- **R4** No periodic task shall miss a deadline.
- **R5** At start it shall print one line containing `FreeRTOS V<x>.<y>.<z> up`.

## Acceptance criteria

| ID  | Criterion | Verified by |
|-----|-----------|-------------|
| AC1 | Boots once and keeps running | HIL: `boots exactly once`, `no assert/fault`, `LED reported` |
| AC2 | Period is 1000 ms +- 1 ms | HIL: `1 s period` |
| AC3 | LED changes state every time (on for odd `<n>`) | HIL: `LED toggles each 1 s` |
| AC4 | All overrun counters stay 0 | HIL: `overruns reported`, `no overruns` |
| AC5 | Builds with 0 warnings | build |
| AC6 | The LED visibly blinks | manual: look at the board |

## Out of scope

Clock accuracy: `<t>` is the chip's own time, so a slow clock would still read 1000 ms.
