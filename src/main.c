/* i.MX RT1176 EVK, Cortex-M7, on FreeRTOS (static allocation only), bare-metal
 * registers; camera and display use NXP drivers, the GUI emWin. Four periodic tasks (1 ms, 10 ms, 100 ms, 1 s, see
 * os_tasks.c) call the App_TaskXxx() functions in App.c; the 1 s task toggles
 * the user LED and prints a heartbeat over RTT.
 * A task with a lower priority runs the display (CameraView.c or GuiDemo.c). */
#include "FreeRTOS.h"
#include "task.h"
#include "rtt.h"
#include "App.h"
#include "Clock.h"
#include "os_tasks.h"

int main(void)
{
    Clock_Init();
    rtt_init();
    App_Init();
    rtt_puts("\r\ni.MX RT1176 FreeRTOS " tskKERNEL_VERSION_NUMBER " up (CM7, 996 MHz)\r\n");

    Os_CreateTasks();
    vTaskStartScheduler(); /* starts SysTick, never returns */

    for (;;) {
    }
}
