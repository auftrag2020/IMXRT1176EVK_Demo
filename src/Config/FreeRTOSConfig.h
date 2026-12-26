/* FreeRTOS configuration of both cores of the i.MX RT1176, static allocation only.
 * The kernel is built twice, with CORE_CM7 or CORE_CM4 defined (CMakeLists.txt). Its
 * names get the prefix cm7_ or cm4_, see os_core_names.h. */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>
#include "os_core_names.h"

/* ---- What differs between the cores ------------------------------------ */
#if defined(CORE_CM7)
#define OS_THIS_CORE          CM7
#define configCPU_CLOCK_HZ    996000000UL /* set in Clock.c */
#define configUSE_TICK_HOOK   1           /* prints the M4's text, os_hooks.c */
/* Halt in the debugger. Without one a bkpt would reset the chip, so skip it (DHCSR.C_DEBUGEN). */
#define OS_BREAK()                                                \
    do {                                                          \
        if ((*(volatile uint32_t *)0xE000EDF0u & 1u) != 0u) {     \
            __asm volatile("bkpt #0");                            \
        }                                                         \
    } while (0)
#else
#define OS_THIS_CORE          CM4
#define configCPU_CLOCK_HZ    392727272UL /* 4320/11 MHz, set in Clock.c */
#define configUSE_TICK_HOOK   0
#define OS_BREAK()            /* no bkpt: without a debugger it locks up the M4 */
#endif

/* ---- Tick --------------------------------------------------------------- */
#define configTICK_RATE_HZ                      1000       /* 1 ms tick */
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_TICKLESS_IDLE                 0
#define configTICK_TYPE_WIDTH_IN_BITS           TICK_TYPE_WIDTH_32_BITS

/* ---- Tasks ------------------------------------------------------------ */
#define configMAX_PRIORITIES                    8
#define configMINIMAL_STACK_SIZE                128 /* words */
#define configMAX_TASK_NAME_LEN                 16
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_TASK_NOTIFICATIONS            1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   1

/* ---- Memory: static only, no heap ------------------------------------- */
#define configSUPPORT_STATIC_ALLOCATION         1
#define configSUPPORT_DYNAMIC_ALLOCATION        0
#define configKERNEL_PROVIDED_STATIC_MEMORY     1 /* the kernel holds the idle and timer tasks' memory */
#define configTOTAL_HEAP_SIZE                   0
#define configAPPLICATION_ALLOCATED_HEAP        0

/* ---- Kernel objects --------------------------------------------------- */
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configUSE_QUEUE_SETS                    1
#define configQUEUE_REGISTRY_SIZE               8
#define configUSE_EVENT_GROUPS                  1
#define configUSE_STREAM_BUFFERS                1
#define configUSE_CO_ROUTINES                   0
#define configMAX_CO_ROUTINE_PRIORITIES         1

/* ---- Software timers -------------------------------------------------- */
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               (configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            256 /* words */

/* ---- Hooks and debugging ---------------------------------------------- */
#define configUSE_IDLE_HOOK                     0
#define configUSE_MALLOC_FAILED_HOOK            0
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configRECORD_STACK_HIGH_ADDRESS         1
#define configUSE_TRACE_FACILITY                1
#define configUSE_STATS_FORMATTING_FUNCTIONS    0
#define configGENERATE_RUN_TIME_STATS           0
#define configENABLE_BACKWARD_COMPATIBILITY     0

/* Stop this core. */
#define OS_STOP()                       \
    do {                                \
        __asm volatile("cpsid i");      \
        OS_BREAK();                     \
        for (;;) {                      \
        }                               \
    } while (0)

#define configASSERT(x) \
    do {                \
        if ((x) == 0) { \
            OS_STOP();  \
        }               \
    } while (0)

/* ---- Cortex-M interrupt priorities (4 priority bits) --------- */
#define configPRIO_BITS                         4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5 /* ISRs at 5..15 may call ...FromISR() */
#define configKERNEL_INTERRUPT_PRIORITY \
    (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/* ---- Optional API functions ------------------------------------------- */
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_xTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetIdleTaskHandle          1
#define INCLUDE_eTaskGetState                   1
#define INCLUDE_xTimerPendFunctionCall          1
#define INCLUDE_xTaskAbortDelay                 1
#define INCLUDE_xTaskGetHandle                  1
#define INCLUDE_xTaskResumeFromISR              1

/* ---- The port's handlers, as named in the vector tables (cm7_startup.c, cm4_startup.c) */
#define vPortSVCHandler     OS_NAME(SVC_Handler)
#define xPortPendSVHandler  OS_NAME(PendSV_Handler)
#define xPortSysTickHandler OS_NAME(SysTick_Handler)

#endif /* FREERTOS_CONFIG_H */
