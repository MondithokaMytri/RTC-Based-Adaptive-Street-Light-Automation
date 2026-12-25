
#ifndef KPM_H
#define KPM_H

#include "types.h"

/* Keypad initialization */
void InitKPM(void);

/* Keypad scanning functions */
u8 ColScan(void);
u8 RowCheck(void);
u8 ColCheck(void);
u8 KeyScan(void);

/* Numeric input function */
// u32 ReadNum(void);
void ReadNum2(s32 *, u8 *, u8);

#endif /* KPM_H */

