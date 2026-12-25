
#include "types.h"
#include <LPC21xx.h>
#include "padc_defines.h"
#include "padc.h"
#include "delay.h"

/* Initialize ADC peripheral */
void Init_ADC(void)
{
    PINSEL1 &= ~(0XFF << ((27 - 16) * 2));

    PINSEL1 |= AIN0_FUNC | AIN1_FUNC | AIN2_FUNC | AIN3_FUNC;

    ADCR |= (1 << PDN_BIT) | (CLKDIV_VAL << CLKDIV_BITS);
}

/* Read ADC value and calculate corresponding analog voltage */
void Read_ADC(u8 ChNo, u16 *dVal, f32 *eAR)
{
    ADCR &= 0XFFFFFF00;

    ADCR |= (1 << ADC_CONV_START_BIT) | (1 << ChNo);

    delay_us(3);

    while (((ADDR >> DONE_BIT) & 1) == 0);

    ADCR &= ~(1 << ADC_CONV_START_BIT);

    *dVal = ((ADDR >> DIGITAL_DATA_BITS) & 1023);

    *eAR = *dVal * (3.3 / 1023);
}

