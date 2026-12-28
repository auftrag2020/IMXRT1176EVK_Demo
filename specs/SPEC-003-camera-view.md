# SPEC-003: Show the live camera picture on the display

| Field    | Value |
|----------|-------|
| Status   | Live picture confirmed on the board by Siwei; HIL gate not run |
| Owner    | Siwei |
| Depends  | SPEC-001, SPEC-002 |
| HIL file | `specs/SPEC-003-camera-view.hil.json` |

## Goal

Show the picture of the OV5640 camera on J2 live on the display on J48, as NXP's
`driver_examples/csi/mipi_rgb/cm7` does, but as a FreeRTOS task in this project.

## Requirements

- **R1** The display shall show the camera's picture, 1280 x 720 turned by 90 degrees to fill the
  display, at up to 30 pictures per second.
- **R2** `src/Config/DisplayConfig.h` shall select camera or GUI demo (`DEMO_SCREEN`) and the
  direction the picture is turned (`CAMERA_ROTATION`).
- **R3** The camera view shall run in the display task, below all periodic tasks; SPEC-001 stays valid.
- **R4** Without a picture the display shall be red (no OV5640 found), yellow (no picture for
  1 s) or blue (setup error), and the LED shall keep blinking.
- **R5** Start-up shall print `CAM: start`, `CAM: display ready, <w> x <h>`, then
  `CAM: OV5640 found` or the error, then once `CAM: <n> pictures in <t> ms, display underruns in <m>`.
- **R6** GPIO_AD_26 (red LED and camera power-down) shall be low while the camera runs.
- **R7** Lamps on 50 Hz or 60 Hz mains (`CAMERA_MAINS_HZ`) shall not make the picture flicker.
- **R8** When no picture arrives for 1 s, the program shall restart the camera, and again every 2 s
  until pictures arrive. It shall print `CAM: restart done` or `CAM: restart failed` with the
  camera's register 0x3000, and `CAM: pictures are back`.

## Constraints

- Static allocation only. NXP SDK drivers are allowed for the camera.

## Acceptance criteria

| ID  | Criterion | Verified by |
|-----|-----------|-------------|
| AC1 | Camera found, pictures arrive | HIL: `camera found`, `pictures arrive` |
| AC2 | No assert or fault, boots once | HIL: `no assert/fault`, `boots exactly once` |
| AC3 | Periodic tasks stay on time | HIL: `no overruns` |
| AC4 | Builds with 0 warnings | build |
| AC5 | Picture is live, colours are right | manual: look at the display |
| AC6 | Picture returns by itself after a camera stop | manual: set bit 0 of the camera's register 0x3000 through the probe |
