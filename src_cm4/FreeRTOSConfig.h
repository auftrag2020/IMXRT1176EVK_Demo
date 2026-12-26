/* FreeRTOS configuration for the i.MX RT1176's Cortex-M4, static allocation only.
 * The Cortex-M7 has its own: src/Config/FreeRTOSConfig.h. */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>

/* ---- Clock and tick --------------------------------------------------- */
#define configCPU_CLOCK_HZ                      392727272UL /* 4320/11 MHz, set in Clock.c */
#define configTICK_RATE_HZ                      1000        /* 1 ms tick */
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_TICKLESS_IDLE                 0
#define configTICK_TYPE_WIDTH_IN_BITS           TICK_TYPE_WIDTH_32_BITS

/* ---- Tasks ------------------------------------------------------------ */
#define configMAX_PRIORITIES                    4
#define configMINIMAL_STACK_SIZE                128 /* words */
#define configMAX_TASK_NAME_LEN                 16
#define configIDLE_SHOULD_YIELD                 1

/* ---- Memory: static only, no heap ------------------------------------- */
#define configSUPPORT_STATIC_ALLOCATION         1
#define configSUPPORT_DYNAMIC_ALLOCATION        0
#define configKERNEL_PROVIDED_STATIC_MEMORY     1 /* the kernel holds the idle task's memory */

/* ---- Hooks and debugging ---------------------------------------------- */
#define configUSE_TIMERS                        0
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configENABLE_BACKWARD_COMPATIBILITY     0

/* Stop on a failed kernel assertion; no bkpt, see startup_cm4.c. */
#define configASSERT(x)                                         \
    do {                                                        \
        if ((x) == 0) {                                         \
            __asm volatile("cpsid i");                          \
            for (;;) {                                          \
            }                                                   \
        }                                                       \
    } while (0)

/* ---- Cortex-M interrupt priorities (4 priority bits) --------- */
#define configPRIO_BITS                         4
#define configKERNEL_INTERRUPT_PRIORITY         (15 << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    (5 << (8 - configPRIO_BITS)) /* ISRs at 5..15 may call ...FromISR() */

/* ---- Optional API functions ------------------------------------------- */
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskDelayUntil                 1

/* ---- Map the port's handlers onto the vector table names in startup_cm4.c - */
#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#endif /* FREERTOS_CONFIG_H */
