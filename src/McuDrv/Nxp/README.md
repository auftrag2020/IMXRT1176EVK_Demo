# NXP SDK files

Copied from `example/evkmimxrt1170_emwin_gui_demo_cm7` (BSD-3-Clause), only what the display,
touch, camera and clock setup needs. The camera files are not in that example: `camera/`,
`drivers/fsl_csi.*`, `fsl_mipi_csi2rx.*` and `fsl_soc_mipi_csi2rx.*` come from
github.com/nxp-mcuxpresso/legacy-mcux-sdk, tag MCUX_2.14.0 (same licence and SDK generation). Do not edit them, so that they can be compared with the example.
Two exceptions:

- `board/display_support.h` includes `DisplayConfig.h`, where the panel is chosen.
- `board/fsl_debug_console.h` is ours: it sends NXP's `PRINTF` to our RTT output.

`CMSIS/`, `device/` and `drivers/` hold further parts of the SDK they depend on.
They are built without our `-Wall -Wextra`.
