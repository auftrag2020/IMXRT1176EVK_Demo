/* Application layer: the work done in each periodic task. */
#include <stdint.h>
#include <stdio.h>
#include "App.h"
#include "Cm4.h"
#include "FreeRTOS.h"
#include "task.h"
#include "Led.h"
#include "os_tasks.h"

#define CM4_SILENT_S 3u /* report the M4 as stopped after this many seconds without a blink */

static volatile TickType_t s_last_blink; /* when the M4's last blink was seen */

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

/* The Cortex-M4 toggles the user LED every second (src_cm4/main_cm4.c). Print each
 * toggle here, because only the M7 has the RTT output. */
void App_Task100ms(void)
{
    static uint32_t cpuid, blinks;
    const Cm4Shared m4 = Cm4_Read();

    if (m4.cpuid != cpuid) {
        cpuid = m4.cpuid;
        printf("CM4: running, CPUID %08lX\r\n", (unsigned long)cpuid);
    }
    if (m4.blinks != blinks) {
        blinks = m4.blinks;
        s_last_blink = xTaskGetTickCount();
        printf("blink %lu @ %lu ms, LED=%lu\r\n", (unsigned long)blinks,
               (unsigned long)m4.time_ms, (unsigned long)m4.led);
    }
}

void App_Task1s(void)
{
    const uint32_t silent_s = (xTaskGetTickCount() - s_last_blink) / configTICK_RATE_HZ;

    if (silent_s >= CM4_SILENT_S) {
        printf("CM4: no blink for %lu s\r\n", (unsigned long)silent_s);
    }
    printf("overruns 1ms=%lu 10ms=%lu 100ms=%lu 1s=%lu\r\n",
           (unsigned long)g_os_task_overruns[OS_TASK_1MS],
           (unsigned long)g_os_task_overruns[OS_TASK_10MS],
           (unsigned long)g_os_task_overruns[OS_TASK_100MS],
           (unsigned long)g_os_task_overruns[OS_TASK_1S]);
}
