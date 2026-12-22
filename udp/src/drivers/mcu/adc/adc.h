#ifndef DRIVERS_ADC_H
#define DRIVERS_ADC_H

#include "DSP2833x_Device.h"
#include "src/common/common_status.h"

/* Responsibility: ePWM-triggered ADC sequencing and ADC ISR result publication. */
common_status_t adc_init(void);
common_status_t adc_get_latest(Uint16 *values);
Uint16 adc_get_channel_count(void);

#endif /* DRIVERS_ADC_H */
