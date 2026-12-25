
#ifndef LDR_H
#define LDR_H

#include "types.h"

/* Read LDR sensor value, voltage, and calculated lux */
void Read_LDR(u16 *adcValue, f32 *voltage, f32 *lux);

/* Control streetlight based on RTC time and LDR reading */
void LDR_Control(s32 hour, s32 min);

#endif /* LDR_H */

