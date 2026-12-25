/* The board's user LED (application layer). */
#include "Led.h"
#include "Gpio.h"

#define LED_PIN GPIO_PIN_AD_04

void Led_Init(void)
{
    Gpio_InitOutput(LED_PIN, 0u);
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
