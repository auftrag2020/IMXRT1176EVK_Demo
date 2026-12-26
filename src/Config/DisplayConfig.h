/* Which display is connected to the EVK's MIPI connector (J48). To use another
 * one, change DEMO_PANEL here and rebuild; nothing else needs a change. */
#ifndef DISPLAY_CONFIG_H
#define DISPLAY_CONFIG_H

/*  0 = RK055AHD091  720 x 1280  (controller RM68200)
 *  1 = RK055IQH091  540 x  960  (controller RM68191)
 *  2 = RK055MHD091  720 x 1280  (controller HX8394)   */
#define DEMO_PANEL 0

#endif /* DISPLAY_CONFIG_H */
