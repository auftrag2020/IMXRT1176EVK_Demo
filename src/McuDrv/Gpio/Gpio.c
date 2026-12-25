/* GPIO driver for i.MX RT1176, bare-metal registers. */
#include "Gpio.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define CCM_LPCG_GPIO     REG32(0x40CC6660u) /* clock gate 51: GPIO */

#define GPIO_DR(b)        REG32((b) + 0x00u)
#define GPIO_GDIR(b)      REG32((b) + 0x04u)
#define GPIO_DR_SET(b)    REG32((b) + 0x84u)
#define GPIO_DR_CLEAR(b)  REG32((b) + 0x88u)
#define GPIO_DR_TOGGLE(b) REG32((b) + 0x8Cu)

typedef struct {
    uint32_t gpio;    /* GPIO block base address */
    uint32_t mux_reg; /* IOMUXC SW_MUX_CTL register of the pad */
    uint32_t pad_reg; /* IOMUXC SW_PAD_CTL register of the pad */
    uint8_t mux_alt;  /* ALT number that selects this GPIO */
    uint8_t bit;
} PinCfg;

static const PinCfg s_pin[GPIO_PIN_COUNT] = {
    [GPIO_PIN_AD_04] = { 0x40C64000u, 0x400E811Cu, 0x400E8360u, 0xAu, 3u },
    [GPIO_PIN_AD_26] = { 0x40C64000u, 0x400E8174u, 0x400E83B8u, 0xAu, 25u },
};

void Gpio_InitOutput(GpioPin pin, uint32_t level)
{
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }
    const PinCfg *p = &s_pin[pin];

    CCM_LPCG_GPIO = 1u;
    (void)CCM_LPCG_GPIO; /* read back: wait for the clock to come up */

    Gpio_Write(pin, level); /* level first, so no glitch */
    GPIO_GDIR(p->gpio) |= (1u << p->bit);
    REG32(p->pad_reg) = (1u << 1); /* DSE: high drive; no pull, push-pull, slow edges */
    REG32(p->mux_reg) = p->mux_alt;
}

void Gpio_Write(GpioPin pin, uint32_t level)
{
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }
    if (level) {
        GPIO_DR_SET(s_pin[pin].gpio) = 1u << s_pin[pin].bit;
    } else {
        GPIO_DR_CLEAR(s_pin[pin].gpio) = 1u << s_pin[pin].bit;
    }
}

void Gpio_Toggle(GpioPin pin)
{
    if (pin < GPIO_PIN_COUNT) {
        GPIO_DR_TOGGLE(s_pin[pin].gpio) = 1u << s_pin[pin].bit;
    }
}

uint32_t Gpio_ReadOutput(GpioPin pin)
{
    if (pin >= GPIO_PIN_COUNT) {
        return 0u;
    }
    return (GPIO_DR(s_pin[pin].gpio) >> s_pin[pin].bit) & 1u;
}
