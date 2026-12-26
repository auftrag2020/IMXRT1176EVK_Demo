# NXP SDK files

Copied from `example/evkmimxrt1170_emwin_gui_demo_cm7` (BSD-3-Clause), only what the display,
touch and clock setup needs. Do not edit them, so that they can be compared with the example.
Two exceptions:

- `board/display_support.h` includes `DisplayConfig.h`, where the panel is chosen.
- `board/fsl_debug_console.h` is ours: it sends NXP's `PRINTF` to our RTT output.

`CMSIS/`, `device/` and `drivers/` hold further parts of the SDK they depend on.
They are built without our `-Wall -Wextra`.
