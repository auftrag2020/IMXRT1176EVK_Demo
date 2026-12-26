#ifndef TOUCH_H
#define TOUCH_H

#include <stdbool.h>

/* Touch controller GT911 of the display, on LPI2C5. Call from one task only. */

/* Needs Display_InitPins(). 0 = OK, -1 = no controller found. */
int Touch_Init(void);

/* True while a finger is on the display; x and y are then display pixels. */
bool Touch_Read(int *x, int *y);

#endif /* TOUCH_H */
