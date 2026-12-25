#ifndef LED_H
#define LED_H

#include <stdint.h>

/* The board's user LED (pad GPIO_AD_04, high = on), on top of the Gpio driver. */

void Led_Init(void);          /* output, LED off */
void Led_Set(uint32_t on);
void Led_Toggle(void);
uint32_t Led_Get(void);       /* 1 = on, 0 = off */

#endif /* LED_H */
