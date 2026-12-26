/* Clock driver for i.MX RT1176: runs NXP's clock setup for the EVK, for both cores. */
#include "Clock.h"
#include "clock_config.h"
#include "fsl_clock.h"

void Clock_Init(void)
{
    BOARD_BootClockRUN();

    /* NXP's code sets the M4's clock only when it runs on the M4 itself. Same setting
     * here, 4320/11 = 392.7 MHz, before the M4 is started. */
    const clock_root_config_t m4 = { .mux = kCLOCK_M4_ClockRoot_MuxSysPll3Pfd3, .div = 1 };
    CLOCK_SetRootClock(kCLOCK_Root_M4, &m4);
}
