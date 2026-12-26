/* Start of the program on the Cortex-M4. The Cortex-M7 has already set up clocks, pins and
 * memory, and starts this core (Cm4.c). */
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "os_tasks.h"

#define SCB_CPUID (*(volatile uint32_t *)0xE000ED00u)

void cm4_main(void)
{
    printf("CM4: running, CPUID %08lX\r\n", (unsigned long)SCB_CPUID);

    cm4_Os_CreateTasks();
    cm4_vTaskStartScheduler(); /* starts this core's SysTick, never returns */
}
