#ifndef BSP_ETHERNET_IC_W5500_CONFIG_H
#define BSP_ETHERNET_IC_W5500_CONFIG_H

#include "src/drivers/external/ethernet_ic/w5500.h"

#define W5500_SOCKET_COUNT                  8U
#define W5500_EXPECTED_VERSION              0x04U

/* Hardware reset timing from the W5500 Datasheet v1.1.0, section 5.5.1. */
#define W5500_HARDWARE_RESET_ENABLE         1U
#define W5500_RESET_LOW_DELAY_US            600UL
#define W5500_RESET_LOCK_DELAY_US           1200UL
#define W5500_PHY_RESET_DELAY_US            100UL

/*
 * TODO(NETWORK PLACEHOLDER): Replace the MAC address and IP settings below
 * with the values assigned to this board.
 */
#define W5500_LOCAL_MAC_OCTET_0             0x02U
#define W5500_LOCAL_MAC_OCTET_1             0x00U
#define W5500_LOCAL_MAC_OCTET_2             0x00U
#define W5500_LOCAL_MAC_OCTET_3             0x00U
#define W5500_LOCAL_MAC_OCTET_4             0x00U
#define W5500_LOCAL_MAC_OCTET_5             0x01U

#define W5500_LOCAL_IP_OCTET_0              192U
#define W5500_LOCAL_IP_OCTET_1              168U
#define W5500_LOCAL_IP_OCTET_2              1U
#define W5500_LOCAL_IP_OCTET_3              100U

#define W5500_SUBNET_MASK_OCTET_0           255U
#define W5500_SUBNET_MASK_OCTET_1           255U
#define W5500_SUBNET_MASK_OCTET_2           255U
#define W5500_SUBNET_MASK_OCTET_3           0U

#define W5500_GATEWAY_IP_OCTET_0            192U
#define W5500_GATEWAY_IP_OCTET_1            168U
#define W5500_GATEWAY_IP_OCTET_2            1U
#define W5500_GATEWAY_IP_OCTET_3            1U

/* Default socket and peer used by w5500_init(). */
#define W5500_DEFAULT_SOCKET_INDEX          0U
#define W5500_DEFAULT_PROTOCOL              W5500_PROTOCOL_UDP
#define W5500_DEFAULT_LOCAL_PORT            50000U

#define W5500_DEFAULT_PEER_IP_OCTET_0       192U
#define W5500_DEFAULT_PEER_IP_OCTET_1       168U
#define W5500_DEFAULT_PEER_IP_OCTET_2       1U
#define W5500_DEFAULT_PEER_IP_OCTET_3       101U
#define W5500_DEFAULT_PEER_PORT             50000U

/* Socket buffer allocation in KB. Valid values: 0, 1, 2, 4, 8, 16. */
#define W5500_SOCKET0_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET1_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET2_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET3_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET4_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET5_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET6_RX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET7_RX_BUFFER_SIZE_KB     2U

#define W5500_SOCKET0_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET1_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET2_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET3_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET4_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET5_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET6_TX_BUFFER_SIZE_KB     2U
#define W5500_SOCKET7_TX_BUFFER_SIZE_KB     2U

/* Common and socket interrupt masks. Set SIMR/IMR only after an INTn handler exists. */
#define W5500_COMMON_INTERRUPT_MASK         0x00U
#define W5500_SOCKET_INTERRUPT_MASK         0x00U
#define W5500_SOCKET_IR_ENABLE_MASK         0xFFU
#define W5500_INTERRUPT_LEVEL               0U

/* RTR is in 100 us units; default 2000 = 200 ms. RCR is retry count. */
#define W5500_RETRY_TIME_100US              2000U
#define W5500_RETRY_COUNT                   8U

/* OPMDC value 7 = all capable, auto-negotiation enabled. */
#define W5500_PHY_OPERATION_MODE            7U

#define W5500_COMMAND_TIMEOUT_LOOPS         2000000UL
#define W5500_POINTER_READ_RETRIES          8U

#endif /* BSP_ETHERNET_IC_W5500_CONFIG_H */
