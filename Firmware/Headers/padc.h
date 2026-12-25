
#ifndef PADC_H
#define PADC_H

#include "types.h"

/* Initialize ADC peripheral */
void Init_ADC(void);

/* Read ADC channel value and convert it into voltage */
void Read_ADC(u8 ChNo, u16 *dVal, f32 *eAR);

#endif /* PADC_H */

