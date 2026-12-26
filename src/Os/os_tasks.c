/* Runs the tasks of SystemConfig.c. Built once for each core, like the FreeRTOS kernel:
 * all names here get the prefix cm7_ or cm4_ (os_core_names.h). Static memory only. */
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "os_tasks.h"
#include "Os.h"
#include "SystemConfig.h"

#define STACK_POOL_WORDS 4096u /* for all tasks of this core together */

static StaticTask_t s_tcb[SYS_MAX_TASKS];
static StackType_t s_stack_pool[STACK_POOL_WORDS] __attribute__((aligned(8)));

static void TaskRunner(void *arg)
{
    const uint32_t id = (uint32_t)(uintptr_t)arg;
    const SysTask *task = &g_sys_tasks[id];
    const TickType_t period = pdMS_TO_TICKS(task->period_ms);

    if (task->init != NULL) {
        task->init();
    }
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        task->run();
        /* pdFALSE: the next start time had already passed, so no wait. */
        if (period != 0u && xTaskDelayUntil(&last_wake, period) == pdFALSE) {
            g_os_task_overruns[id]++;
        }
    }
}

void Os_CreateTasks(void)
{
    uint32_t pool_used = 0u;
    uint32_t uses[CORE_COUNT] = { 0u };

    for (uint32_t i = 0u; i < g_sys_task_count; i++) {
        const SysTask *task = &g_sys_tasks[i];

        uses[task->core] |= task->uses;
        if (task->core != OS_THIS_CORE) {
            continue;
        }
        configASSERT(pool_used + task->stack_words <= STACK_POOL_WORDS);
        TaskHandle_t h = xTaskCreateStatic(TaskRunner, task->name, task->stack_words,
                                           (void *)(uintptr_t)i, tskIDLE_PRIORITY + task->priority,
                                           &s_stack_pool[pool_used], &s_tcb[i]);
        configASSERT(h != NULL);
        pool_used += task->stack_words;
    }
    if ((uses[CM7] & uses[CM4]) != 0u || (uses[CM4] & USES_ONLY_ON_CM7) != 0u) {
        printf("ASSERT SystemConfig.c: peripheral used on both cores, or on the wrong one\r\n");
        OS_STOP();
    }
}
