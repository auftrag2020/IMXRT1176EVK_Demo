/* Live view: camera -> PXP (turn, convert) -> display. */
#include "CameraView.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "Camera.h"
#include "Display.h"
#include "Os.h"
#include "Pxp.h"

#define NO_PICTURE_MS 1000u
#define RESTART_MS    2000u /* from one restart of the camera to the next */
#define RATE_FRAMES   90u /* measure the picture rate once, over this many */

/* RGB565 */
#define COLOR_BLACK  0x0000u
#define COLOR_RED    0xF800u
#define COLOR_YELLOW 0xFFE0u
#define COLOR_BLUE   0x001Fu

/* In the external SDRAM (linker script), which the MPU keeps uncached. */
__attribute__((section(".sdram"), aligned(64)))
static uint16_t s_frame[2][DISPLAY_FRAME_BYTES / sizeof(uint16_t)];

static uint32_t s_back; /* the frame that is not shown */
static bool s_running;
static bool s_no_picture;
static uint32_t s_last_picture;
static uint32_t s_last_restart;

static void fill_back(uint16_t color)
{
    for (uint32_t i = 0; i < DISPLAY_FRAME_BYTES / sizeof(uint16_t); i++) {
        s_frame[s_back][i] = color;
    }
}

static void show_back(void)
{
    Display_Show(s_frame[s_back]);
    s_back ^= 1u;
}

static void show_color(uint16_t color)
{
    fill_back(color);
    show_back();
}

/* Once, soon after the start: picture rate, and pictures during which the display ran
 * out of pixels. */
static void print_rate(void)
{
    static uint32_t count;
    static uint32_t underruns;
    static uint32_t start;
    bool underrun = Display_Underrun();

    if (count > RATE_FRAMES) {
        return;
    }
    if (count == 0u) {
        start = Os_TimeMs();
    } else if (underrun) {
        underruns++;
    }
    if (count == RATE_FRAMES) {
        uint32_t ms = Os_TimeMs() - start;
        printf("CAM: %lu pictures in %lu ms, display underruns in %lu\r\n",
               (unsigned long)RATE_FRAMES, (unsigned long)ms, (unsigned long)underruns);
    }
    count++;
}

void CameraView_Init(void)
{
    printf("CAM: start\r\n");
    Display_InitPins();
    Pxp_Init();
    if (Display_Init() != 0) {
        printf("CAM: display init failed\r\n");
        return;
    }
    fill_back(COLOR_BLACK);
    Display_On(s_frame[s_back]);
    s_back ^= 1u;
    printf("CAM: display ready, %d x %d\r\n", DISPLAY_WIDTH, DISPLAY_HEIGHT);

    switch (Camera_Init()) {
    case CAMERA_OK:
        printf("CAM: OV5640 found\r\n");
        s_last_picture = Os_TimeMs();
        s_running = true;
        break;
    case CAMERA_NO_ANSWER:
        printf("CAM: no camera found\r\n");
        show_color(COLOR_RED);
        break;
    case CAMERA_WRONG_CHIP:
        printf("CAM: camera is not an OV5640\r\n");
        show_color(COLOR_RED);
        break;
    default:
        printf("CAM: receiver init failed\r\n");
        show_color(COLOR_BLUE);
        break;
    }
}

static void restart_camera(void)
{
    uint8_t reset00;
    CameraStatus status = Camera_Restart(&reset00);

    printf("CAM: restart %s, register 0x3000 was 0x%02X\r\n",
           (status == CAMERA_OK) ? "done" : "failed", (unsigned int)reset00);
    s_last_restart = Os_TimeMs();
}

void CameraView_Step(void)
{
    const void *picture = s_running ? Camera_GetFrame() : NULL;

    if (picture == NULL) {
        if (s_running && !s_no_picture &&
            Os_TimeMs() - s_last_picture > NO_PICTURE_MS) {
            s_no_picture = true;
            printf("CAM: no picture from the camera\r\n");
            show_color(COLOR_YELLOW);
            restart_camera();
        } else if (s_no_picture && Os_TimeMs() - s_last_restart > RESTART_MS) {
            restart_camera();
        }
        Os_DelayMs(1u);
        return;
    }

    int result = Pxp_CameraToDisplay(picture, s_frame[s_back]);
    Camera_ReleaseFrame(picture);
    if (result != 0) {
        s_running = false;
        printf("CAM: picture conversion failed\r\n");
        show_color(COLOR_BLUE);
        return;
    }
    show_back();
    if (s_no_picture) {
        s_no_picture = false;
        printf("CAM: pictures are back\r\n");
    }
    s_last_picture = Os_TimeMs();
    print_rate();
}
