#ifndef CAMERA_VIEW_H
#define CAMERA_VIEW_H

/* Live camera picture on the whole display. If there is no picture, the display
 * shows one colour: red = camera not found, yellow = camera found, but no picture
 * arrives, blue = setup error in the chip. The reason is also printed (CAM: ...).
 * Both functions must be called from the same task (SystemConfig.c). */

/* Start the display and the camera. */
void CameraView_Init(void);

/* Show the next picture. Waits for it, so other tasks can run. */
void CameraView_Step(void);

#endif /* CAMERA_VIEW_H */
