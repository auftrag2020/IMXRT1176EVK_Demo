/* Print from either core over the one RTT channel, see rtt.h. */
#include "rtt.h"
#include <stdint.h>
#include "Os.h"

#define CM4_TEXT_SIZE 512u

/* Text on its way from the M4 to the M7, in the shared memory. Each index has one writer. */
static char s_cm4_text[CM4_TEXT_SIZE];
static volatile uint32_t s_cm4_wr; /* written by the M4 */
static volatile uint32_t s_cm4_rd; /* written by the M7 */

void rtt_write(const char *data, size_t len)
{
    if (Os_Core() == CM4) {
        cm4_rtt_write(data, len);
    } else {
        cm7_rtt_write(data, len);
    }
}

/* Safe to call from any M4 task or ISR. Text that does not fit is dropped as a whole. */
void cm4_rtt_write(const char *data, size_t len)
{
    uint32_t primask;
    __asm volatile("mrs %0, primask\n cpsid i" : "=r"(primask) :: "memory");

    uint32_t wr = s_cm4_wr;
    const uint32_t used = (wr - s_cm4_rd) % CM4_TEXT_SIZE;
    if (len < CM4_TEXT_SIZE - used) {
        while (len--) {
            s_cm4_text[wr] = *data++;
            wr = (wr + 1u) % CM4_TEXT_SIZE;
        }
        __asm volatile("dmb" ::: "memory"); /* the text is there before the M7 sees the new index */
        s_cm4_wr = wr;
    }

    __asm volatile("msr primask, %0" :: "r"(primask) : "memory");
}

void cm7_rtt_print_cm4(void)
{
    const uint32_t wr = s_cm4_wr % CM4_TEXT_SIZE;
    uint32_t rd = s_cm4_rd;

    if (rd == wr) {
        return;
    }
    __asm volatile("dmb" ::: "memory");
    if (rd > wr) {
        cm7_rtt_write(&s_cm4_text[rd], CM4_TEXT_SIZE - rd);
        rd = 0u;
    }
    cm7_rtt_write(&s_cm4_text[rd], wr - rd);
    __asm volatile("dmb" ::: "memory"); /* read everything before the M4 may overwrite it */
    s_cm4_rd = wr;
}
