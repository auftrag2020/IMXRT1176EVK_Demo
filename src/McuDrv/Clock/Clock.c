/* Clock driver for i.MX RT1176, bare-metal registers. */
#include "Clock.h"
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define OSC_24M_CTRL        REG32(0x40C84020u) /* ANADIG_OSC */
#define OSC_24M_BYPASS_EN   (1u << 1)
#define OSC_24M_EN          (1u << 4)
#define OSC_24M_STABLE      (1u << 30)

#define CCM_ROOT_M7_CONTROL REG32(0x40CC0000u) /* div[7:0] = divider - 1, mux[10:8] */
#define M7_MUX_OSC_24M      (1u << 8)

void Clock_Init(void)
{
    OSC_24M_CTRL = (OSC_24M_CTRL & ~OSC_24M_BYPASS_EN) | OSC_24M_EN;
    while (!(OSC_24M_CTRL & OSC_24M_STABLE)) {
    }
    CCM_ROOT_M7_CONTROL = M7_MUX_OSC_24M; /* divide by 1 */
    (void)CCM_ROOT_M7_CONTROL;
    __asm volatile("dsb\n isb");
}
