#ifndef CM4_H
#define CM4_H

#include "Cm4Shared.h"

/* Starts the chip's second core, the Cortex-M4, and reads what it reports.
 * Runs on the Cortex-M7. The M4's own program is in src_cm4/. */

/* Copy the M4 program from flash into the M4's memory and let the M4 run it.
 * Call once, after Clock_Init() and after the pins the M4 uses are set up.
 * Does not wait for the M4. */
void Cm4_Start(void);

/* What the M4 last wrote to the shared memory. */
Cm4Shared Cm4_Read(void);

#endif /* CM4_H */
