#ifndef CM4_H
#define CM4_H

/* Load the Cortex-M4's program from flash into its memory and start the M4. Runs on the
 * Cortex-M7. Call once, after the clocks and pins are set up. Does not wait for the M4. */
void Cm4_Start(void);

#endif /* CM4_H */
