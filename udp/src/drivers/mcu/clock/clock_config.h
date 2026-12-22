#ifndef DRIVERS_CLOCK_CONFIG_H
#define DRIVERS_CLOCK_CONFIG_H

/* External crystal connected to X1/X2. */
#define CLOCK_XTAL_FREQ_HZ                 30000000UL

/* F28335 PLL: 30 MHz * 10 / 2 = 150 MHz, the maximum SYSCLKOUT. */
#define CLOCK_PLL_MULTIPLIER               10U
#define CLOCK_PLL_DIVSEL_REG_VALUE         2U
#define CLOCK_SYSCLKOUT_DIVIDER            2U
#define CLOCK_SYSCLKOUT_HZ                 (CLOCK_XTAL_FREQ_HZ * CLOCK_PLL_MULTIPLIER / CLOCK_SYSCLKOUT_DIVIDER)

/* High-speed clock: 150 MHz / 6 = 25 MHz. Low-speed clock: 150 MHz / 2 = 75 MHz. */
#define CLOCK_HISPCP_VALUE                 3U
#define CLOCK_LOSPCP_VALUE                 1U
#define CLOCK_HISPCLK_DIVIDER              ((CLOCK_HISPCP_VALUE == 0U) ? 1UL : (2UL * CLOCK_HISPCP_VALUE))
#define CLOCK_LOSPCLK_DIVIDER              ((CLOCK_LOSPCP_VALUE == 0U) ? 1UL : (2UL * CLOCK_LOSPCP_VALUE))
#define CLOCK_HSPCLK_HZ                    (CLOCK_SYSCLKOUT_HZ / CLOCK_HISPCLK_DIVIDER)
#define CLOCK_LSPCLK_HZ                    (CLOCK_SYSCLKOUT_HZ / CLOCK_LOSPCLK_DIVIDER)

/* Flash wait states from TI's F28335 150 MHz initialization sequence. */
#define CLOCK_FLASH_PIPE_ENABLE            1U
#define CLOCK_FLASH_PAGE_WAIT_STATES       5U
#define CLOCK_FLASH_RANDOM_WAIT_STATES     5U
#define CLOCK_FLASH_OTP_WAIT_STATES        8U
#define CLOCK_FLASH_STANDBY_WAIT_STATES    0x01FFU
#define CLOCK_FLASH_ACTIVE_WAIT_STATES     0x01FFU

#define CLOCK_ADC_CLOCK_ENABLE             1U
#define CLOCK_SPIA_CLOCK_ENABLE            1U
#define CLOCK_EPWM1_CLOCK_ENABLE           1U
#define CLOCK_GPIO_INPUT_CLOCK_ENABLE      1U

#define CLOCK_PLL_LOCK_TIMEOUT_LOOPS       1000000UL

/* TI delay loop: one iteration takes five SYSCLKOUT cycles and adds nine overhead cycles. */
#define CLOCK_DELAY_CYCLES_PER_US          (CLOCK_SYSCLKOUT_HZ / 1000000UL)
#define CLOCK_DELAY_LOOP_OVERHEAD_CYCLES   9UL
#define CLOCK_DELAY_CYCLES_PER_LOOP        5UL
#define CLOCK_DELAY_LOOPS_PER_US           ((CLOCK_DELAY_CYCLES_PER_US - CLOCK_DELAY_LOOP_OVERHEAD_CYCLES) / CLOCK_DELAY_CYCLES_PER_LOOP)

#if (CLOCK_SYSCLKOUT_HZ > 150000000UL)
#error "F28335 SYSCLKOUT must not exceed 150 MHz."
#endif

#endif /* DRIVERS_CLOCK_CONFIG_H */
