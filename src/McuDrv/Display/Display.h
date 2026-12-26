#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>
#include <stdint.h>
#include "display_support.h"

/* MIPI display on J48, driven by the LCDIFv2 controller. The panel type is chosen
 * in DisplayConfig.h. Pixels are RGB565. Call from one task, scheduler running. */
#define DISPLAY_WIDTH       DEMO_BUFFER_WIDTH
#define DISPLAY_HEIGHT      DEMO_BUFFER_HEIGHT
#define DISPLAY_FRAME_BYTES (DISPLAY_WIDTH * DISPLAY_HEIGHT * DEMO_BUFFER_BYTE_PER_PIXEL)

/* Pins of the panel and of its touch controller. Call before Touch_Init(). */
void Display_InitPins(void);

/* Start the controller and the panel; the picture stays off. 0 = OK. */
int Display_Init(void);

/* Switch the picture on, showing this frame. */
void Display_On(const void *frame);

/* Show another frame. Returns once it is visible and the old one can be redrawn. */
void Display_Show(const void *frame);

/* True if the display ran out of pixels since the last call, because the memory was too
 * busy to deliver them in time. That shows as a short flash or shifted lines. */
bool Display_Underrun(void);

#endif /* DISPLAY_H */
