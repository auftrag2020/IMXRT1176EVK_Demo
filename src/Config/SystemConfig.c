/* The system designer's table: every task, and the core that runs it.
 *
 * To move a task to the other core, change CM7 to CM4 or back, and rebuild. Not possible for
 * Camera and Gui: the NXP drivers and emWin are built for the Cortex-M7 (M7_ONLY in
 * CMakeLists.txt). */
#include "SystemConfig.h"
#include <stddef.h>
#include "App.h"
#include "CameraView.h"
#include "DisplayConfig.h"
#include "GuiDemo.h"

const SysTask g_sys_tasks[] = {
    /* name     init             run              period prio stack  core  uses */
    { "1ms",    NULL,            App_Task1ms,         1, 6,   256u, CM7, USES_NOTHING },
    { "10ms",   NULL,            App_Task10ms,       10, 5,   256u, CM7, USES_NOTHING },
    { "100ms",  NULL,            App_Task100ms,     100, 4,   256u, CM7, USES_NOTHING },
    { "1s",     NULL,            App_Task1s,       1000, 3,   384u, CM7, USES_NOTHING },
    { "Blink",  NULL,            App_Blink,        1000, 2,   256u, CM4, USES_LED },
#if DEMO_SCREEN == 0
    { "Camera", CameraView_Init, CameraView_Step,     0, 1,  2048u, CM7, USES_DISPLAY | USES_CAMERA },
#elif DEMO_SCREEN == 1
    { "Gui",    GuiDemo_Init,    GuiDemo_Step,        0, 1,  2048u, CM7, USES_DISPLAY },
#else
#error "DEMO_SCREEN must be 0 or 1 (DisplayConfig.h)"
#endif
};

const uint32_t g_sys_task_count = sizeof g_sys_tasks / sizeof g_sys_tasks[0];

_Static_assert(sizeof g_sys_tasks / sizeof g_sys_tasks[0] <= SYS_MAX_TASKS, "raise SYS_MAX_TASKS");
