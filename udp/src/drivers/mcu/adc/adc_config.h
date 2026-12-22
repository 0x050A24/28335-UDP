#ifndef DRIVERS_ADC_CONFIG_H
#define DRIVERS_ADC_CONFIG_H

#define ADC_CHANNEL_A0                  0U
#define ADC_CHANNEL_A1                  1U
#define ADC_CHANNEL_A2                  2U
#define ADC_CHANNEL_A3                  3U
#define ADC_CHANNEL_A4                  4U
#define ADC_CHANNEL_A5                  5U
#define ADC_CHANNEL_A6                  6U
#define ADC_CHANNEL_A7                  7U
#define ADC_CHANNEL_B0                  8U
#define ADC_CHANNEL_B1                  9U
#define ADC_CHANNEL_B2                  10U
#define ADC_CHANNEL_B3                  11U
#define ADC_CHANNEL_B4                  12U
#define ADC_CHANNEL_B5                  13U
#define ADC_CHANNEL_B6                  14U
#define ADC_CHANNEL_B7                  15U

/*
 * TODO(HARDWARE PLACEHOLDER): Replace this list with the actual ADC inputs.
 * SEQ1 supports 1..8 channels. Order in this list is the order in
 * AdcRegs.ADCRESULT0..ADCRESULT(N-1) and adc_get_latest().
 */
#define ADC_CONFIG_CHANNEL_LIST         { ADC_CHANNEL_A0 }

/* ADCCLK = HSPCLK / (2 * ADCCLKPS). Default: 25 MHz / 2 = 12.5 MHz. */
#define ADC_ADCCLKPS_VALUE              1U
#define ADC_CORE_CLOCK_PRESCALER        0U

/* Acquisition window = ACQ_PS + 1 ADCCLK cycles. */
#define ADC_ACQ_PS_VALUE                15U
#define ADC_SEQ_CASCADED_VALUE          0U
#define ADC_CONT_RUN_VALUE              0U
#define ADC_POWER_UP_DELAY_US           5000UL

#if (ADC_ADCCLKPS_VALUE > 15U)
#error "ADC_ADCCLKPS_VALUE must fit the ADCTRL3.ADCCLKPS field."
#endif
#if (ADC_ACQ_PS_VALUE > 15U)
#error "ADC_ACQ_PS_VALUE must fit the ADCTRL1.ACQ_PS field."
#endif

#endif /* DRIVERS_ADC_CONFIG_H */
