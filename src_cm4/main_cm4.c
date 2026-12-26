/* The program of the i.MX RT1176's second core, the Cortex-M4. It runs its own
 * FreeRTOS, separate from the one on the Cortex-M7, with one task: blink the user LED.
 * The M7 has already set up the clocks and the LED pin, and starts this core (Cm4.c). */
#include "FreeRTOS.h"
#include "task.h"
#include "Cm4Shared.h"
#include "Led.h"

#define BLINK_PERIOD_MS   1000u
#define BLINK_STACK_WORDS 256u
#define BLINK_PRIORITY    (tskIDLE_PRIORITY + 1)

#define SCB_CPUID (*(volatile uint32_t *)0xE000ED00u)

static volatile Cm4Shared *const s_shared = (volatile Cm4Shared *)CM4_SHARED_ADDR_ON_M4;

static StaticTask_t s_blink_tcb;
static StackType_t s_blink_stack[BLINK_STACK_WORDS];

/* Toggles the LED and reports each toggle to the M7, which prints it. */
static void BlinkTask(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        Led_Toggle();
        s_shared->time_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        s_shared->led = Led_Get();
        __asm volatile("dmb");
        s_shared->blinks++; /* last: tells the M7 that the values are complete */
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(BLINK_PERIOD_MS));
    }
}

/* A task overflowed its stack: stop. The M7 sees that the blinks stop. */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}

int main(void)
{
    s_shared->cpuid = SCB_CPUID;
    xTaskCreateStatic(BlinkTask, "Blink", BLINK_STACK_WORDS, NULL, BLINK_PRIORITY,
                      s_blink_stack, &s_blink_tcb);
    vTaskStartScheduler(); /* starts the M4's own SysTick, never returns */

    for (;;) {
    }
}
