
#include <LPC214x.h>
#include "rtc.h"
#include "rtc_defines.h"
#include "plcd.h"
#include "plcd_defines.h"

/* Weekday names */
char week[][4] =
{
    "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"
};

/* Initialize RTC peripheral */
void RTC_Init(void)
{
    CCR = RTC_RESET;

    #if (CPU == LPC2129)

        PREINT = PREINT_VAL;
        PREFRAC = PREFRAC_VAL;
        CCR = RTC_ENABLE;

    #elif (CPU == LPC2148)

        CCR = RTC_ENABLE | RTC_CLKSRC;

    #endif
}

/* Read current RTC time */
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    *hour = HOUR;
    *minute = MIN;
    *second = SEC;
}

/* Display RTC time on LCD */
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    CmdLCD(GOTO_LINE1_POS0);

    CharLCD((hour / 10) + 48);
    CharLCD((hour % 10) + 48);
    CharLCD(':');

    CharLCD((minute / 10) + 0x30);
    CharLCD((minute % 10) + 0x30);
    CharLCD(':');

    CharLCD((second / 10) + '0');
    CharLCD((second % 10) + '0');
}

/* Read current RTC date */
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    *date = DOM;
    *month = MONTH;
    *year = YEAR;
}

/* Display RTC date on LCD */
void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    CmdLCD(GOTO_LINE2_POS0);

    CharLCD((date / 10) + 48);
    CharLCD((date % 10) + 48);
    CharLCD('/');

    CharLCD((month / 10) + 0x30);
    CharLCD((month % 10) + 0x30);
    CharLCD('/');

    u32LCD(year);
}

/* Set RTC time */
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    HOUR = hour;
    MIN = minute;
    SEC = second;
}

/* Set RTC date */
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    DOM = date;
    MONTH = month;
    YEAR = year;
}

/* Read current weekday */
void GetRTCDay(s32 *day)
{
    *day = DOW;
}

/* Display weekday on LCD */
void DisplayRTCDay(u32 day)
{
    CmdLCD(GOTO_LINE2_POS0 + 11);
    StrLCD(week[day]);
}

/* Set RTC weekday */
void SetRTCDay(u32 day)
{
    DOW = day;
}

