
#include <LPC21xx.h>
#include "types.h"
#include "plcd.h"
#include "kpm.h"
#include "MENU.H"
#include "plcd_defines.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "delay.h"

/* Default streetlight ON/OFF timings */
s32 light_on_hour = 18;
s32 light_on_min = 30;
s32 light_off_hour = 6;
s32 light_off_min = 0;

/* Handle user menu selection */
void HandleMenu(void)
{
    u8 key;

    while (1)
    {
        key = KeyScan();

        switch (key)
        {
            case 1:
                CmdLCD(CLEAR_LCD);
                StrLCD("TIME SETTINGS");
                delay_s(1);

                SetTimeSettings();

                menu_active = 0;
                CmdLCD(CLEAR_LCD);
                return;

            case 2:
                CmdLCD(CLEAR_LCD);
                StrLCD("DATE SETTINGS");
                delay_s(1);

                SetDateSettings();

                menu_active = 0;
                CmdLCD(CLEAR_LCD);
                return;

            case 3:
                CmdLCD(CLEAR_LCD);
                StrLCD("LIGHT ON TIME");
                delay_s(1);

                SetLightOnTime();

                menu_active = 0;
                CmdLCD(CLEAR_LCD);
                return;

            case 4:
                CmdLCD(CLEAR_LCD);
                StrLCD("LIGHT OFF TIME");
                delay_s(1);

                SetLightOffTime();

                menu_active = 0;
                CmdLCD(CLEAR_LCD);
                return;

            default:
                CmdLCD(CLEAR_LCD);
                StrLCD("INVALID OPTION");
                delay_s(1);

                DisplayMenu();
                break;
        }
    }
}

/* TIME SETTINGS */
void SetTimeSettings(void)
{
    s32 hour = 0, min = 0, sec = 0;
    u8 lastkey = 0;

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER HOURS:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&hour, &lastkey, 2);

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER MIN:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&min, &lastkey, 2);

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER SECONDS:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&sec, &lastkey, 2);

    if (hour <= 23 && min <= 59 && sec <= 59)
    {
        SetRTCTimeInfo(hour, min, sec);

        CmdLCD(CLEAR_LCD);
        StrLCD("TIME UPDATED");
        delay_s(1);
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID TIME");
        delay_s(1);
    }
}

/* DATE SETTINGS */
void SetDateSettings(void)
{
    s32 date, month, year, day;
    u8 lastkey = 0;

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER DATE:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&date, &lastkey, 2);

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER MONTH:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&month, &lastkey, 2);

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER YEAR:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&year, &lastkey, 4);

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER DAY:");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("0-SUN 6-SAT");
    ReadNum2(&day, &lastkey, 1);

    CmdLCD(CLEAR_LCD);

    if (date >= 1 && date <= 32 &&
        month >= 1 && month <= 12 &&
        year >= 2000 && year <= 2099 &&
        day >= 0 && day <= 6)
    {
        SetRTCDateInfo(date, month, year);
        SetRTCDay(day);

        CmdLCD(CLEAR_LCD);
        StrLCD("DATE UPDATED");
        delay_s(1);
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID DATE:");
        delay_s(1);
    }
}

/* LIGHT ON TIME SETTINGS */
void SetLightOnTime(void)
{
    u8 lastkey = 0;

    CmdLCD(CLEAR_LCD);
    StrLCD("ON HOUR:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&light_on_hour, &lastkey, 2);

    CmdLCD(CLEAR_LCD);
    StrLCD("ON MINUTES:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&light_on_min, &lastkey, 2);

    if (light_on_hour <= 23 && light_on_min <= 59)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("ON TIME UPDATED");
        delay_s(1);
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID TIME");
        delay_s(1);
    }
}

/* LIGHT OFF TIME SETTINGS */
void SetLightOffTime(void)
{
    u8 lastkey = 0;

    CmdLCD(CLEAR_LCD);
    StrLCD("OFF HOUR:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&light_off_hour, &lastkey, 2);

    CmdLCD(CLEAR_LCD);
    StrLCD("OFF MINUTES:");
    CmdLCD(GOTO_LINE2_POS0);
    ReadNum2(&light_off_min, &lastkey, 2);

    if (light_off_hour <= 23 && light_off_min <= 59)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("OFF TIME UPDATED");
        delay_s(1);
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID TIME");
        delay_s(1);
    }
}

