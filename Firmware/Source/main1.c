
#include <LPC21xx.h>
#include "types.h"
#include "padc.h"
#include "plcd.h"
#include "kpm.h"
#include "peinit0_irq.h"
#include "rtc.h"
#include "plcd_defines.h"
#include "MENU.H"
#include "delay.h"
#include "ldr.h"

/* Global variables */
volatile u32 menu_flag = 0;
u8 key;

s32 hour, min, sec;
s32 date, month, year;
s32 day;

u32 menu_active;

/* Main application */
int main(void)
{
    /* Initialize peripherals */
    InitLCD();
    Init_ADC();

    /* Configure LDR input pin */
    PINSEL1 &= ~(3 << 6);

    /* Configure LED output pin */
    IODIR0 |= (1 << 19);
    IOSET0 = (1 << 19);

    /* Initialize RTC */
    RTC_Init();

    // SetRTCTimeInfo(19, 44, 0);
    // SetRTCDateInfo(17, 11, 2026);

    SetRTCDay(2);

    /* Initialize external interrupt and keypad */
    Init_EINT0();
    InitKPM();

    while (1)
    {
        /* Check external interrupt menu request */
        if (menu_flag == 1)
        {
            menu_flag = 0;
            menu_active = 1;

            DisplayMenu();
        }

        /* Handle menu operations */
        if (menu_active == 1)
        {
            HandleMenu();

            // menu_active = 0;
            // CmdLCD(CLEAR_LCD);
        }
        else
        {
            /* Read RTC time, date, and weekday */
            GetRTCTimeInfo(&hour, &min, &sec);
            GetRTCDateInfo(&date, &month, &year);
            GetRTCDay(&day);

            /* Display RTC information */
            DisplayRTCTime(hour, min, sec);
            DisplayRTCDate(date, month, year);
            DisplayRTCDay(day);

            /* Control streetlight using LDR and RTC */
            LDR_Control(hour, min);
        }
    }
}

