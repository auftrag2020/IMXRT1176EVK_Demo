/* Starts the Cortex-M4 of the i.MX RT1176, bare-metal registers.
 * The steps are those of NXP's application note AN13264, chapter 2.1. */
#include "Cm4.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define SRC_SCR           REG32(0x40C04000u) /* reset controller */
#define SRC_SRMR          REG32(0x40C04004u) /* what each reset source resets */
#define SCR_BT_RELEASE_M4 (1u << 0)
#define SRMR_M4_NO_RESET  ((3u << 6) | (3u << 10)) /* M4 lock-up, M4 reset request: 3 = reset nothing */
#define LPSR_GPR0         REG32(0x40C0C000u) /* M4 vector table address, bits 15..3 */
#define LPSR_GPR1         REG32(0x40C0C004u) /* M4 vector table address, bits 31..16 */

/* The M4's 128 KB code memory (ITCM) as seen on the bus. The M4 program is linked to
 * 0x1FFE0000, the M4's own fast address of the same memory. But the M4 cannot read its
 * first vectors there: with that start address it locks up right after the release. */
#define ITCM_ON_BUS 0x20200000u

/* The M4 program, part of this image (cm4_image.S). */
extern const uint32_t g_cm4_image[], g_cm4_image_end[];

void Cm4_Start(void)
{
    volatile uint32_t *itcm = (volatile uint32_t *)ITCM_ON_BUS;
    volatile uint32_t *shared = (volatile uint32_t *)CM4_SHARED_ADDR_ON_M7;

    for (const uint32_t *src = g_cm4_image; src < g_cm4_image_end;) {
        *itcm++ = *src++;
    }
    for (uint32_t i = 0; i < sizeof(Cm4Shared) / 4u; i++) {
        shared[i] = 0u;
    }

    SRC_SRMR |= SRMR_M4_NO_RESET; /* by default a crashed M4 resets the whole chip */
    LPSR_GPR0 = ITCM_ON_BUS & 0xFFF8u;
    LPSR_GPR1 = ITCM_ON_BUS >> 16;
    (void)LPSR_GPR1; /* read back: the write has arrived */
    __asm volatile("dsb"); /* everything is in place before the M4 starts */

    SRC_SCR |= SCR_BT_RELEASE_M4;
}

Cm4Shared Cm4_Read(void)
{
    const volatile Cm4Shared *shared = (const volatile Cm4Shared *)CM4_SHARED_ADDR_ON_M7;
    Cm4Shared s;

    s.blinks = shared->blinks; /* first: the M4 writes it last */
    __asm volatile("dmb");
    s.cpuid = shared->cpuid;
    s.time_ms = shared->time_ms;
    s.led = shared->led;
    return s;
}
