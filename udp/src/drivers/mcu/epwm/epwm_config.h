#ifndef DRIVERS_EPWM_CONFIG_H
#define DRIVERS_EPWM_CONFIG_H

#include "src/drivers/mcu/clock/clock_config.h"

/* ePWM1 runs in up-down count mode. One complete up-down cycle is one PWM period. */
#define EPWM1_PWM_FREQUENCY_HZ          1500UL
#define EPWM1_TIME_BASE_DIVIDER         1UL
#define EPWM1_PERIOD_COUNTS             (CLOCK_SYSCLKOUT_HZ / (2UL * EPWM1_TIME_BASE_DIVIDER * EPWM1_PWM_FREQUENCY_HZ))

#define EPWM1_DEADTIME_COUNTS           75U

/* Initial centered pulse width in 0.1 percent units (500 = 50.0 percent). */
#define EPWM1_INITIAL_DUTY_PERMILLE     0U

/* Hardware event chosen for ADC SOCA. Values follow EPWM ETSEL.SOCASEL. */
#define EPWM1_SOCA_ON_COUNTER_ZERO      1U
#define EPWM1_SOCA_ON_COUNTER_PERIOD    2U
#define EPWM1_SOCA_ON_COMPARE_A_UP      4U
#define EPWM1_SOCA_ON_COMPARE_A_DOWN    5U
#define EPWM1_SOCA_EVENT_SELECT         EPWM1_SOCA_ON_COUNTER_ZERO

#if (EPWM1_PERIOD_COUNTS == 0UL) || (EPWM1_PERIOD_COUNTS > 65535UL)
#error "EPWM1_PERIOD_COUNTS must fit in the 16-bit TBPRD register."
#endif
#if (EPWM1_INITIAL_DUTY_PERMILLE > 1000U)
#error "EPWM1_INITIAL_DUTY_PERMILLE must be in the range 0..1000."
#endif

#endif /* DRIVERS_EPWM_CONFIG_H */
