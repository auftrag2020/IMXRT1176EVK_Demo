/* FreeRTOS hooks. Built once for each core (os_core_names.h). */
#include "FreeRTOS.h"
#include "task.h"
#include "rtt.h"

/* A task overflowed its stack: stop here so the debugger shows which one. */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    OS_STOP();
}

#if defined(CORE_CM7)
#include <assert.h>
#include <stdio.h>

/* Every 1 ms, from the tick interrupt: print what the M4 has written. */
void vApplicationTickHook(void)
{
    cm7_rtt_print_cm4();
}

/* A failed assert() in the NXP drivers. Replaces newlib's version, which needs a heap. */
void __assert_func(const char *file, int line, const char *func, const char *expr)
{
    printf("ASSERT %s:%d %s: %s\r\n", file, line, func ? func : "?", expr);
    OS_STOP();
}
#endif
