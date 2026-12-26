/* Application layer: the work done in each periodic task. Nothing here depends on the core. */
#include "App.h"
#include <stdint.h>
#include <stdio.h>
#include "Led.h"
#include "Os.h"
#include "SystemConfig.h"

#define BLINK_SILENT_S 3u /* report the LED as stopped after this many seconds */

static volatile uint32_t s_blinks; /* written by App_Blink() only */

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

/* Every second: toggle the user LED. */
void App_Blink(void)
{
    const uint32_t now = Os_TimeMs();

    Led_Toggle();
    s_blinks++;
    printf("blink %lu @ %lu ms, LED=%lu\r\n", (unsigned long)s_blinks, (unsigned long)now,
           (unsigned long)Led_Get());
}

/* Watch the blink, which may run on the other core. */
static void check_blink(void)
{
    static uint32_t last, silent_s;
    const uint32_t blinks = s_blinks;

    silent_s = (blinks == last) ? silent_s + 1u : 0u;
    last = blinks;
    if (silent_s >= BLINK_SILENT_S) {
        printf("no blink for %lu s\r\n", (unsigned long)silent_s);
    }
}

/* One line for all periodic tasks: overruns 1ms=0 10ms=0 ... */
static void print_overruns(void)
{
    char line[96] = "";
    int len = 0;

    for (uint32_t i = 0u; i < g_sys_task_count; i++) {
        if (g_sys_tasks[i].period_ms != 0u && len < (int)sizeof line) {
            len += snprintf(&line[len], sizeof line - (size_t)len, " %s=%lu", g_sys_tasks[i].name,
                            (unsigned long)g_os_task_overruns[i]);
        }
    }
    printf("overruns%s\r\n", line);
}

void App_Task1s(void)
{
    check_blink();
    print_overruns();
}
