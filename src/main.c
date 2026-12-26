/* i.MX RT1176 EVK, Cortex-M7, on FreeRTOS (static allocation only), bare-metal
 * registers; camera and display use NXP drivers, the GUI emWin. Four periodic tasks (1 ms, 10 ms, 100 ms, 1 s, see
 * os_tasks.c) call the App_TaskXxx() functions in App.c; the 100 ms
 * task prints a heartbeat over RTT for each blink of the user LED. The LED itself is
 * toggled by the second core, the Cortex-M4 (src_cm4/), which main() starts.
 * A task with a lower priority runs the display (CameraView.c or GuiDemo.c). */
#include "FreeRTOS.h"
#include "task.h"
#include "rtt.h"
#include "App.h"
#include "Clock.h"
#include "Cm4.h"
#include "os_tasks.h"

int main(void)
{
    Clock_Init();
    rtt_init();
    App_Init();
    rtt_puts("\r\ni.MX RT1176 FreeRTOS " tskKERNEL_VERSION_NUMBER " up (CM7, 996 MHz)\r\n");

    Cm4_Start(); /* from here on both cores run */
    Os_CreateTasks();
    vTaskStartScheduler(); /* starts SysTick, never returns */

    for (;;) {
    }
}
