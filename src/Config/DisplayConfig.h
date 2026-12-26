/* What is connected to the EVK's display connector (J48) and what it shows.
 * Change a number here and rebuild; nothing else needs a change. */
#ifndef DISPLAY_CONFIG_H
#define DISPLAY_CONFIG_H

/* Display type:
 *  0 = RK055AHD091  720 x 1280  (controller RM68200)
 *  1 = RK055IQH091  540 x  960  (controller RM68191)
 *  2 = RK055MHD091  720 x 1280  (controller HX8394)   */
#define DEMO_PANEL 0

/* What to show:
 *  0 = live picture of the camera on J2
 *  1 = GUI demo with buttons and sliders (emWin) */
#define DEMO_SCREEN 0

/* The camera picture is wide and the display is tall, so the picture is turned.
 * 90 or 270; if it is upside down, use the other one. */
#define CAMERA_ROTATION 90

/* Mains frequency, 50 (Europe) or 60 Hz (USA). Many lamps flicker at twice this rate;
 * the camera exposes for whole flicker periods, so that the picture does not. */
#define CAMERA_MAINS_HZ 50

#endif /* DISPLAY_CONFIG_H */
