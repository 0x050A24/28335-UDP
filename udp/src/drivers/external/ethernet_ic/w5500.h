#ifndef BSP_ETHERNET_IC_W5500_H
#define BSP_ETHERNET_IC_W5500_H

#include "DSP2833x_Device.h"
#include "src/common/common_status.h"

/* Responsibility: W5500 SPI framing, registers, sockets, and TX/RX buffers. */
typedef enum
{
    W5500_PROTOCOL_TCP = 0,
    W5500_PROTOCOL_UDP,
    W5500_PROTOCOL_MACRAW
} w5500_protocol_t;

common_status_t w5500_init(void);
common_status_t w5500_get_version(Uint16 *version);
common_status_t w5500_get_phy_config(Uint16 *phy_config);
common_status_t w5500_get_link_state(Uint16 *link_up);

common_status_t w5500_open_socket(Uint16 socket,
                                  w5500_protocol_t protocol,
                                  Uint16 local_port);
common_status_t w5500_close_socket(Uint16 socket);
common_status_t w5500_set_socket_peer(Uint16 socket,
                                      const Uint16 peer_ip[4],
                                      Uint16 peer_port);
common_status_t w5500_get_socket_status(Uint16 socket, Uint16 *socket_status);

common_status_t w5500_send(Uint16 socket, const Uint16 *data, Uint16 length);
common_status_t w5500_receive(Uint16 socket,
                              Uint16 *buffer,
                              Uint16 capacity,
                              Uint16 *received_length);

#endif /* BSP_ETHERNET_IC_W5500_H */
