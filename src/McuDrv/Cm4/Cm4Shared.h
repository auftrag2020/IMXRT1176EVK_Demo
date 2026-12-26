#ifndef CM4_SHARED_H
#define CM4_SHARED_H

#include <stdint.h>

/* The memory both cores use to talk to each other, included by both programs.
 * It is the first 1 KB of the Cortex-M4's data memory (DTCM). The two cores see
 * the same memory at different addresses. Never cached on either side.
 * One writer only: the M4 writes, the M7 reads (and clears it before the M4 starts). */
#define CM4_SHARED_ADDR_ON_M4 0x20000000u
#define CM4_SHARED_ADDR_ON_M7 0x20220000u

typedef struct {
    uint32_t cpuid;   /* the M4's own CPUID register, 0 = the M4 has not started */
    uint32_t time_ms; /* M4 FreeRTOS time of the last blink */
    uint32_t led;     /* LED after that blink: 1 = on, 0 = off */
    uint32_t blinks;  /* LED toggles so far; written last, so a new value means that
                       * the other fields are up to date */
} Cm4Shared;

#endif /* CM4_SHARED_H */
