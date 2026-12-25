
#ifndef LDR_DEFINES_H
#define LDR_DEFINES_H

#include "types.h"

/* LED configuration */
#define LED_PIN       19

/* LDR voltage threshold */
#define LDR_THRESHOLD 1.5

/* LDR sensor data variables */
u16 adcValue;
f32 voltage;
f32 lux;

#endif /* LDR_DEFINES_H */

