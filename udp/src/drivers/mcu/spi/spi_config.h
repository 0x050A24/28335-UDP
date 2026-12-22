#ifndef DRIVERS_SPI_CONFIG_H
#define DRIVERS_SPI_CONFIG_H

#include "src/drivers/mcu/clock/clock_config.h"

/*
 * SPI-A clock = LSPCLK / SPI_BAUD_RATE_DIVIDER.
 * Default: 75 MHz / 6 = 12.5 MHz, a conservative W5500 bring-up clock.
 */
#define SPI_BAUD_RATE_DIVIDER           6UL
#define SPI_CLOCK_HZ                    (CLOCK_LSPCLK_HZ / SPI_BAUD_RATE_DIVIDER)

/* W5500 supports SPI mode 0 (CPOL=0, CPHA=0) and mode 3 (CPOL=1, CPHA=1). */
#define SPI_CLOCK_POLARITY              0U
#define SPI_CLOCK_PHASE                 0U

#define SPI_LOOPBACK_ENABLE             0U
#define SPI_EMULATION_FREE_RUN          1U
#define SPI_POLL_TIMEOUT_LOOPS          50000UL

#if (SPI_BAUD_RATE_DIVIDER < 2UL) || (SPI_BAUD_RATE_DIVIDER > 128UL)
#error "SPI_BAUD_RATE_DIVIDER must be in the range 2..128."
#endif
#if SPI_CLOCK_POLARITY != SPI_CLOCK_PHASE
#error "W5500 requires SPI mode 0 or mode 3."
#endif

#endif /* DRIVERS_SPI_CONFIG_H */
