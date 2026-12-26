#ifndef CLOCK_H
#define CLOCK_H

/* Core voltage, PLLs and all clock roots as in NXP's EVK demos: Cortex-M7 at
 * 996 MHz (configCPU_CLOCK_HZ), SDRAM at 198 MHz. */
void Clock_Init(void);

#endif /* CLOCK_H */
