/* Startup for the i.MX RT1176 Cortex-M4: vector table, FPU, .data/.bss init.
 * The M7 loads this program into the M4's memory and then releases the M4, which reads
 * its stack pointer and Reset_Handler from the vector table. Watchdogs, clocks and pins
 * are set up by the M7. */
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
extern int main(void);
extern const void *const g_vectors[];

/* Faults and unexpected interrupts end here. The M7 keeps running and reports that the
 * blinks stop. No bkpt: without a debugger it would lock up the M4. */
void Default_Handler(void)
{
    for (;;) {
    }
}

void SVC_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

__attribute__((noreturn)) void Reset_Handler(void)
{
    REG32(0xE000ED08) = (uint32_t)g_vectors; /* VTOR: the fast address, see Cm4.c */
    REG32(0xE000ED88) |= (0xFu << 20); /* CPACR: FPU on */
    __asm volatile("dsb\n isb");

    uint32_t *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata;)
        *dst++ = *src++;
    for (uint32_t *dst = &_sbss; dst < &_ebss;)
        *dst++ = 0;

    main();
    for (;;) {
    }
}

/* 16 core vectors + 218 i.MX RT1176 IRQs. */
#define NUM_IRQS 218

__attribute__((section(".isr_vector"), used))
const void *const g_vectors[16 + NUM_IRQS] = {
    [0]  = &_estack,
    [1]  = Reset_Handler,
    [2 ... 6] = Default_Handler,    /* NMI and faults */
    [11] = SVC_Handler,
    [12] = Default_Handler,
    [14] = PendSV_Handler,
    [15] = SysTick_Handler,
    [16 ... 16 + NUM_IRQS - 1] = Default_Handler,
};
