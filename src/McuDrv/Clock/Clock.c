/* Clock driver for i.MX RT1176: runs NXP's clock setup for the EVK. */
#include "Clock.h"
#include "clock_config.h"

void Clock_Init(void)
{
    BOARD_BootClockRUN();
}
