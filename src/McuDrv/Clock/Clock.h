#ifndef CLOCK_H
#define CLOCK_H

/* Run the Cortex-M7 from the board's 24 MHz crystal (configCPU_CLOCK_HZ).
 * No PLL: the core voltage can stay as the boot ROM left it. */
void Clock_Init(void);

#endif /* CLOCK_H */
