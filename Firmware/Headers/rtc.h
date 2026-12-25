
#ifndef RTC_H
#define RTC_H

#include "types.h"

/* RTC initialization */
void RTC_Init(void);

/* Read RTC time */
void GetRTCTimeInfo(s32 *, s32 *, s32 *);

/* Display RTC time */
void DisplayRTCTime(u32, u32, u32);

/* Read RTC date */
void GetRTCDateInfo(s32 *, s32 *, s32 *);

/* Display RTC date */
void DisplayRTCDate(u32, u32, u32);

/* Set RTC time */
void SetRTCTimeInfo(u32, u32, u32);

/* Set RTC date */
void SetRTCDateInfo(u32, u32, u32);

/* Read, display, and set weekday */
void GetRTCDay(s32 *);
void DisplayRTCDay(u32);
void SetRTCDay(u32);

#endif /* RTC_H */

