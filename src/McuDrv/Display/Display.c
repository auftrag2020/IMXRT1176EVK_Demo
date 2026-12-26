/* Display driver, on top of NXP's LCDIFv2 and MIPI DSI drivers. */
#include "Display.h"
#include <stddef.h>
#include "FreeRTOS.h"
#include "task.h"
#include "fsl_lcdifv2.h"
#include "fsl_soc_src.h"
#include "pin_mux.h"

static volatile bool s_frame_pending;

/* From the display interrupt, once a new frame has become visible. */
static void frame_shown(void *param, void *old_frame)
{
    (void)param;
    (void)old_frame;
    s_frame_pending = false;
}

void Display_InitPins(void)
{
    /* A debugger reset can leave the display part of the chip running. */
    SRC_AssertSliceSoftwareReset(SRC, kSRC_DisplaySlice);
    while (SRC_GetSliceResetState(SRC, kSRC_DisplaySlice) == kSRC_SliceResetInProcess) {
    }
    BOARD_InitMipiPanelPins();
}

int Display_Init(void)
{
    dc_fb_info_t info;

    if (BOARD_PrepareDisplayController() != kStatus_Success ||
        g_dc.ops->init(&g_dc) != kStatus_Success) {
        return -1;
    }
    g_dc.ops->getLayerDefaultConfig(&g_dc, 0, &info);
    info.pixelFormat = DEMO_BUFFER_PIXEL_FORMAT;
    info.width = DISPLAY_WIDTH;
    info.height = DISPLAY_HEIGHT;
    info.strideBytes = DEMO_BUFFER_STRIDE_BYTE;
    if (g_dc.ops->setLayerConfig(&g_dc, 0, &info) != kStatus_Success) {
        return -1;
    }
    g_dc.ops->setCallback(&g_dc, 0, frame_shown, NULL);
    return 0;
}

void Display_On(const void *frame)
{
    g_dc.ops->setFrameBuffer(&g_dc, 0, (void *)(uintptr_t)frame);
    g_dc.ops->enableLayer(&g_dc, 0);
}

void Display_Show(const void *frame)
{
    s_frame_pending = true;
    g_dc.ops->setFrameBuffer(&g_dc, 0, (void *)(uintptr_t)frame);
    while (s_frame_pending) {
        vTaskDelay(1);
    }
}

/* The controller has two sets of status flags. NXP's interrupt handler uses and clears
 * set 0, so read set 1, whose interrupts stay off. */
bool Display_Underrun(void)
{
    if ((LCDIFV2_GetInterruptStatus(LCDIFV2, 1u) & LCDIFV2_INT_STATUS_UNDERRUN_MASK) == 0u) {
        return false;
    }
    LCDIFV2_ClearInterruptStatus(LCDIFV2, 1u, LCDIFV2_INT_STATUS_UNDERRUN_MASK);
    return true;
}
