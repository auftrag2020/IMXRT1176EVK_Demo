/* What the emWin library needs from us: memory, the display, FreeRTOS. */
#include <string.h>
#include "GUI.h"
#include "GUIDRV_Lin.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"
#include "Display.h"

#define FRAMES    2u     /* draw in one while the other is shown */
#define GUI_BYTES 20000u /* emWin's own heap for windows and widgets, as in NXP's demo */

/* In the external SDRAM (linker script), which the MPU keeps uncached. */
__attribute__((section(".sdram"), aligned(32)))
static uint8_t s_frame[FRAMES][DISPLAY_FRAME_BYTES];

static uint32_t s_gui_mem[GUI_BYTES / sizeof(uint32_t)] __attribute__((aligned(8)));

static StaticSemaphore_t s_mutex_mem;
static SemaphoreHandle_t s_mutex;

void GUI_X_Config(void)
{
    GUI_ALLOC_AssignMemory(s_gui_mem, sizeof s_gui_mem);
    GUI_SetDefaultFont(GUI_FONT_6X8);
}

void LCD_X_Config(void)
{
    GUI_MULTIBUF_Config(FRAMES);
    GUI_DEVICE_CreateAndLink(GUIDRV_LIN_16, GUICC_M565, 0, 0); /* RGB565 */
    LCD_SetSizeEx(0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    LCD_SetVSizeEx(0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    LCD_SetVRAMAddrEx(0, s_frame);
}

int LCD_X_DisplayDriver(unsigned layer, unsigned cmd, void *data)
{
    (void)layer;
    switch (cmd) {
    case LCD_X_INITCONTROLLER:
        return (Display_Init() == 0) ? 0 : -2;
    case LCD_X_ON:
        Display_On(s_frame[0]); /* emWin has already cleared it */
        return 0;
    case LCD_X_SHOWBUFFER: {
        int index = ((const LCD_X_SHOWBUFFER_INFO *)data)->Index;
        Display_Show(s_frame[index]);
        GUI_MULTIBUF_Confirm(index);
        return 0;
    }
    default:
        return -1; /* not handled */
    }
}

/* ---- FreeRTOS ---------------------------------------------------------- */

void GUI_X_Init(void)
{
}

void GUI_X_InitOS(void)
{
    s_mutex = xSemaphoreCreateMutexStatic(&s_mutex_mem);
}

void GUI_X_Lock(void)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
}

void GUI_X_Unlock(void)
{
    xSemaphoreGive(s_mutex);
}

U32 GUI_X_GetTaskId(void)
{
    return (U32)xTaskGetCurrentTaskHandle();
}

GUI_TIMER_TIME GUI_X_GetTime(void)
{
    return (GUI_TIMER_TIME)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

void GUI_X_Delay(int ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

void GUI_X_ExecIdle(void)
{
    vTaskDelay(1);
}

/* The library calls this instead of memcpy(). */
void *emWin_memcpy(void *dst, const void *src, long size);
void *emWin_memcpy(void *dst, const void *src, long size)
{
    return memcpy(dst, src, (size_t)size);
}
