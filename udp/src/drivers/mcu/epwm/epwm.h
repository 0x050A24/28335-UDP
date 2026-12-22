#ifndef DRIVERS_EPWM_H
#define DRIVERS_EPWM_H

#include "DSP2833x_Device.h"
#include "src/common/common_status.h"

/* Responsibility: ePWM1 up-down time base and ADC SOCA trigger generation. */
common_status_t epwm1_init(void);
common_status_t epwm1_set_duty_permille(Uint16 duty_permille);
void epwm1_start(void);

#endif /* DRIVERS_EPWM_H */
