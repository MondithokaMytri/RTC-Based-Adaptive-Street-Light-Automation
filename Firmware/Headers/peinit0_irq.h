
#ifndef INTERRUPT_H
#define INTERRUPT_H

#include <LPC21xx.h>

/* Initialize External Interrupt 0 */
void Init_EINT0(void);

/* External Interrupt 0 ISR */
void eint0_isr(void) __irq;

#endif /* INTERRUPT_H */

