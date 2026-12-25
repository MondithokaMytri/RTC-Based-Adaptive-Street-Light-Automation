
#include "types.h"
#include "kpm_defines.h"
#include <LPC21xx.h>
#include "defines.h"
#include "plcd.h"
#include "plcd_defines.h"
#include "delay.h"

/* Keypad lookup table */
u8 KpmLUT[4][4] =
{
    {1, 2, 3, 10},
    {4, 5, 6, 11},
    {7, 8, 9, 12},
    {14, 0, 15, 13}
};

/* Initialize keypad row pins */
void InitKPM(void)
{
    WRITENIBBLE(IODIR1, ROW0, 15);
}

/* Check whether any keypad column is pressed */
u8 ColScan(void)
{
    u8 t;

    t = (READNIBBLE(IOPIN1, COL0) < 15) ? 0 : 1;

    return t;
}

/* Identify the pressed keypad row */
u8 RowCheck(void)
{
    u8 r;

    for (r = 0; r < 4; r++)
    {
        WRITENIBBLE(IOPIN1, ROW0, ~(1 << r));

        if (!ColScan())
            break;
    }

    WRITENIBBLE(IOPIN1, ROW0, 0);

    return r;
}

/* Identify the pressed keypad column */
u8 ColCheck(void)
{
    u8 c;

    for (c = 0; c < 4; c++)
    {
        if (READBIT(IOPIN1, COL0 + c) == 0)
            break;
    }

    return c;
}

/* Scan keypad and return the corresponding key value */
u8 KeyScan(void)
{
    u8 r, c, KeyV;

    while (ColScan());

    r = RowCheck();
    c = ColCheck();

    KeyV = KpmLUT[r][c];

    return KeyV;
}

/* Read a fixed number of numeric digits */
void ReadNum2(s32 *num, u8 *lastKey, u8 digits)
{
    u8 count = 0;

    *num = 0;

    while (count < digits)
    {
        *lastKey = KeyScan();

        if (*lastKey <= 9)
        {
            *num = (*num * 10) + (*lastKey);

            CmdLCD(GOTO_LINE2_POS0);
            u32LCD(*num);

            count++;

            delay_ms(300);
        }
        else if (*lastKey == 14)
        {
            *num = 0;
            count = 0;

            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("     ");

            CmdLCD(GOTO_LINE2_POS0);

            delay_ms(200);
        }
    }
}

