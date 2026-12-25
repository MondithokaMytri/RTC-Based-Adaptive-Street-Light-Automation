
#include <LPC21xx.h>
#include "types.h"
#include "peinit0_irq.h"
#include "peinit0_irq_defines.h"

/* Menu flag declared in main1.c */
extern volatile u32 menu_flag;

/* External Interrupt 0 ISR declaration */
void eint0_isr(void) __irq;

/* Initialize External Interrupt 0 */
void Init_EINT0(void)
{
    PINSEL0 &= ~(3 << (EINT0_PIN_0_1 * 2));
    PINSEL0 |= EINT0_PIN_FUNC;

    /* Configure VIC for EINT0 */
    VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;
    VICVectAddr0 = (unsigned)eint0_isr;

    VICIntEnable = 1 << EINT0_VIC_CHNO;

    /* Configure falling-edge triggered interrupt */
    EXTINT = 0;
    EXTMODE |= (1 << 0);
    EXTPOLAR = 0;
}

/* External Interrupt 0 Interrupt Service Routine */
void eint0_isr(void) __irq
{
    menu_flag = 1;

    EXTINT = 1 << 0;
    VICVectAddr = 0;
}

