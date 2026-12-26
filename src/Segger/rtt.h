/* Tiny SEGGER-RTT-compatible output channel (up-buffer 0 only).
 * J-Link finds the control block in RAM by its "SEGGER RTT" ID string,
 * so JLinkRTTViewer / JLinkRTTClient / RTT Logger can read it directly. */
#ifndef RTT_H
#define RTT_H

#include <stddef.h>

void rtt_init(void); /* on the M7, before the M4 starts */

/* Print from either core. */
void rtt_write(const char *data, size_t len);

/* Behind rtt_write(): the M7 writes to J-Link's buffer. The M4 cannot reach that memory, so
 * it leaves its text in shared memory, and the M7 prints it within 1 ms (tick interrupt). */
void cm7_rtt_write(const char *data, size_t len);
void cm4_rtt_write(const char *data, size_t len);
void cm7_rtt_print_cm4(void);

#endif
