
#ifndef RTC_DEFINES_H
#define RTC_DEFINES_H

/* Processor clock configuration */
#define FOSC        12000000
#define CCLK        (FOSC * 5)
#define PCLK        (CCLK / 4)

/* RTC prescaler configuration */
#define PREINT_VAL  ((int)((PCLK / 32768) - 1))
#define PREFRAC_VAL (PCLK - ((PREINT_VAL + 1) * 32768))

/* RTC control register configuration */
#define RTC_ENABLE  (1 << 0)
#define RTC_RESET   (1 << 1)
#define RTC_CLKSRC  (1 << 4)

/* Processor selection */
#define LPC2129     0
#define LPC2148     1
#define CPU         LPC2148

/* Weekday declaration */
extern char week[][4];

enum days
{
    SUN,
    MON,
    TUE,
    WED,
    THU,
    FRI,
    SAT
};

#endif /* RTC_DEFINES_H */

