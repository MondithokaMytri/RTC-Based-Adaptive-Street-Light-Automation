
#include <LPC21xx.h>
#include <math.h>
#include "types.h"
#include "padc.h"
#include "ldr.h"
#include "ldr_defines.h"
#include "MENU.H"

/* Read LDR sensor value, voltage, and calculate lux */
void Read_LDR(u16 *adcValue, f32 *voltage, f32 *lux)
{
    f32 resistance;

    Read_ADC(1, adcValue, voltage);

    if (*voltage < 0.01)
        *voltage = 0.01;

    if (*voltage > 3.29)
        *voltage = 3.29;

    resistance = (10000.0 * (3.3 - *voltage)) / (*voltage);

    *lux = 10.0 * pow(10000.0 / resistance, 1.0 / 0.7);
}

/* Control streetlight using RTC time and LDR sensor */
void LDR_Control(s32 hour, s32 min)
{
    s32 current_time;
    s32 on_time;
    s32 off_time;
    u32 allowed_time;

    current_time = (hour * 60) + min;

    on_time = (light_on_hour * 60) + light_on_min;
    off_time = (light_off_hour * 60) + light_off_min;

    /* Check whether current time is within the configured window */
    if (on_time < off_time)
    {
        allowed_time = (current_time >= on_time && current_time < off_time);
    }
    else if (on_time > off_time)
    {
        allowed_time = (current_time >= on_time || current_time < off_time);
    }
    else
    {
        allowed_time = 0;
    }

    /* Control LED according to LDR reading */
    if (allowed_time)
    {
        Read_LDR(&adcValue, &voltage, &lux);

        if (voltage < LDR_THRESHOLD)
        {
            IOCLR0 = 1 << LED_PIN;   /* Dark: LED ON */
        }
        else
        {
            IOSET0 = 1 << LED_PIN;   /* Bright: LED OFF */
        }
    }
    else
    {
        IOCLR0 = 1 << LED_PIN;       /* Outside time window: LED OFF */
    }
}

