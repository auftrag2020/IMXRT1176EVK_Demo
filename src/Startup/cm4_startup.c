/* Startup of the Cortex-M4: vector table and FPU. The Cortex-M7 has already loaded this
 * core's code and data (Cm4.c) and set up watchdogs, clocks and pins. */
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

extern uint32_t _cm4_estack;
extern void cm4_main(void);
extern void cm4_SVC_Handler(void);     /* FreeRTOS, see FreeRTOSConfig.h */
extern void cm4_PendSV_Handler(void);
extern void cm4_SysTick_Handler(void);
extern const void *const cm4_vectors[];

/* Faults and unexpected interrupts end here. The M7 keeps running and reports that the
 * blinks stop. No bkpt: without a debugger it would lock up the M4. */
void cm4_Default_Handler(void)
{
    for (;;) {
    }
}

__attribute__((noreturn)) void cm4_Reset_Handler(void)
{
    REG32(0xE000ED08) = (uint32_t)cm4_vectors; /* VTOR: the M4's own address, see Cm4.c */
    REG32(0xE000ED88) |= (0xFu << 20);         /* CPACR: FPU on */
    __asm volatile("dsb\n isb");

    cm4_main();
    for (;;) {
    }
}

/* 16 core vectors + 218 i.MX RT1176 IRQs. */
#define NUM_IRQS 218

__attribute__((section(".cm4_vectors"), used))
const void *const cm4_vectors[16 + NUM_IRQS] = {
    [0]  = &_cm4_estack,
    [1]  = cm4_Reset_Handler,
    [2 ... 6] = cm4_Default_Handler, /* NMI and faults */
    [11] = cm4_SVC_Handler,
    [12] = cm4_Default_Handler,
    [14] = cm4_PendSV_Handler,
    [15] = cm4_SysTick_Handler,
    [16 ... 16 + NUM_IRQS - 1] = cm4_Default_Handler,
};
