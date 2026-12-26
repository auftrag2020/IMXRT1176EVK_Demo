#ifndef APP_H
#define APP_H

/* Application layer: the work done in each periodic task. The table in SystemConfig.c says
 * how often each function runs, and on which core. Keep each call well below its period,
 * and never block in them. */

/* One-time init, before any task runs on any core. */
void App_Init(void);

void App_Task1ms(void);
void App_Task10ms(void);
void App_Task100ms(void);
void App_Task1s(void);
void App_Blink(void);

#endif /* APP_H */
