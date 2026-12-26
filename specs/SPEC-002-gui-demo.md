# SPEC-002: Show NXP's emWin GUI demo on the display

| Field    | Value |
|----------|-------|
| Status   | Picture confirmed on the board by Siwei; HIL gate not run. Needs `DEMO_SCREEN` 1 |
| Owner    | Siwei |
| Depends  | SPEC-001 |
| HIL file | `specs/SPEC-002-gui-demo.hil.json` |

## Goal

Run the GUI of `example/evkmimxrt1170_emwin_gui_demo_cm7` as a FreeRTOS task in this project.

## Requirements

- **R1** The display on J48 shall show the demo's two pages, and the widgets shall react to touch.
- **R2** The display type shall be selected in one place, `src/Config/DisplayConfig.h`
  (default: RK055AHD091, as in the example).
- **R3** The GUI shall run in its own task below all periodic tasks; SPEC-001 stays valid.
- **R4** Without a touch controller the LED shall keep blinking.
- **R5** Start-up shall print `GUI: start`, then `GUI: touch ready` or
  `GUI: no touch controller found`, then `GUI: display ready, <w> x <h>` and `GUI: running`.

## Constraints

- Static allocation only. NXP SDK and emWin files are allowed for display, touch and clocks.
- The flash configuration and the SDRAM setup in `boot_header.c`, and the linker script, change to
  the example's values.

## Acceptance criteria

| ID  | Criterion | Verified by |
|-----|-----------|-------------|
| AC1 | GUI starts | HIL: `GUI running`, `touch found` |
| AC2 | No assert or fault, boots once | HIL: `no assert/fault`, `boots exactly once` |
| AC3 | Periodic tasks stay on time | HIL: `no overruns` |
| AC4 | Builds with 0 warnings | build |
| AC5 | Picture and touch work | manual: look at the display, move a slider |
