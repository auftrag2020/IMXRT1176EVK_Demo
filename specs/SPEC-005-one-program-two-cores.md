# SPEC-005: One program for both cores, tasks assigned in one table

| Field    | Value |
|----------|-------|
| Status   | Verified on the board, except that Siwei still has to look at the LED and the picture |
| Owner    | Siwei |
| Depends  | SPEC-001, SPEC-003, SPEC-004 |
| HIL file | `specs/SPEC-005-one-program-two-cores.hil.json` |

## Goal

Keep the code easy to follow and to debug as the system grows. App and drivers do not know about
cores. The system designer decides in one place which core runs which task.

## Requirements

- **R1** All our source code shall be in one `src/`, sorted by function, and build into one `.elf` and
  one `.hex`. Build and flash commands stay the same.
- **R2** One table, `src/Config/SystemConfig.c`, shall define every task: function, period, priority,
  stack, core and the peripherals it uses. Changing the core there shall be all it takes to move a task.
- **R3** App and driver code shall be core-neutral. It exists once in the program, and the same copy
  runs on either core. `printf`, `Os_TimeMs()` and `Os_DelayMs()` shall work on both.
- **R4** What exists once per core (start-up, handlers, main, FreeRTOS, task runner) shall have the
  prefix `cm7_` or `cm4_`, also in the debugger. The build shall fail if such a name has no prefix.
- **R5** The M4's part of the OS shall run from RAM; the M7 loads it before it starts the M4.
- **R6** The start shall stop with an `ASSERT` line if a peripheral is used by tasks on both cores, or
  if a task with display or camera is on the M4.
- **R7** A fault on the M4 shall not stop or reset the M7, which then prints `no blink for <n> s`.

## Interfaces

- `Os.h`: OS services for App and drivers. `rtt.h`: printing from both cores.
- RTT: `overruns` lists every task with a period, by its name in the table:
  `overruns 1ms=<a> 10ms=<b> 100ms=<c> 1s=<d> Blink=<e>`.
- RTT: `no blink for <n> s` replaces `CM4: no blink for <n> s` (SPEC-004 R5).
- `linker/MIMXRT1176.ld` replaces the two linker scripts. It includes one part per memory and core. The boot header keeps its content; only the
  name of the reset handler changes.

## Constraints

- Static allocation only. FreeRTOS, NXP and emWin files are not changed.
- Camera, display, touch and GUI stay on the M7: NXP's drivers and emWin are made for it.
- Neutral code uses no `double` and converts no `float` to a 64-bit integer: the C library's code for
  that uses instructions which the M4 does not have.

## Acceptance criteria

| ID  | Criterion | Verified by |
|-----|-----------|-------------|
| AC1 | With `Blink` on CM4, all checks of the HIL file pass | HIL |
| AC2 | With `Blink` on CM7, and no other change, they pass too | HIL, second build |
| AC3 | The task really moves | manual, J-Link: `cm4_uxCurrentNumberOfTasks` is 3 for AC1 and 2 for AC2 |
| AC4 | SPEC-001, SPEC-003 and SPEC-004 still pass | HIL |
| AC5 | A forced fault on the M4 does not stop the M7 | manual, J-Link |
| AC6 | Builds with 0 warnings, debug and release | build |

## Out of scope

Moving a task while the program runs; locks and messages between tasks on different cores.
