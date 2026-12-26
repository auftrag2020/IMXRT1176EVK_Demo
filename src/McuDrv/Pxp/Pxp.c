/* Picture conversion, on top of NXP's PXP driver. */
#include "Pxp.h"
#include "FreeRTOS.h"
#include "task.h"
#include "fsl_pxp.h"
#include "Camera.h"
#include "Display.h"
#include "DisplayConfig.h"

#define TIMEOUT_MS 100u

#if CAMERA_ROTATION == 90
#define ROTATION kPXP_Rotate90
#elif CAMERA_ROTATION == 270
#define ROTATION kPXP_Rotate270
#else
#error "CAMERA_ROTATION must be 90 or 270 (DisplayConfig.h)"
#endif

/* The PXP scales first and turns the result, so here width and height of the
 * display are swapped. */
#define TURNED_WIDTH  DISPLAY_HEIGHT
#define TURNED_HEIGHT DISPLAY_WIDTH

void Pxp_Init(void)
{
    PXP_Init(PXP);
    PXP_SetProcessSurfaceBackGroundColor(PXP, 0u);
    PXP_SetProcessSurfacePosition(PXP, 0u, 0u, TURNED_WIDTH - 1u, TURNED_HEIGHT - 1u);
    PXP_SetAlphaSurfacePosition(PXP, 0xFFFFu, 0xFFFFu, 0u, 0u); /* no overlay */
    PXP_EnableCsc1(PXP, false);                                 /* RGB in, RGB out */
    PXP_SetRotateConfig(PXP, kPXP_RotateOutputBuffer, ROTATION, kPXP_FlipDisable);
    PXP_SetProcessSurfaceScaler(PXP, CAMERA_WIDTH, CAMERA_HEIGHT, TURNED_WIDTH, TURNED_HEIGHT);
}

int Pxp_CameraToDisplay(const void *camera_frame, void *display_frame)
{
    const pxp_ps_buffer_config_t in = {
        .pixelFormat = kPXP_PsPixelFormatRGB888, /* 32 bits per pixel */
        .swapByte = false,
        .bufferAddr = (uint32_t)camera_frame,
        .pitchBytes = CAMERA_WIDTH * CAMERA_BYTES_PER_PIXEL,
    };
    const pxp_output_buffer_config_t out = {
        .pixelFormat = kPXP_OutputPixelFormatRGB565,
        .interlacedMode = kPXP_OutputProgressive,
        .buffer0Addr = (uint32_t)display_frame,
        .pitchBytes = DEMO_BUFFER_STRIDE_BYTE,
        .width = TURNED_WIDTH,
        .height = TURNED_HEIGHT,
    };
    TickType_t start = xTaskGetTickCount();

    PXP_SetProcessSurfaceBufferConfig(PXP, &in);
    PXP_SetOutputBufferConfig(PXP, &out);
    PXP_Start(PXP);
    while ((PXP_GetStatusFlags(PXP) & (uint32_t)kPXP_CompleteFlag) == 0u) {
        if (xTaskGetTickCount() - start > pdMS_TO_TICKS(TIMEOUT_MS)) {
            return -1;
        }
        vTaskDelay(1);
    }
    PXP_ClearStatusFlags(PXP, (uint32_t)kPXP_CompleteFlag);
    return 0;
}
