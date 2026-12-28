#ifndef CAMERA_H
#define CAMERA_H

#include <stdint.h>

/* OV5640 camera module on J2, 2-lane MIPI, 30 pictures per second. The CSI stores
 * each picture as XRGB8888 in the SDRAM. Call from one task, scheduler running.
 * The camera's power-down pin is GPIO_AD_26, the pad of the red LED (Led.c): it must
 * stay low while the camera runs. */
#define CAMERA_WIDTH           1280u
#define CAMERA_HEIGHT          720u
#define CAMERA_BYTES_PER_PIXEL 4u

typedef enum {
    CAMERA_OK,
    CAMERA_NO_ANSWER,  /* nothing answers on the camera's I2C bus */
    CAMERA_WRONG_CHIP, /* something answers, but it is not an OV5640 */
    CAMERA_ERROR,      /* clock or receiver setup failed */
} CameraStatus;

/* Start the camera and the receiver. Call after Display_InitPins(), whose reset
 * also covers the camera interface. */
CameraStatus Camera_Init(void);

/* Start the camera again after its pictures stopped; takes some 100 ms. The receiver keeps
 * running and continues with the next picture. reset00: the camera's register 0x3000 before
 * the restart, to find the reason (normally 0x60; 0xFF if the camera did not answer). */
CameraStatus Camera_Restart(uint8_t *reset00);

/* Next picture, or NULL if none has arrived. Give it back with Camera_ReleaseFrame(). */
const void *Camera_GetFrame(void);
void Camera_ReleaseFrame(const void *frame);

#endif /* CAMERA_H */
