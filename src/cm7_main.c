/* i.MX RT1176 EVK, start of the program on the Cortex-M7. The chip has two cores, each with
 * its own FreeRTOS. This core boots first, sets up the chip and starts the Cortex-M4
 * (cm4_main.c). Which core runs which task is decided in SystemConfig.c. */
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "App.h"
#include "Clock.h"
#include "Cm4.h"
#include "os_tasks.h"
#include "rtt.h"

void cm7_main(void)
{
    Clock_Init(); /* for both cores */
    rtt_init();
    App_Init();
    printf("\r\ni.MX RT1176 FreeRTOS " tskKERNEL_VERSION_NUMBER " up (CM7, 996 MHz)\r\n");

    cm7_Os_CreateTasks();
    Cm4_Start(); /* from here on both cores run */
    cm7_vTaskStartScheduler(); /* starts this core's SysTick, never returns */
}
