/* Starts the Cortex-M4 of the i.MX RT1176, bare-metal registers.
 * The steps are those of NXP's application note AN13264, chapter 2.1. */
#include "Cm4.h"
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define SRC_SCR           REG32(0x40C04000u) /* reset controller */
#define SRC_SRMR          REG32(0x40C04004u) /* what each reset source resets */
#define SCR_BT_RELEASE_M4 (1u << 0)
#define SRMR_M4_NO_RESET  ((3u << 6) | (3u << 10)) /* M4 lock-up, M4 reset request: 3 = reset nothing */
#define LPSR_GPR0         REG32(0x40C0C000u) /* M4 vector table address, bits 15..3 */
#define LPSR_GPR1         REG32(0x40C0C004u) /* M4 vector table address, bits 31..16 */

/* The M4's 128 KB code memory (ITCM) has two addresses. The M4 runs its code at 0x1FFE0000
 * (linker script), the M7 sees it only at 0x20200000, on the bus. The M4 must also start
 * from the bus address: from its own one it cannot read its first vectors and locks up. */
#define ITCM_ON_BUS 0x20200000u

/* From the linker script: code and data of the M4, and where they are stored in flash. */
extern const uint32_t _cm4_code_load[], _cm4_code_start[], _cm4_code_end[];
extern const uint32_t _cm4_data_load[];
extern uint32_t _cm4_data_start[], _cm4_data_end[], _cm4_bss_start[], _cm4_bss_end[];

void Cm4_Start(void)
{
    volatile uint32_t *itcm = (volatile uint32_t *)ITCM_ON_BUS;
    const uint32_t code_words = (uint32_t)(_cm4_code_end - _cm4_code_start);
    const uint32_t data_words = (uint32_t)(_cm4_data_end - _cm4_data_start);

    for (uint32_t i = 0u; i < code_words; i++) {
        itcm[i] = _cm4_code_load[i];
    }
    for (uint32_t i = 0u; i < data_words; i++) {
        _cm4_data_start[i] = _cm4_data_load[i];
    }
    for (uint32_t *p = _cm4_bss_start; p < _cm4_bss_end; p++) {
        *p = 0u;
    }

    SRC_SRMR |= SRMR_M4_NO_RESET; /* by default a crashed M4 resets the whole chip */
    LPSR_GPR0 = ITCM_ON_BUS & 0xFFF8u;
    LPSR_GPR1 = ITCM_ON_BUS >> 16;
    (void)LPSR_GPR1; /* read back: the write has arrived */
    __asm volatile("dsb"); /* everything is in place before the M4 starts */

    SRC_SCR |= SCR_BT_RELEASE_M4;
}
