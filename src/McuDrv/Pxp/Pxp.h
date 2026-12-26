#ifndef PXP_CONVERT_H
#define PXP_CONVERT_H

/* The chip's pixel pipeline (PXP): turns, scales and converts a picture without
 * the CPU. Call from one task, scheduler running. */

void Pxp_Init(void);

/* Camera picture (Camera.h) to display frame (Display.h), turned by CAMERA_ROTATION
 * (DisplayConfig.h) and scaled to fill the display. Returns when it is done.
 * 0 = OK, -1 = no end within 100 ms. */
int Pxp_CameraToDisplay(const void *camera_frame, void *display_frame);

#endif /* PXP_CONVERT_H */
