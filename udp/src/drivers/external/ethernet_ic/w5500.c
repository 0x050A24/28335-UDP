#include "DSP2833x_Device.h"
#include "src/bsp/board_config/board_config.h"
#include "w5500.h"
#include "w5500_config.h"
#include "w5500_regs.h"
#include "src/drivers/mcu/clock/clock.h"
#include "src/drivers/mcu/gpio/gpio.h"
#include "src/drivers/mcu/spi/spi.h"

static const gpio_pin_t w5500_cs_pin = BOARD_W5500_CS_PIN;
static const gpio_pin_t w5500_rst_pin = BOARD_W5500_RST_PIN;

static const Uint16 w5500_mac_address[6] =
{
    W5500_LOCAL_MAC_OCTET_0, W5500_LOCAL_MAC_OCTET_1, W5500_LOCAL_MAC_OCTET_2,
    W5500_LOCAL_MAC_OCTET_3, W5500_LOCAL_MAC_OCTET_4, W5500_LOCAL_MAC_OCTET_5
};
static const Uint16 w5500_local_ip[4] =
{
    W5500_LOCAL_IP_OCTET_0, W5500_LOCAL_IP_OCTET_1,
    W5500_LOCAL_IP_OCTET_2, W5500_LOCAL_IP_OCTET_3
};
static const Uint16 w5500_subnet_mask[4] =
{
    W5500_SUBNET_MASK_OCTET_0, W5500_SUBNET_MASK_OCTET_1,
    W5500_SUBNET_MASK_OCTET_2, W5500_SUBNET_MASK_OCTET_3
};
static const Uint16 w5500_gateway_ip[4] =
{
    W5500_GATEWAY_IP_OCTET_0, W5500_GATEWAY_IP_OCTET_1,
    W5500_GATEWAY_IP_OCTET_2, W5500_GATEWAY_IP_OCTET_3
};
static const Uint16 w5500_default_peer_ip[4] =
{
    W5500_DEFAULT_PEER_IP_OCTET_0, W5500_DEFAULT_PEER_IP_OCTET_1,
    W5500_DEFAULT_PEER_IP_OCTET_2, W5500_DEFAULT_PEER_IP_OCTET_3
};

static const Uint16 w5500_rx_buffer_sizes[W5500_SOCKET_COUNT] =
{
    W5500_SOCKET0_RX_BUFFER_SIZE_KB, W5500_SOCKET1_RX_BUFFER_SIZE_KB,
    W5500_SOCKET2_RX_BUFFER_SIZE_KB, W5500_SOCKET3_RX_BUFFER_SIZE_KB,
    W5500_SOCKET4_RX_BUFFER_SIZE_KB, W5500_SOCKET5_RX_BUFFER_SIZE_KB,
    W5500_SOCKET6_RX_BUFFER_SIZE_KB, W5500_SOCKET7_RX_BUFFER_SIZE_KB
};
static const Uint16 w5500_tx_buffer_sizes[W5500_SOCKET_COUNT] =
{
    W5500_SOCKET0_TX_BUFFER_SIZE_KB, W5500_SOCKET1_TX_BUFFER_SIZE_KB,
    W5500_SOCKET2_TX_BUFFER_SIZE_KB, W5500_SOCKET3_TX_BUFFER_SIZE_KB,
    W5500_SOCKET4_TX_BUFFER_SIZE_KB, W5500_SOCKET5_TX_BUFFER_SIZE_KB,
    W5500_SOCKET6_TX_BUFFER_SIZE_KB, W5500_SOCKET7_TX_BUFFER_SIZE_KB
};

static common_status_t w5500_spi_transfer(Uint16 block,
                                          Uint16 offset,
                                          Uint16 write_access,
                                          const Uint16 *write_data,
                                          Uint16 *read_data,
                                          Uint16 length);
static common_status_t w5500_read_bytes(Uint16 block, Uint16 offset, Uint16 *data, Uint16 length);
static common_status_t w5500_write_bytes(Uint16 block, Uint16 offset, const Uint16 *data, Uint16 length);
static common_status_t w5500_read8(Uint16 block, Uint16 offset, Uint16 *value);
static common_status_t w5500_write8(Uint16 block, Uint16 offset, Uint16 value);
static common_status_t w5500_read16(Uint16 block, Uint16 offset, Uint16 *value);
static common_status_t w5500_write16(Uint16 block, Uint16 offset, Uint16 value);
static common_status_t w5500_read16_stable(Uint16 block, Uint16 offset, Uint16 *value);
static common_status_t w5500_wait_bits_clear(Uint16 block, Uint16 offset, Uint16 mask);
static common_status_t w5500_wait_value(Uint16 block, Uint16 offset, Uint16 expected);
static common_status_t w5500_hardware_reset(void);
static common_status_t w5500_software_reset(void);
static common_status_t w5500_configure_common_registers(void);
static common_status_t w5500_configure_phy(void);
static common_status_t w5500_configure_socket_buffers(void);
static common_status_t w5500_issue_command(Uint16 socket, Uint16 command);
static common_status_t w5500_wait_socket_state(Uint16 socket, Uint16 expected_status);
static common_status_t w5500_validate_socket(Uint16 socket, Uint16 *socket_block);
static Uint16 w5500_protocol_to_mode(w5500_protocol_t protocol);
static Uint16 w5500_protocol_open_status(w5500_protocol_t protocol);
static Uint16 w5500_is_valid_buffer_size(Uint16 size_kb);

common_status_t w5500_init(void)
{
    common_status_t status;

    status = w5500_hardware_reset();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_software_reset();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_configure_common_registers();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_configure_phy();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_configure_socket_buffers();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_open_socket(W5500_DEFAULT_SOCKET_INDEX,
                               W5500_DEFAULT_PROTOCOL,
                               W5500_DEFAULT_LOCAL_PORT);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    if (W5500_DEFAULT_PROTOCOL == W5500_PROTOCOL_UDP)
    {
        status = w5500_set_socket_peer(W5500_DEFAULT_SOCKET_INDEX,
                                       w5500_default_peer_ip,
                                       W5500_DEFAULT_PEER_PORT);
    }

    return status;
}

common_status_t w5500_get_version(Uint16 *version)
{
    if (version == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }
    return w5500_read8(W5500_BSB_COMMON, W5500_COMMON_VERSIONR, version);
}

common_status_t w5500_get_phy_config(Uint16 *phy_config)
{
    if (phy_config == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }
    return w5500_read8(W5500_BSB_COMMON, W5500_COMMON_PHYCFGR, phy_config);
}

common_status_t w5500_get_link_state(Uint16 *link_up)
{
    common_status_t status;
    Uint16 phy_config;

    if (link_up == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_read8(W5500_BSB_COMMON, W5500_COMMON_PHYCFGR, &phy_config);
    if (status == COMMON_STATUS_OK)
    {
        *link_up = ((phy_config & W5500_PHYCFGR_LINK_UP) != 0U) ? 1U : 0U;
    }
    return status;
}

common_status_t w5500_open_socket(Uint16 socket,
                                  w5500_protocol_t protocol,
                                  Uint16 local_port)
{
    common_status_t status;
    Uint16 socket_block;
    Uint16 socket_state;
    Uint16 protocol_mode;
    Uint16 target_state;

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    if ((protocol == W5500_PROTOCOL_MACRAW) && (socket != 0U))
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    protocol_mode = w5500_protocol_to_mode(protocol);
    target_state = w5500_protocol_open_status(protocol);
    if ((protocol_mode == W5500_SOCKET_MODE_CLOSED) || (target_state == W5500_SOCK_CLOSED))
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_read8(socket_block, W5500_SOCKET_SR, &socket_state);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    if (socket_state != W5500_SOCK_CLOSED)
    {
        status = w5500_close_socket(socket);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
    }

    status = w5500_write8(socket_block, W5500_SOCKET_IR, 0x00FFU);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_write8(socket_block, W5500_SOCKET_MR, protocol_mode);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write16(socket_block, W5500_SOCKET_PORT, local_port);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write8(socket_block, W5500_SOCKET_IMR, W5500_SOCKET_IR_ENABLE_MASK);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_issue_command(socket, W5500_CMD_OPEN);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    return w5500_wait_socket_state(socket, target_state);
}

common_status_t w5500_close_socket(Uint16 socket)
{
    common_status_t status;
    Uint16 socket_block;

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_issue_command(socket, W5500_CMD_CLOSE);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    return w5500_wait_socket_state(socket, W5500_SOCK_CLOSED);
}

common_status_t w5500_set_socket_peer(Uint16 socket,
                                      const Uint16 peer_ip[4],
                                      Uint16 peer_port)
{
    common_status_t status;
    Uint16 socket_block;

    if (peer_ip == (const Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_write_bytes(socket_block, W5500_SOCKET_DIPR, peer_ip, 4U);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    return w5500_write16(socket_block, W5500_SOCKET_DPORT, peer_port);
}

common_status_t w5500_get_socket_status(Uint16 socket, Uint16 *socket_status)
{
    common_status_t status;
    Uint16 socket_block;

    if (socket_status == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    return w5500_read8(socket_block, W5500_SOCKET_SR, socket_status);
}

common_status_t w5500_send(Uint16 socket, const Uint16 *data, Uint16 length)
{
    common_status_t status;
    Uint16 socket_block;
    Uint16 socket_mode;
    Uint16 socket_state;
    Uint16 free_size;
    Uint16 write_pointer;
    Uint16 socket_ir;
    Uint32 timeout;

    if ((data == (const Uint16 *)0) || (length == 0U))
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_read8(socket_block, W5500_SOCKET_MR, &socket_mode);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_read8(socket_block, W5500_SOCKET_SR, &socket_state);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    socket_mode &= W5500_SOCKET_MODE_MASK;
    if (((socket_mode == W5500_SOCKET_MODE_UDP) && (socket_state != W5500_SOCK_UDP)) ||
        ((socket_mode == W5500_SOCKET_MODE_TCP) && (socket_state != W5500_SOCK_ESTABLISHED)) ||
        ((socket_mode == W5500_SOCKET_MODE_MACRAW) && (socket_state != W5500_SOCK_MACRAW)))
    {
        return COMMON_STATUS_NOT_READY;
    }

    status = w5500_read16_stable(socket_block, W5500_SOCKET_TX_FSR, &free_size);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    if (length > free_size)
    {
        return COMMON_STATUS_BUFFER_FULL;
    }

    status = w5500_read16(socket_block, W5500_SOCKET_TX_WR, &write_pointer);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_write_bytes(W5500_BSB_SOCKET_TX(socket), write_pointer, data, length);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    write_pointer = (Uint16)(write_pointer + length);
    status = w5500_write16(socket_block, W5500_SOCKET_TX_WR, write_pointer);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_write8(socket_block,
                          W5500_SOCKET_IR,
                          (Uint16)(W5500_SOCK_IR_SEND_OK | W5500_SOCK_IR_TIMEOUT));
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_issue_command(socket, W5500_CMD_SEND);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    for (timeout = W5500_COMMAND_TIMEOUT_LOOPS; timeout > 0UL; timeout--)
    {
        status = w5500_read8(socket_block, W5500_SOCKET_IR, &socket_ir);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
        if ((socket_ir & (W5500_SOCK_IR_SEND_OK |
                          W5500_SOCK_IR_TIMEOUT |
                          W5500_SOCK_IR_DISCON)) != 0U)
        {
            status = w5500_write8(socket_block,
                                  W5500_SOCKET_IR,
                                  (Uint16)(socket_ir & (W5500_SOCK_IR_SEND_OK |
                                                        W5500_SOCK_IR_TIMEOUT |
                                                        W5500_SOCK_IR_DISCON)));
            if (status != COMMON_STATUS_OK)
            {
                return status;
            }
            if ((socket_ir & W5500_SOCK_IR_DISCON) != 0U)
            {
                return COMMON_STATUS_NOT_READY;
            }
            if ((socket_ir & W5500_SOCK_IR_TIMEOUT) != 0U)
            {
                return COMMON_STATUS_TIMEOUT;
            }
            return COMMON_STATUS_OK;
        }
    }

    return COMMON_STATUS_TIMEOUT;
}

common_status_t w5500_receive(Uint16 socket,
                              Uint16 *buffer,
                              Uint16 capacity,
                              Uint16 *received_length)
{
    common_status_t status;
    Uint16 socket_block;
    Uint16 socket_mode;
    Uint16 socket_state;
    Uint16 available_size;
    Uint16 read_pointer;

    if ((buffer == (Uint16 *)0) || (capacity == 0U) || (received_length == (Uint16 *)0))
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }
    *received_length = 0U;

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_read8(socket_block, W5500_SOCKET_MR, &socket_mode);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_read8(socket_block, W5500_SOCKET_SR, &socket_state);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    socket_mode &= W5500_SOCKET_MODE_MASK;
    if (((socket_mode == W5500_SOCKET_MODE_UDP) && (socket_state != W5500_SOCK_UDP)) ||
        ((socket_mode == W5500_SOCKET_MODE_TCP) && (socket_state != W5500_SOCK_ESTABLISHED)) ||
        ((socket_mode == W5500_SOCKET_MODE_MACRAW) && (socket_state != W5500_SOCK_MACRAW)))
    {
        return COMMON_STATUS_NOT_READY;
    }

    status = w5500_read16_stable(socket_block, W5500_SOCKET_RX_RSR, &available_size);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    if (available_size == 0U)
    {
        return COMMON_STATUS_WOULD_BLOCK;
    }
    if (available_size > capacity)
    {
        return COMMON_STATUS_BUFFER_TOO_SMALL;
    }

    status = w5500_read16(socket_block, W5500_SOCKET_RX_RD, &read_pointer);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_read_bytes(W5500_BSB_SOCKET_RX(socket),
                             read_pointer,
                             buffer,
                             available_size);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    read_pointer = (Uint16)(read_pointer + available_size);
    status = w5500_write16(socket_block, W5500_SOCKET_RX_RD, read_pointer);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_issue_command(socket, W5500_CMD_RECV);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_write8(socket_block, W5500_SOCKET_IR, W5500_SOCK_IR_RECV);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    *received_length = available_size;
    return COMMON_STATUS_OK;
}

static common_status_t w5500_spi_transfer(Uint16 block,
                                          Uint16 offset,
                                          Uint16 write_access,
                                          const Uint16 *write_data,
                                          Uint16 *read_data,
                                          Uint16 length)
{
    common_status_t status;
    Uint16 index;
    Uint16 rx_byte;
    Uint16 control_byte;

    if ((length == 0U) ||
        ((write_access != 0U) && (write_data == (const Uint16 *)0)) ||
        ((write_access == 0U) && (read_data == (Uint16 *)0)))
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = spi_begin_transaction();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    gpio_write(w5500_cs_pin, 0U);

    status = spi_transfer_byte((offset >> 8U) & 0x00FFU, (Uint16 *)0);
    if (status == COMMON_STATUS_OK)
    {
        status = spi_transfer_byte(offset & 0x00FFU, (Uint16 *)0);
    }
    if (status == COMMON_STATUS_OK)
    {
        control_byte = (Uint16)(((block & 0x001FU) << 3U) |
                                ((write_access != 0U) ? W5500_SPI_CONTROL_WRITE_BIT : 0U));
        status = spi_transfer_byte(control_byte, (Uint16 *)0);
    }

    if (status == COMMON_STATUS_OK)
    {
        for (index = 0U; index < length; index++)
        {
            rx_byte = 0U;
            if (write_access != 0U)
            {
                status = spi_transfer_byte(write_data[index] & 0x00FFU, &rx_byte);
            }
            else
            {
                status = spi_transfer_byte(0U, &rx_byte);
            }
            if (status != COMMON_STATUS_OK)
            {
                break;
            }
            if (write_access == 0U)
            {
                read_data[index] = rx_byte;
            }
        }
    }

    gpio_write(w5500_cs_pin, 1U);
    (void)spi_end_transaction();
    return status;
}

static common_status_t w5500_read_bytes(Uint16 block, Uint16 offset, Uint16 *data, Uint16 length)
{
    return w5500_spi_transfer(block, offset, 0U, (const Uint16 *)0, data, length);
}

static common_status_t w5500_write_bytes(Uint16 block, Uint16 offset, const Uint16 *data, Uint16 length)
{
    return w5500_spi_transfer(block, offset, 1U, data, (Uint16 *)0, length);
}

static common_status_t w5500_read8(Uint16 block, Uint16 offset, Uint16 *value)
{
    return w5500_read_bytes(block, offset, value, 1U);
}

static common_status_t w5500_write8(Uint16 block, Uint16 offset, Uint16 value)
{
    Uint16 byte_value;

    byte_value = value & 0x00FFU;
    return w5500_write_bytes(block, offset, &byte_value, 1U);
}

static common_status_t w5500_read16(Uint16 block, Uint16 offset, Uint16 *value)
{
    common_status_t status;
    Uint16 bytes[2];

    if (value == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_read_bytes(block, offset, bytes, 2U);
    if (status == COMMON_STATUS_OK)
    {
        *value = (Uint16)((bytes[0] << 8U) | bytes[1]);
    }
    return status;
}

static common_status_t w5500_write16(Uint16 block, Uint16 offset, Uint16 value)
{
    Uint16 bytes[2];

    bytes[0] = (Uint16)((value >> 8U) & 0x00FFU);
    bytes[1] = value & 0x00FFU;
    return w5500_write_bytes(block, offset, bytes, 2U);
}

static common_status_t w5500_read16_stable(Uint16 block, Uint16 offset, Uint16 *value)
{
    common_status_t status;
    Uint16 previous_value;
    Uint16 current_value;
    Uint16 retry;

    if (value == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    status = w5500_read16(block, offset, &previous_value);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    for (retry = 1U; retry < W5500_POINTER_READ_RETRIES; retry++)
    {
        status = w5500_read16(block, offset, &current_value);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
        if (current_value == previous_value)
        {
            *value = current_value;
            return COMMON_STATUS_OK;
        }
        previous_value = current_value;
    }

    return COMMON_STATUS_TIMEOUT;
}

static common_status_t w5500_wait_bits_clear(Uint16 block, Uint16 offset, Uint16 mask)
{
    common_status_t status;
    Uint16 value;
    Uint32 timeout;

    for (timeout = W5500_COMMAND_TIMEOUT_LOOPS; timeout > 0UL; timeout--)
    {
        status = w5500_read8(block, offset, &value);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
        if ((value & mask) == 0U)
        {
            return COMMON_STATUS_OK;
        }
    }

    return COMMON_STATUS_TIMEOUT;
}

static common_status_t w5500_wait_value(Uint16 block, Uint16 offset, Uint16 expected)
{
    common_status_t status;
    Uint16 value;
    Uint32 timeout;

    for (timeout = W5500_COMMAND_TIMEOUT_LOOPS; timeout > 0UL; timeout--)
    {
        status = w5500_read8(block, offset, &value);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
        if (value == expected)
        {
            return COMMON_STATUS_OK;
        }
    }

    return COMMON_STATUS_TIMEOUT;
}

static common_status_t w5500_hardware_reset(void)
{
    gpio_write(w5500_cs_pin, 1U);
    gpio_write(w5500_rst_pin, 1U);

    if (W5500_HARDWARE_RESET_ENABLE != 0U)
    {
        gpio_write(w5500_rst_pin, 0U);
        clock_delay_us(W5500_RESET_LOW_DELAY_US);
        gpio_write(w5500_rst_pin, 1U);
        clock_delay_us(W5500_RESET_LOCK_DELAY_US);
    }

    return COMMON_STATUS_OK;
}

static common_status_t w5500_software_reset(void)
{
    common_status_t status;
    Uint16 version;

    status = w5500_write8(W5500_BSB_COMMON, W5500_COMMON_MR, W5500_MR_RESET);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_wait_bits_clear(W5500_BSB_COMMON, W5500_COMMON_MR, W5500_MR_RESET);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_read8(W5500_BSB_COMMON, W5500_COMMON_VERSIONR, &version);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    if (version != W5500_EXPECTED_VERSION)
    {
        return COMMON_STATUS_DEVICE_NOT_FOUND;
    }

    return COMMON_STATUS_OK;
}

static common_status_t w5500_configure_common_registers(void)
{
    common_status_t status;

    status = w5500_write_bytes(W5500_BSB_COMMON, W5500_COMMON_GAR, w5500_gateway_ip, 4U);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write_bytes(W5500_BSB_COMMON, W5500_COMMON_SUBR, w5500_subnet_mask, 4U);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write_bytes(W5500_BSB_COMMON, W5500_COMMON_SHAR, w5500_mac_address, 6U);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write_bytes(W5500_BSB_COMMON, W5500_COMMON_SIPR, w5500_local_ip, 4U);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write16(W5500_BSB_COMMON, W5500_COMMON_RTR, W5500_RETRY_TIME_100US);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write8(W5500_BSB_COMMON, W5500_COMMON_RCR, W5500_RETRY_COUNT);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write16(W5500_BSB_COMMON, W5500_COMMON_INTLEVEL, W5500_INTERRUPT_LEVEL);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    status = w5500_write8(W5500_BSB_COMMON, W5500_COMMON_IMR, W5500_COMMON_INTERRUPT_MASK);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    return w5500_write8(W5500_BSB_COMMON, W5500_COMMON_SIMR, W5500_SOCKET_INTERRUPT_MASK);
}

static common_status_t w5500_configure_phy(void)
{
    common_status_t status;
    Uint16 phy_config;

    if (W5500_PHY_OPERATION_MODE > 7U)
    {
        return COMMON_STATUS_CONFIG_ERROR;
    }

    phy_config = (Uint16)(W5500_PHYCFGR_OPMD |
                          (W5500_PHY_OPERATION_MODE << W5500_PHYCFGR_OPMDC_SHIFT));
    status = w5500_write8(W5500_BSB_COMMON, W5500_COMMON_PHYCFGR, phy_config);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    clock_delay_us(W5500_PHY_RESET_DELAY_US);
    return w5500_write8(W5500_BSB_COMMON,
                        W5500_COMMON_PHYCFGR,
                        (Uint16)(phy_config | W5500_PHYCFGR_RESET));
}

static common_status_t w5500_configure_socket_buffers(void)
{
    common_status_t status;
    Uint16 socket;
    Uint16 total_rx;
    Uint16 total_tx;
    Uint16 socket_block;

    total_rx = 0U;
    total_tx = 0U;
    for (socket = 0U; socket < W5500_SOCKET_COUNT; socket++)
    {
        if ((w5500_is_valid_buffer_size(w5500_rx_buffer_sizes[socket]) == 0U) ||
            (w5500_is_valid_buffer_size(w5500_tx_buffer_sizes[socket]) == 0U))
        {
            return COMMON_STATUS_CONFIG_ERROR;
        }
        total_rx += w5500_rx_buffer_sizes[socket];
        total_tx += w5500_tx_buffer_sizes[socket];
    }
    if ((total_rx > 16U) || (total_tx > 16U))
    {
        return COMMON_STATUS_CONFIG_ERROR;
    }

    for (socket = 0U; socket < W5500_SOCKET_COUNT; socket++)
    {
        socket_block = W5500_BSB_SOCKET_REG(socket);
        status = w5500_write8(socket_block, W5500_SOCKET_RXBUF_SIZE, w5500_rx_buffer_sizes[socket]);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
        status = w5500_write8(socket_block, W5500_SOCKET_TXBUF_SIZE, w5500_tx_buffer_sizes[socket]);
        if (status != COMMON_STATUS_OK)
        {
            return status;
        }
    }

    return COMMON_STATUS_OK;
}

static common_status_t w5500_issue_command(Uint16 socket, Uint16 command)
{
    common_status_t status;
    Uint16 socket_block;

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    status = w5500_write8(socket_block, W5500_SOCKET_CR, command);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    return w5500_wait_bits_clear(socket_block, W5500_SOCKET_CR, 0x00FFU);
}

static common_status_t w5500_wait_socket_state(Uint16 socket, Uint16 expected_status)
{
    common_status_t status;
    Uint16 socket_block;

    status = w5500_validate_socket(socket, &socket_block);
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }
    return w5500_wait_value(socket_block, W5500_SOCKET_SR, expected_status);
}

static common_status_t w5500_validate_socket(Uint16 socket, Uint16 *socket_block)
{
    if (socket >= W5500_SOCKET_COUNT)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }
    *socket_block = W5500_BSB_SOCKET_REG(socket);
    return COMMON_STATUS_OK;
}

static Uint16 w5500_protocol_to_mode(w5500_protocol_t protocol)
{
    if (protocol == W5500_PROTOCOL_TCP)
    {
        return W5500_SOCKET_MODE_TCP;
    }
    if (protocol == W5500_PROTOCOL_UDP)
    {
        return W5500_SOCKET_MODE_UDP;
    }
    if (protocol == W5500_PROTOCOL_MACRAW)
    {
        return W5500_SOCKET_MODE_MACRAW;
    }
    return W5500_SOCKET_MODE_CLOSED;
}

static Uint16 w5500_protocol_open_status(w5500_protocol_t protocol)
{
    if (protocol == W5500_PROTOCOL_TCP)
    {
        return W5500_SOCK_INIT;
    }
    if (protocol == W5500_PROTOCOL_UDP)
    {
        return W5500_SOCK_UDP;
    }
    if (protocol == W5500_PROTOCOL_MACRAW)
    {
        return W5500_SOCK_MACRAW;
    }
    return W5500_SOCK_CLOSED;
}

static Uint16 w5500_is_valid_buffer_size(Uint16 size_kb)
{
    if ((size_kb == 0U) || (size_kb == 1U) || (size_kb == 2U) ||
        (size_kb == 4U) || (size_kb == 8U) || (size_kb == 16U))
    {
        return 1U;
    }
    return 0U;
}
