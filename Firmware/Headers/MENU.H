
#ifndef MENU_H
#define MENU_H

#include "types.h"

/* Menu handling */
void HandleMenu(void);

/* Numeric input declaration */
s32 ReadDigits(u8 count);

/* RTC time and date settings */
void SetTimeSettings(void);
void SetDateSettings(void);

/* Streetlight timing settings */
void SetLightOnTime(void);
void SetLightOffTime(void);

/* Configured streetlight ON/OFF timings */
extern s32 light_on_hour;
extern s32 light_on_min;
extern s32 light_off_hour;
extern s32 light_off_min;

/* Menu activity status */
extern u32 menu_active;

#endif /* MENU_H */

