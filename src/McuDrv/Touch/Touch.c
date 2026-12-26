/* Touch driver, on top of NXP's GT911 and LPI2C drivers. */
#include "Touch.h"
#include "Display.h"
#include "board.h"
#include "fsl_gt911.h"
#include "fsl_lpi2c.h"
#include "fsl_video_common.h"

static gt911_handle_t s_gt911;
static int s_res_x;
static int s_res_y;
static bool s_ready;

static status_t i2c_transfer(lpi2c_direction_t dir, uint8_t dev, uint32_t reg, uint8_t reg_size,
                             void *data, uint8_t size)
{
    lpi2c_master_transfer_t xfer = {
        .flags = kLPI2C_TransferDefaultFlag,
        .slaveAddress = dev,
        .direction = dir,
        .subaddress = reg,
        .subaddressSize = reg_size,
        .data = data,
        .dataSize = size,
    };
    return LPI2C_MasterTransferBlocking(BOARD_MIPI_PANEL_TOUCH_I2C_BASEADDR, &xfer);
}

static status_t i2c_send(uint8_t dev, uint32_t reg, uint8_t reg_size, const uint8_t *data, uint8_t size)
{
    return i2c_transfer(kLPI2C_Write, dev, reg, reg_size, (void *)(uintptr_t)data, size);
}

static status_t i2c_receive(uint8_t dev, uint32_t reg, uint8_t reg_size, uint8_t *data, uint8_t size)
{
    return i2c_transfer(kLPI2C_Read, dev, reg, reg_size, data, size);
}

static void reset_pin(bool high)
{
    GPIO_PinWrite(BOARD_MIPI_PANEL_TOUCH_RST_GPIO, BOARD_MIPI_PANEL_TOUCH_RST_PIN, high ? 1u : 0u);
}

/* The level of the interrupt pin during reset selects the controller's I2C address. */
static void int_pin(gt911_int_pin_mode_t mode)
{
    GPIO_Type *gpio = BOARD_MIPI_PANEL_TOUCH_INT_GPIO;

    if (mode == kGT911_IntPinInput) {
        gpio->GDIR &= ~(1u << BOARD_MIPI_PANEL_TOUCH_INT_PIN);
    } else {
        GPIO_PinWrite(gpio, BOARD_MIPI_PANEL_TOUCH_INT_PIN, (mode == kGT911_IntPinPullUp) ? 1u : 0u);
        gpio->GDIR |= 1u << BOARD_MIPI_PANEL_TOUCH_INT_PIN;
    }
}

int Touch_Init(void)
{
    const clock_root_config_t clock = {
        .clockOff = false,
        .mux = BOARD_MIPI_PANEL_TOUCH_I2C_CLOCK_SOURCE,
        .div = BOARD_MIPI_PANEL_TOUCH_I2C_CLOCK_DIVIDER,
    };
    const gpio_pin_config_t output_low = { kGPIO_DigitalOutput, 0, kGPIO_NoIntmode };
    const gt911_config_t config = {
        .I2C_SendFunc = i2c_send,
        .I2C_ReceiveFunc = i2c_receive,
        .pullResetPinFunc = reset_pin,
        .intPinFunc = int_pin,
        .timeDelayMsFunc = VIDEO_DelayMs,
        .touchPointNum = 1,
        .i2cAddrMode = kGT911_I2cAddrAny,
        .intTrigMode = kGT911_IntRisingEdge,
    };
    lpi2c_master_config_t i2c; /* 100 kHz by default */

    CLOCK_SetRootClock(BOARD_MIPI_PANEL_TOUCH_I2C_CLOCK_ROOT, &clock);
    LPI2C_MasterGetDefaultConfig(&i2c);
    LPI2C_MasterInit(BOARD_MIPI_PANEL_TOUCH_I2C_BASEADDR, &i2c, BOARD_MIPI_PANEL_TOUCH_I2C_CLOCK_FREQ);

    GPIO_PinInit(BOARD_MIPI_PANEL_TOUCH_INT_GPIO, BOARD_MIPI_PANEL_TOUCH_INT_PIN, &output_low);
    GPIO_PinInit(BOARD_MIPI_PANEL_TOUCH_RST_GPIO, BOARD_MIPI_PANEL_TOUCH_RST_PIN, &output_low);

    if (GT911_Init(&s_gt911, &config) != kStatus_Success) {
        return -1;
    }
    GT911_GetResolution(&s_gt911, &s_res_x, &s_res_y);
    s_ready = (s_res_x > 0 && s_res_y > 0);
    return s_ready ? 0 : -1;
}

bool Touch_Read(int *x, int *y)
{
    int raw_x;
    int raw_y;

    if (!s_ready || GT911_GetSingleTouch(&s_gt911, &raw_x, &raw_y) != kStatus_Success) {
        return false;
    }
    *x = raw_x * DISPLAY_WIDTH / s_res_x;
    *y = raw_y * DISPLAY_HEIGHT / s_res_y;
    return true;
}
