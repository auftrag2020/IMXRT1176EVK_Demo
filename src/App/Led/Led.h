#ifndef LED_H
#define LED_H

#include <stdint.h>

/* The board's green user LED (pad GPIO_AD_04, high = on), on top of the Gpio driver.
 * The red one (pad GPIO_AD_26, high = on) is only switched off. */

void Led_Init(void);          /* output, both LEDs off */
void Led_Set(uint32_t on);
void Led_Toggle(void);
uint32_t Led_Get(void);       /* 1 = on, 0 = off */

#endif /* LED_H */
