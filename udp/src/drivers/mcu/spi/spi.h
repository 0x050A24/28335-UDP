#ifndef DRIVERS_SPI_H
#define DRIVERS_SPI_H

#include "DSP2833x_Device.h"
#include "src/common/common_status.h"

/* Responsibility: polled F28335 SPI-A byte transfers and bus ownership. */
common_status_t spi_init(void);
common_status_t spi_begin_transaction(void);
common_status_t spi_transfer_byte(Uint16 tx_data, Uint16 *rx_data);
common_status_t spi_end_transaction(void);
common_status_t spi_transfer_block(const Uint16 *tx_data, Uint16 *rx_data, Uint16 length);

#endif /* DRIVERS_SPI_H */
