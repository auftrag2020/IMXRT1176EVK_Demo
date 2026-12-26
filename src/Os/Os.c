/* OS services for code that may run on either core. */
#include "Os.h"

#define SCB_CPUID    (*(volatile uint32_t *)0xE000ED00u) /* each core reads its own */
#define PARTNO(id)   (((id) >> 4) & 0xFFFu)
#define PARTNO_CM4   0xC24u

/* The two FreeRTOS copies (os_core_names.h). FreeRTOS.h always means one of them, so it
 * can't be included here. TickType_t is uint32_t, and one tick is 1 ms on both cores. */
extern uint32_t cm7_xTaskGetTickCount(void);
extern uint32_t cm4_xTaskGetTickCount(void);
extern void cm7_vTaskDelay(uint32_t ticks);
extern void cm4_vTaskDelay(uint32_t ticks);

volatile uint32_t g_os_task_overruns[SYS_MAX_TASKS];

CoreId Os_Core(void)
{
    return PARTNO(SCB_CPUID) == PARTNO_CM4 ? CM4 : CM7;
}

uint32_t Os_TimeMs(void)
{
    return Os_Core() == CM4 ? cm4_xTaskGetTickCount() : cm7_xTaskGetTickCount();
}

void Os_DelayMs(uint32_t ms)
{
    if (Os_Core() == CM4) {
        cm4_vTaskDelay(ms);
    } else {
        cm7_vTaskDelay(ms);
    }
}
