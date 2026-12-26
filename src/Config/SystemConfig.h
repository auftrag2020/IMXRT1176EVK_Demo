#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <stdint.h>

/* The system designer's table: which task runs on which core (SystemConfig.c).
 * App and driver code does not know about cores. */

typedef enum {
    CM7, /* 996 MHz; runs display, camera and GUI */
    CM4, /* 393 MHz */
    CORE_COUNT
} CoreId;

/* Peripherals that only one core may use. Combine with |. */
#define USES_NOTHING 0u
#define USES_LED     (1u << 0)
#define USES_DISPLAY (1u << 1) /* display, touch, PXP */
#define USES_CAMERA  (1u << 2)

/* NXP drivers and emWin are built for the Cortex-M7 (M7_ONLY in CMakeLists.txt). */
#define USES_ONLY_ON_CM7 (USES_DISPLAY | USES_CAMERA)

typedef struct {
    const char *name;
    void (*init)(void);   /* called once when the task starts, or NULL */
    void (*run)(void);    /* called every period */
    uint32_t period_ms;   /* 0 = called again at once; must then wait by itself */
    uint32_t priority;    /* 1 (lowest) .. 6; compared only with tasks on the same core */
    uint32_t stack_words; /* 32-bit words, even number */
    CoreId core;
    uint32_t uses;        /* checked at start: one peripheral, one core */
} SysTask;

#define SYS_MAX_TASKS 16u

extern const SysTask g_sys_tasks[];
extern const uint32_t g_sys_task_count;

#endif /* SYSTEM_CONFIG_H */
