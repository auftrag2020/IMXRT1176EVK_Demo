/* Startup for the i.MX RT1176 Cortex-M7: vector table, watchdogs off, MPU,
 * caches, .data/.bss init, FPU enable. */
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))
#define REG16(addr) (*(volatile uint16_t *)(addr))

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
extern uint32_t _shared_load, _shared_data_start, _shared_data_end, _shared_bss_start, _shared_bss_end;
extern void cm7_main(void);

void cm7_Reset_Handler(void);
void cm7_Default_Handler(void);
void cm7_HardFault_Handler(void);
void cm7_NMI_Handler(void)        __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_MemManage_Handler(void)  __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_BusFault_Handler(void)   __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_UsageFault_Handler(void) __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_SVC_Handler(void)        __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_DebugMon_Handler(void)   __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_PendSV_Handler(void)     __attribute__((weak, alias("cm7_Default_Handler")));
void cm7_SysTick_Handler(void)    __attribute__((weak, alias("cm7_Default_Handler")));
void eLCDIF_IRQHandler(void)  __attribute__((weak, alias("cm7_Default_Handler")));
void LCDIFv2_IRQHandler(void) __attribute__((weak, alias("cm7_Default_Handler")));
void CSI_IRQHandler(void)     __attribute__((weak, alias("cm7_Default_Handler")));

/* 16 core vectors + 218 i.MX RT1176 IRQs. Unused IRQs go to cm7_Default_Handler. */
#define NUM_IRQS 218

__attribute__((section(".isr_vector"), used))
const void *const cm7_vectors[16 + NUM_IRQS] = {
    [0]  = &_estack,
    [1]  = cm7_Reset_Handler,
    [2]  = cm7_NMI_Handler,
    [3]  = cm7_HardFault_Handler,
    [4]  = cm7_MemManage_Handler,
    [5]  = cm7_BusFault_Handler,
    [6]  = cm7_UsageFault_Handler,
    [11] = cm7_SVC_Handler,
    [12] = cm7_DebugMon_Handler,
    [14] = cm7_PendSV_Handler,
    [15] = cm7_SysTick_Handler,
    [16 ... 16 + 53] = cm7_Default_Handler,
    [16 + 54] = eLCDIF_IRQHandler,  /* display, whichever controller is used */
    [16 + 55] = LCDIFv2_IRQHandler,
    [16 + 56] = CSI_IRQHandler,     /* camera */
    [16 + 57 ... 16 + NUM_IRQS - 1] = cm7_Default_Handler,
};

/* r points to the CS, CNT and TOVAL registers of an RTWDOG. */
__attribute__((noinline)) static void rtwdog_off(volatile uint32_t *r)
{
    if (r[0] & (1u << 13)) {                  /* CS.CMD32EN */
        r[1] = 0xD928C520u;                   /* CNT: unlock */
    } else {
        r[1] = 0xC520u;
        r[1] = 0xD928u;
    }
    r[2] = 0xFFFFu;                           /* TOVAL */
    r[0] = (r[0] & ~(1u << 7)) | (1u << 5);   /* CS: EN off, UPDATE on */
}

/* WDOG1/2 and RTWDOG3/4: nobody feeds them, so switch them off.
 * An RTWDOG accepts the new settings only within 255 bus clocks after the
 * unlock, less time than a few instruction fetches from the flash may take.
 * So the instruction cache must be on, and rtwdog_off() first runs on dummy
 * registers in RAM, once per unlock variant, to get all of it into the cache. */
static void watchdogs_off(void)
{
    static const uint32_t wdog[] = { 0x40030000u, 0x40034000u };
    volatile uint32_t dummy32[3] = { 1u << 13 };
    volatile uint32_t dummy16[3] = { 0u };

    for (uint32_t i = 0; i < 2u; i++) {
        if (REG16(wdog[i]) & (1u << 2)) {               /* WCR.WDE */
            REG16(wdog[i]) &= (uint16_t)~(1u << 2);
        }
    }
    rtwdog_off(dummy32);
    rtwdog_off(dummy16);
    rtwdog_off(&REG32(0x40038000u));
    rtwdog_off(&REG32(0x40C10000u));
}

/* Forbid everything, then open what is used. Besides catching wild pointers this
 * stops the M7 from speculatively reading external memory that is not there. */
static void mpu_init(void)
{
#define MPU_REGION(n, base, attr, size_log2)                                      \
    do {                                                                          \
        REG32(0xE000ED98) = (n);                                                  \
        REG32(0xE000ED9C) = (base);                                               \
        REG32(0xE000EDA0) = (attr) | (((uint32_t)(size_log2) - 1u) << 1) | 1u;     \
    } while (0)
#define XN     (1u << 28) /* no execution */
#define AP_RW  (3u << 24)
#define AP_RO  (6u << 24)
#define DEVICE (1u << 16)
#define NORMAL_NOCACHE (1u << 19)
#define NORMAL_WT      (1u << 17)

    __asm volatile("dmb");
    REG32(0xE000ED94) = 0u;                                        /* MPU off */
    MPU_REGION(0u, 0x00000000u, XN, 32u);                          /* no access */
    MPU_REGION(1u, 0x20000000u, XN | AP_RW | NORMAL_NOCACHE, 18u); /* DTCM 256 KB */
    MPU_REGION(2u, 0x30000000u, AP_RO | NORMAL_WT, 24u);           /* flash 16 MB */
    MPU_REGION(3u, 0x40000000u, XN | AP_RW | DEVICE, 24u);         /* peripherals */
    MPU_REGION(4u, 0x80000000u, XN | AP_RW | NORMAL_NOCACHE, 26u); /* SDRAM 64 MB */
    /* The M4's memory, and the RAM that both cores use. Not cached, so that both see the same. */
    MPU_REGION(5u, 0x20200000u, XN | AP_RW | NORMAL_NOCACHE, 20u); /* 1 MB */
    for (uint32_t n = 6u; n < 16u; n++) {                          /* unused */
        REG32(0xE000ED98) = n;
        REG32(0xE000EDA0) = 0u;
    }
    REG32(0xE000ED94) = 7u; /* on, also in fault handlers */
    __asm volatile("dsb\n isb");
}

static void icache_on(void)
{
    if (REG32(0xE000ED14) & (1u << 17)) { /* CCR.IC: the boot ROM may have done it */
        return;
    }
    __asm volatile("dsb\n isb");
    REG32(0xE000EF50) = 0u;               /* ICIALLU: invalidate all */
    __asm volatile("dsb\n isb");
    REG32(0xE000ED14) |= (1u << 17);
    __asm volatile("dsb\n isb");
}

/* Data cache. By the MPU regions above it covers the flash only (constants, and the
 * addresses the compiler stores between the code); DTCM, SDRAM (frame buffers) and
 * peripherals bypass it. Without it such reads are so slow that the 1 ms task can use
 * all the CPU time, and slower tasks never run. */
static void dcache_on(void)
{
    if (REG32(0xE000ED14) & (1u << 16)) { /* CCR.DC: already on */
        return;
    }
    REG32(0xE000ED84) = 0u;               /* CSSELR: L1 data cache */
    __asm volatile("dsb");
    for (uint32_t set = 0; set < 256u; set++) { /* 32 KB: 256 sets, 4 ways, 32-byte lines */
        for (uint32_t way = 0; way < 4u; way++) {
            REG32(0xE000EF60) = (way << 30) | (set << 5); /* DCISW: invalidate */
        }
    }
    __asm volatile("dsb");
    REG32(0xE000ED14) |= (1u << 16);
    __asm volatile("dsb\n isb");
}

__attribute__((used, noreturn)) static void cm7_start_c(void)
{
    REG32(0xE000E010) = 0u;           /* SysTick off: the boot ROM may have used it */
    REG32(0xE000ED88) |= (0xFu << 20); /* CPACR: FPU on */
    __asm volatile("dsb\n isb");

    icache_on(); /* before watchdogs_off(), which needs it */
    watchdogs_off();
    mpu_init();
    dcache_on(); /* after mpu_init(), which sets what is cached */

    uint32_t *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata;)
        *dst++ = *src++;
    for (uint32_t *dst = &_sbss; dst < &_ebss;)
        *dst++ = 0;

    /* The variables of code that may run on either core. */
    src = &_shared_load;
    for (uint32_t *dst = &_shared_data_start; dst < &_shared_data_end;)
        *dst++ = *src++;
    for (uint32_t *dst = &_shared_bss_start; dst < &_shared_bss_end;)
        *dst++ = 0;

    cm7_main();
    for (;;) {
    }
}

/* The boot ROM jumps here with its own stack and vector table still active.
 * Interrupts stay masked until the FreeRTOS scheduler starts. */
__attribute__((naked, noreturn)) void cm7_Reset_Handler(void)
{
    __asm volatile(
        "cpsid i            \n"
        "ldr r0, =cm7_vectors \n"
        "ldr r1, =0xE000ED08\n" /* SCB->VTOR */
        "str r0, [r1]       \n"
        "ldr r0, [r0]       \n"
        "msr msp, r0        \n"
        "dsb                \n"
        "isb                \n"
        "b cm7_start_c          \n");
}

void cm7_HardFault_Handler(void)
{
    __asm volatile("bkpt #0");
    for (;;) {
    }
}

void cm7_Default_Handler(void)
{
    for (;;) {
    }
}
