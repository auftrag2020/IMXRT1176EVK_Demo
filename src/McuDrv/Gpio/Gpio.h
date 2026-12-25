#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/* GPIO driver for i.MX RT1176, bare-metal registers.
 * Pins are named after the chip's pads; what a pin is used for (LED, ...) is up
 * to the caller. To use another pad, add it here and to the table in Gpio.c. */
typedef enum {
    GPIO_PIN_AD_04, /* GPIO9_IO03 */
    GPIO_PIN_AD_26, /* GPIO9_IO25 */
    GPIO_PIN_COUNT
} GpioPin;

/* Route the pad to its GPIO and make it a push-pull output, driven to `level`
 * (0 or 1) before the output is switched on. */
void Gpio_InitOutput(GpioPin pin, uint32_t level);

/* Drive an output pin high (level != 0) or low. */
void Gpio_Write(GpioPin pin, uint32_t level);

/* Invert an output pin. */
void Gpio_Toggle(GpioPin pin);

/* Level the pin is driven to: 1 = high, 0 = low. */
uint32_t Gpio_ReadOutput(GpioPin pin);

/* Writes use the SET/CLEAR/TOGGLE registers and touch only their own pin, so
 * tasks may drive different pins without a lock. */

#endif /* GPIO_H */
