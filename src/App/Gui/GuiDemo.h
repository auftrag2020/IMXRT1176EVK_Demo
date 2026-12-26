#ifndef GUI_DEMO_H
#define GUI_DEMO_H

/* NXP's emWin GUI demo: two pages with widgets, used by touch.
 * Both functions must be called from the same task (SystemConfig.c). */

/* Start display, touch and emWin, and draw the first picture. */
void GuiDemo_Init(void);

/* Pass touch input to emWin and redraw if needed. Waits 10 ms first, so call it in a loop. */
void GuiDemo_Step(void);

#endif /* GUI_DEMO_H */
