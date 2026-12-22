#include "DSP2833x_Device.h"
#include "src/drivers/mcu/spi/spi.h"
#include "src/drivers/mcu/spi/spi_config.h"

static volatile Uint16 spi_transaction_active = 0U;

common_status_t spi_init(void)
{
    spi_transaction_active = 0U;

    SpiaRegs.SPICCR.bit.SPISWRESET = 0U;

    /* Hold the legacy FIFO logic in reset; byte polling is deterministic for bring-up. */
    SpiaRegs.SPIFFTX.all = 0x8000U;
    SpiaRegs.SPIFFRX.all = 0x0000U;
    SpiaRegs.SPIFFCT.all = 0x0000U;

    SpiaRegs.SPICCR.bit.SPICHAR = 7U;                         /* 8-bit character */
    SpiaRegs.SPICCR.bit.SPILBK = SPI_LOOPBACK_ENABLE;
    SpiaRegs.SPICCR.bit.CLKPOLARITY = SPI_CLOCK_POLARITY;

    SpiaRegs.SPICTL.bit.SPIINTENA = 0U;
    SpiaRegs.SPICTL.bit.TALK = 1U;
    SpiaRegs.SPICTL.bit.MASTER_SLAVE = 1U;
    SpiaRegs.SPICTL.bit.CLK_PHASE = SPI_CLOCK_PHASE;
    SpiaRegs.SPICTL.bit.OVERRUNINTENA = 0U;

    SpiaRegs.SPIBRR = (Uint16)(SPI_BAUD_RATE_DIVIDER - 1UL);
    SpiaRegs.SPIPRI.bit.FREE = SPI_EMULATION_FREE_RUN;
    SpiaRegs.SPISTS.all = 0x0000U;
    SpiaRegs.SPICCR.bit.SPISWRESET = 1U;

    return COMMON_STATUS_OK;
}

common_status_t spi_begin_transaction(void)
{
    if (spi_transaction_active != 0U)
    {
        return COMMON_STATUS_BUSY;
    }

    spi_transaction_active = 1U;
    return COMMON_STATUS_OK;
}

common_status_t spi_end_transaction(void)
{
    if (spi_transaction_active == 0U)
    {
        return COMMON_STATUS_NOT_READY;
    }

    spi_transaction_active = 0U;
    return COMMON_STATUS_OK;
}

common_status_t spi_transfer_byte(Uint16 tx_data, Uint16 *rx_data)
{
    Uint32 timeout;
    Uint16 received;

    if (spi_transaction_active == 0U)
    {
        return COMMON_STATUS_NOT_READY;
    }

    SpiaRegs.SPITXBUF = tx_data & 0x00FFU;

    for (timeout = SPI_POLL_TIMEOUT_LOOPS; timeout > 0UL; timeout--)
    {
        if (SpiaRegs.SPISTS.bit.INT_FLAG != 0U)
        {
            received = SpiaRegs.SPIRXBUF & 0x00FFU;
            if (rx_data != (Uint16 *)0)
            {
                *rx_data = received;
            }
            return COMMON_STATUS_OK;
        }
    }

    /* Reading SPIRXBUF clears the stale completion flag before the next attempt. */
    (void)SpiaRegs.SPIRXBUF;
    return COMMON_STATUS_TIMEOUT;
}

common_status_t spi_transfer_block(const Uint16 *tx_data, Uint16 *rx_data, Uint16 length)
{
    common_status_t status;
    Uint16 index;
    Uint16 tx_value;
    Uint16 rx_value;

    if ((length == 0U) || ((tx_data == (const Uint16 *)0) && (rx_data == (Uint16 *)0)))
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = spi_begin_transaction();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    for (index = 0U; index < length; index++)
    {
        tx_value = (tx_data != (const Uint16 *)0) ? tx_data[index] : 0U;
        status = spi_transfer_byte(tx_value, &rx_value);
        if (status != COMMON_STATUS_OK)
        {
            (void)spi_end_transaction();
            return status;
        }
        if (rx_data != (Uint16 *)0)
        {
            rx_data[index] = rx_value;
        }
    }

    return spi_end_transaction();
}
