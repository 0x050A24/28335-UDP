#ifndef DRIVERS_CLOCK_H
#define DRIVERS_CLOCK_H

#include "DSP2833x_Device.h"
#include "src/common/common_status.h"

/* Responsibility: F28335 PLL, peripheral clocks, flash timing, and calibrated delays. */
common_status_t clock_init(void);
void clock_delay_us(Uint32 microseconds);

#endif /* DRIVERS_CLOCK_H */
