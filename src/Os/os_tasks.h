#ifndef OS_TASKS_H
#define OS_TASKS_H

/* Create this core's tasks from the table in SystemConfig.c. Call before the scheduler
 * starts. The names are cm7_Os_CreateTasks and cm4_Os_CreateTasks (os_core_names.h). */
void Os_CreateTasks(void);

#endif /* OS_TASKS_H */
