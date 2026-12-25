
#include <LPC21xx.h>
#include "types.h"
#include "plcd_defines.h"
#include "plcd.h"
#include "defines.h"
#include "delay.h"

/* Write command/data to LCD in 4-bit or 8-bit mode */
void WriteLCD(u8 dat)
{
#if (LCD_MODE == 8)

    WRITEBYTE(IOPIN0, LCD_DATA, dat);

    IOCLR0 = 1 << LCD_RW;
    IOSET0 = 1 << LCD_EN;

    delay_us(1);

    IOCLR0 = 1 << LCD_EN;
    delay_ms(2);

#endif

#if (LCD_MODE == 4)

    IOCLR0 = 1 << LCD_RW;

    /* Send upper nibble */
    WRITENIBBLE(IOPIN0, LCD_DATA + 4, (dat >> 4));

    IOSET0 = 1 << LCD_EN;
    IOCLR0 = 1 << LCD_EN;

    /* Send lower nibble */
    WRITENIBBLE(IOPIN0, LCD_DATA + 4, (dat & 15));

    IOSET0 = 1 << LCD_EN;

    delay_us(1);

    IOCLR0 = 1 << LCD_EN;
    delay_ms(2);

#endif
}

/* Send command to LCD */
void CmdLCD(u8 cmd)
{
    IOCLR0 = 1 << LCD_RS;
    WriteLCD(cmd);
}

/* Send character data to LCD */
void CharLCD(u8 asciival)
{
    IOSET0 = 1 << LCD_RS;
    WriteLCD(asciival);
}

/* Initialize LCD */
void InitLCD(void)
{
    IODIR0 |= ((0XFF << LCD_DATA) |
               (1 << LCD_RS) |
               (1 << LCD_RW) |
               (1 << LCD_EN));

#if (LCD_MODE == 8)

    delay_ms(15);

    CmdLCD(0X30);
    delay_ms(4);

    delay_us(100);

    CmdLCD(0X30);
    delay_ms(100);

    CmdLCD(MODE_8BIT_2LINE);
    CmdLCD(DSP_ON_CUR_OFF);
    CmdLCD(CLEAR_LCD);
    CmdLCD(SHIFT_CUR_RIGHT);

#endif

#if (LCD_MODE == 4)

    delay_ms(15);

    CmdLCD(0X03);
    delay_ms(4);

    delay_us(100);

    CmdLCD(0X03);
    delay_us(100);

    CmdLCD(0X03);
    CmdLCD(0X02);

    CmdLCD(MODE_4BIT_2LINE);
    CmdLCD(DSP_ON_CUR_OFF);
    CmdLCD(CLEAR_LCD);
    CmdLCD(SHIFT_CUR_RIGHT);

#endif
}

/* Display a string on LCD */
void StrLCD(s8 *s)
{
    while (*s)
    {
        CharLCD(*s++);
    }
}

/* Display unsigned 32-bit integer on LCD */
void u32LCD(u32 n)
{
    u8 a[10];
    s32 i = 0;

    if (n == 0)
    {
        CharLCD('0');
    }
    else
    {
        while (n > 0)
        {
            a[i] = (n % 10) + 48;
            n /= 10;
            i++;
        }

        for (--i; i >= 0; i--)
        {
            CharLCD(a[i]);
        }
    }
}

/* Display signed 32-bit integer on LCD */
void s32LCD(s32 sn)
{
    if (sn < 0)
    {
        CharLCD('-');
        sn = -sn;
    }

    u32LCD(sn);
}

/* Display floating-point value on LCD */
void f32LCD(f32 fn, u8 ndp)
{
    u32 n, i;

    if (fn < 0.0)
    {
        CharLCD('-');
        fn = -fn;
    }

    n = fn;
    u32LCD(n);

    CharLCD('.');

    for (i = 0; i < ndp; i++)
    {
        fn = (fn - n) * 10;
        n = fn;
        CharLCD(n + 48);
    }
}

/* Write custom character pattern into LCD CGRAM */
void BuildCGRAM(u8 *p, u8 nbytes)
{
    u32 i;

    CmdLCD(GOTO_CGRAM_START);

    IOSET0 = 1 << LCD_RS;
    IOCLR0 = 1 << LCD_RW;

    for (i = 0; i < nbytes; i++)
    {
        WriteLCD(p[i]);
    }

    CmdLCD(GOTO_LINE1_POS0);
}

/* Display project menu */
void DisplayMenu(void)
{
    CmdLCD(CLEAR_LCD);

    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("1.TIME 2.DATE");

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("3.ON 4.OFF");
}

