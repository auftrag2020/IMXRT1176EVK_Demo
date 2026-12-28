/* Camera driver, on top of NXP's OV5640, MIPI CSI-2 and CSI drivers. The settings are
 * those of NXP's example for this board, driver_examples/csi/mipi_rgb/cm7. */
#include "Camera.h"
#include <stdbool.h>
#include <stddef.h>
#include "board.h"
#include "DisplayConfig.h"
#include "fsl_camera.h"
#include "fsl_camera_device.h"
#include "fsl_camera_receiver.h"
#include "fsl_csi.h"
#include "fsl_csi_camera_adapter.h"
#include "fsl_gpio.h"
#include "fsl_iomuxc.h"
#include "fsl_lpi2c.h"
#include "fsl_mipi_csi2rx.h"
#include "fsl_ov5640.h"

#define FRAMES_PER_SECOND 30u
#define MIPI_LANES        2u
#define HS_SETTLE         0x12u /* NXP's value for 1280 x 720 at 30 pictures per second */
#define CONTROL_FLAGS     ((uint32_t)kCAMERA_HrefActiveHigh | (uint32_t)kCAMERA_DataLatchOnRisingEdge)

#define OV5640_I2C_ADDR 0x3Cu
#define OV5640_REG_ID   0x300Au /* two bytes */
#define OV5640_ID       0x5640u

/* 1 = block held in reset. NXP's driver writes 0, which starts the camera's own processor
 * although no firmware was loaded into it. Bit 0 (array control) must stay 0: when it was
 * found set, the camera sent no more pictures. */
#define OV5640_REG_RESET00  0x3000u
#define OV5640_RESET00_MCU  0x60u /* bit 6: program memory, bit 5: processor */

/* Exposure time in steps of one flicker period of the lamps (1/100 s at 50 Hz mains).
 * NXP's driver leaves this off. Registers as in Linux's drivers/media/i2c/ov5640.c. */
#if CAMERA_MAINS_HZ != 50 && CAMERA_MAINS_HZ != 60
#error "CAMERA_MAINS_HZ must be 50 or 60 (DisplayConfig.h)"
#endif
#define LINES_PER_FRAME  740u /* with blanking, from the 720p table in fsl_ov5640.c */
#define LINES_PER_PERIOD (LINES_PER_FRAME * FRAMES_PER_SECOND / (2u * CAMERA_MAINS_HZ))
#define PERIODS_MAX      ((LINES_PER_FRAME - 4u) / LINES_PER_PERIOD)

#define CSI_IRQ_PRIORITY 3u /* as the display's; the handler makes no FreeRTOS calls */

#define FRAMES 3u /* the CSI fills two in turn while the third is read */

/* In the external SDRAM (linker script), which the MPU keeps uncached. */
__attribute__((section(".sdram"), aligned(64)))
static uint8_t s_frame[FRAMES][CAMERA_WIDTH * CAMERA_HEIGHT * CAMERA_BYTES_PER_PIXEL];

/* ---- I2C and pins of the camera ----------------------------------------- */

static status_t i2c_transfer(lpi2c_direction_t dir, uint8_t dev, uint32_t reg, uint8_t reg_size,
                             void *data, size_t size)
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
    return LPI2C_MasterTransferBlocking(BOARD_CAMERA_I2C_BASEADDR, &xfer);
}

static status_t i2c_send(uint8_t dev, uint32_t reg, uint8_t reg_size, const uint8_t *data, uint8_t size)
{
    return i2c_transfer(kLPI2C_Write, dev, reg, reg_size, (void *)(uintptr_t)data, size);
}

/* The camera wants a stop between the register address and the read. */
static status_t i2c_receive(uint8_t dev, uint32_t reg, uint8_t reg_size, uint8_t *data, uint8_t size)
{
    status_t status = i2c_transfer(kLPI2C_Write, dev, reg, reg_size, NULL, 0u);

    if (status != kStatus_Success) {
        return status;
    }
    return i2c_transfer(kLPI2C_Read, dev, 0u, 0u, data, size);
}

static void reset_pin(bool high)
{
    GPIO_PinWrite(BOARD_CAMERA_RST_GPIO, BOARD_CAMERA_RST_PIN, high ? 1u : 0u);
}

static void power_down_pin(bool high)
{
    GPIO_PinWrite(BOARD_CAMERA_PWDN_GPIO, BOARD_CAMERA_PWDN_PIN, high ? 1u : 0u);
}

static void init_pins(void)
{
    const gpio_pin_config_t output_low = { kGPIO_DigitalOutput, 0, kGPIO_NoIntmode };

    CLOCK_EnableClock(kCLOCK_Iomuxc);
    CLOCK_EnableClock(kCLOCK_Iomuxc_Lpsr);
    GPIO_PinInit(BOARD_CAMERA_PWDN_GPIO, BOARD_CAMERA_PWDN_PIN, &output_low);
    GPIO_PinInit(BOARD_CAMERA_RST_GPIO, BOARD_CAMERA_RST_PIN, &output_low);
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_26_GPIO9_IO25, 0u);
    IOMUXC_SetPinMux(IOMUXC_GPIO_DISP_B2_14_GPIO11_IO15, 0u);
    IOMUXC_SetPinMux(IOMUXC_GPIO_LPSR_06_LPI2C6_SDA, 1u); /* 1: the pin is also read */
    IOMUXC_SetPinMux(IOMUXC_GPIO_LPSR_07_LPI2C6_SCL, 1u);
}

static void init_i2c(void)
{
    const clock_root_config_t clock = {
        .clockOff = false,
        .mux = BOARD_CAMERA_I2C_CLOCK_SOURCE,
        .div = BOARD_CAMERA_I2C_CLOCK_DIVIDER,
    };
    lpi2c_master_config_t i2c; /* 100 kHz by default */

    CLOCK_SetRootClock(BOARD_CAMERA_I2C_CLOCK_ROOT, &clock);
    LPI2C_MasterGetDefaultConfig(&i2c);
    LPI2C_MasterInit(BOARD_CAMERA_I2C_BASEADDR, &i2c, CLOCK_GetRootClockFreq(BOARD_CAMERA_I2C_CLOCK_ROOT));
}

static status_t init_flicker_filter(void)
{
    const struct {
        uint16_t reg;
        uint8_t value;
    } table[] = {
#if CAMERA_MAINS_HZ == 50
        { 0x3A08u, (uint8_t)(LINES_PER_PERIOD >> 8) }, /* step for 50 Hz */
        { 0x3A09u, (uint8_t)LINES_PER_PERIOD },
        { 0x3A0Eu, PERIODS_MAX },
        { 0x3C00u, 0x04u }, /* 50 Hz */
#else
        { 0x3A0Au, (uint8_t)(LINES_PER_PERIOD >> 8) }, /* step for 60 Hz */
        { 0x3A0Bu, (uint8_t)LINES_PER_PERIOD },
        { 0x3A0Du, PERIODS_MAX },
        { 0x3C00u, 0x00u }, /* 60 Hz */
#endif
        { 0x3C01u, 0x80u }, /* use that setting, no automatic detection */
        { 0x3A00u, 0x78u }, /* NXP's 0x58, plus bit 5: filter on */
    };

    for (uint32_t i = 0; i < sizeof table / sizeof table[0]; i++) {
        status_t status = i2c_send(OV5640_I2C_ADDR, table[i].reg, 2u, &table[i].value, 1u);
        if (status != kStatus_Success) {
            return status;
        }
    }
    return kStatus_Success;
}

/* ---- Receiver: MIPI CSI-2 -> CSI -> SDRAM -------------------------------- */

static csi_resource_t s_csi = { .csiBase = CSI, .dataBus = kCSI_DataBus24Bit };
static csi_private_data_t s_csi_data;
static camera_receiver_handle_t s_receiver = {
    .resource = &s_csi,
    .ops = &csi_ops,
    .privateData = &s_csi_data,
};

static ov5640_resource_t s_ov5640 = {
    .i2cSendFunc = i2c_send,
    .i2cReceiveFunc = i2c_receive,
    .pullResetPin = reset_pin,
    .pullPowerDownPin = power_down_pin,
};
static camera_device_handle_t s_device = { .resource = &s_ov5640, .ops = &ov5640_ops };

void CSI_DriverIRQHandler(void);

void CSI_IRQHandler(void)
{
    CSI_DriverIRQHandler();
    __DSB();
}

static bool init_mipi(void)
{
    /* 480 MHz / 8 = 60 MHz, more than the 27.6 million pixels per second need. */
    const clock_root_config_t clock = { .clockOff = false, .mux = 5, .div = 8 };
    csi2rx_config_t config = { .laneNum = MIPI_LANES, .tHsSettle_EscClk = HS_SETTLE };

    if (CLOCK_GetPllFreq(kCLOCK_PllSys3) / 1000000u != 480u) {
        return false;
    }
    CLOCK_EnableClock(kCLOCK_Video_Mux);
    VIDEO_MUX->VID_MUX_CTRL.SET = VIDEO_MUX_VID_MUX_CTRL_CSI_SEL_MASK; /* CSI input = MIPI */
    CLOCK_SetRootClock(kCLOCK_Root_Csi2, &clock);
    CLOCK_SetRootClock(kCLOCK_Root_Csi2_Esc, &clock);
    CLOCK_SetRootClock(kCLOCK_Root_Csi2_Ui, &clock);

    /* The CSI runs on the bus clock and must not be slower than the MIPI side. */
    if (CLOCK_GetRootClockFreq(kCLOCK_Root_Bus) < CLOCK_GetRootClockFreq(kCLOCK_Root_Csi2_Ui)) {
        return false;
    }
    PGMC_BPC4->BPC_POWER_CTRL |= PGMC_BPC_BPC_POWER_CTRL_PSW_ON_SOFT_MASK |
                                 PGMC_BPC_BPC_POWER_CTRL_ISO_OFF_SOFT_MASK; /* power for the PHY */
    CSI2RX_Init(MIPI_CSI2RX, &config);
    return true;
}

/* Powers the camera up, resets it, loads its registers and starts it. */
static CameraStatus start_device(void)
{
    const camera_config_t device = {
        .pixelFormat = kVIDEO_PixelFormatRGB565,
        .bytesPerPixel = 2u,
        .resolution = FSL_VIDEO_RESOLUTION(CAMERA_WIDTH, CAMERA_HEIGHT),
        .interface = kCAMERA_InterfaceMIPI,
        .controlFlags = CONTROL_FLAGS,
        .framePerSec = FRAMES_PER_SECOND,
        .csiLanes = MIPI_LANES,
    };
    const uint8_t reset00 = OV5640_RESET00_MCU;
    uint8_t id[2] = { 0u, 0u };

    if (CAMERA_DEVICE_Init(&s_device, &device) != kStatus_Success ||
        i2c_receive(OV5640_I2C_ADDR, OV5640_REG_ID, 2u, id, sizeof id) != kStatus_Success) {
        return CAMERA_NO_ANSWER;
    }
    if ((((uint32_t)id[0] << 8) | id[1]) != OV5640_ID) {
        return CAMERA_WRONG_CHIP;
    }
    if (i2c_send(OV5640_I2C_ADDR, OV5640_REG_RESET00, 2u, &reset00, 1u) != kStatus_Success ||
        init_flicker_filter() != kStatus_Success ||
        CAMERA_DEVICE_Start(&s_device) != kStatus_Success) {
        return CAMERA_NO_ANSWER;
    }
    return CAMERA_OK;
}

CameraStatus Camera_Init(void)
{
    /* The camera sends RGB565; the MIPI receiver widens it to 24 bits. */
    const camera_config_t receiver = {
        .pixelFormat = kVIDEO_PixelFormatXRGB8888,
        .bytesPerPixel = CAMERA_BYTES_PER_PIXEL,
        .resolution = FSL_VIDEO_RESOLUTION(CAMERA_WIDTH, CAMERA_HEIGHT),
        .frameBufferLinePitch_Bytes = CAMERA_WIDTH * CAMERA_BYTES_PER_PIXEL,
        .interface = kCAMERA_InterfaceGatedClock,
        .controlFlags = CONTROL_FLAGS,
        .framePerSec = FRAMES_PER_SECOND,
    };
    CameraStatus status;

    init_pins();
    init_i2c();
    NVIC_SetPriority(CSI_IRQn, CSI_IRQ_PRIORITY); /* the next call enables the interrupt */
    if (CAMERA_RECEIVER_Init(&s_receiver, &receiver, NULL, NULL) != kStatus_Success || !init_mipi()) {
        return CAMERA_ERROR;
    }
    status = start_device();
    if (status != CAMERA_OK) {
        return status;
    }

    for (uint32_t i = 0; i < FRAMES; i++) {
        Camera_ReleaseFrame(s_frame[i]);
    }
    return (CAMERA_RECEIVER_Start(&s_receiver) == kStatus_Success) ? CAMERA_OK : CAMERA_ERROR;
}

CameraStatus Camera_Restart(uint8_t *reset00)
{
    *reset00 = 0xFFu;
    (void)i2c_receive(OV5640_I2C_ADDR, OV5640_REG_RESET00, 2u, reset00, 1u);
    return start_device();
}

const void *Camera_GetFrame(void)
{
    uint32_t frame;

    if (CAMERA_RECEIVER_GetFullBuffer(&s_receiver, &frame) != kStatus_Success) {
        return NULL;
    }
    return (const void *)frame;
}

void Camera_ReleaseFrame(const void *frame)
{
    (void)CAMERA_RECEIVER_SubmitEmptyBuffer(&s_receiver, (uint32_t)frame);
}
