#ifndef OS_H
#define OS_H

#include <stdint.h>
#include "SystemConfig.h"

/* What App and drivers need from the OS. Works on either core: each function passes the
 * call on to the FreeRTOS of the core it runs on. Call from tasks only. */

CoreId Os_Core(void);          /* the core that runs this code */
uint32_t Os_TimeMs(void);      /* time since this core's FreeRTOS started */
void Os_DelayMs(uint32_t ms);  /* let other tasks run */

/* Times each task of g_sys_tasks started late, because it or a more urgent task ran too
 * long. Should stay 0. */
extern volatile uint32_t g_os_task_overruns[SYS_MAX_TASKS];

#endif /* OS_H */
