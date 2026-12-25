/* Application layer: the work done in each periodic task. */
#include <stdint.h>
#include <stdio.h>
#include "App.h"
#include "FreeRTOS.h"
#include "task.h"
#include "Led.h"
#include "os_tasks.h"

volatile uint32_t g_blinks; /* LED toggles, readable with the debugger */

void App_Init(void)
{
    Led_Init();
}

void App_Task1ms(void)
{
}

void App_Task10ms(void)
{
}

void App_Task100ms(void)
{
}

/* The user LED toggles every second, with a heartbeat over RTT. */
void App_Task1s(void)
{
    Led_Toggle();
    g_blinks++;
    printf("blink %lu @ %lu ms, LED=%lu\r\n", (unsigned long)g_blinks,
           (unsigned long)(xTaskGetTickCount() * portTICK_PERIOD_MS), (unsigned long)Led_Get());
    printf("overruns 1ms=%lu 10ms=%lu 100ms=%lu 1s=%lu\r\n",
           (unsigned long)g_os_task_overruns[OS_TASK_1MS],
           (unsigned long)g_os_task_overruns[OS_TASK_10MS],
           (unsigned long)g_os_task_overruns[OS_TASK_100MS],
           (unsigned long)g_os_task_overruns[OS_TASK_1S]);
}
