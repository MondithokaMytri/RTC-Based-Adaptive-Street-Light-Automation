
#ifndef PADC_DEFINES_H
#define PADC_DEFINES_H

/* Processor clock configuration */
#define FOSC       12000000
#define CCLK       (FOSC * 5)
#define PCLK       (CCLK / 4)

/* ADC clock configuration */
#define ADC_CLK    3000000
#define CLKDIV_BITS 8
#define PDN_BIT    21

/* ADC conversion configuration */
#define ADC_CONV_START_BIT 24
#define CLKDIV_VAL ((PCLK / ADC_CLK) - 1)
#define DIGITAL_DATA_BITS 6
#define DONE_BIT   31

/* ADC channel pin function selection */
#define AIN0_FUNC  0X00400000
#define AIN1_FUNC  0X01000000
#define AIN2_FUNC  0X04000000
#define AIN3_FUNC  0X10000000

#define AIN_CHN0   0

#endif /* PADC_DEFINES_H */

