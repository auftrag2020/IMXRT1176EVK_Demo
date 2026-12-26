/* The board's user LEDs (application layer). */
#include "Led.h"
#include "Gpio.h"

#define LED_PIN     GPIO_PIN_AD_04 /* green, D6: high = on */
#define RED_LED_PIN GPIO_PIN_AD_26 /* red, D34: high = on */

void Led_Init(void)
{
    Gpio_InitOutput(LED_PIN, 0u);
    Gpio_InitOutput(RED_LED_PIN, 0u); /* off, and stays off: high would also
                                         * switch the camera off (Camera.c) */
}

void Led_Set(uint32_t on)
{
    Gpio_Write(LED_PIN, on);
}

void Led_Toggle(void)
{
    Gpio_Toggle(LED_PIN);
}

uint32_t Led_Get(void)
{
    return Gpio_ReadOutput(LED_PIN);
}
