#ifndef BSP_ETHERNET_IC_W5500_REGS_H
#define BSP_ETHERNET_IC_W5500_REGS_H

/* SPI block selects from W5500 Datasheet v1.1.0, section 2.2.2. */
#define W5500_BSB_COMMON                    0x00U
#define W5500_BSB_SOCKET_REG(socket)        ((((socket)) << 2) + 1U)
#define W5500_BSB_SOCKET_TX(socket)         ((((socket)) << 2) + 2U)
#define W5500_BSB_SOCKET_RX(socket)         ((((socket)) << 2) + 3U)

#define W5500_SPI_CONTROL_WRITE_BIT         0x04U

/* Common Register Block, section 3.1. */
#define W5500_COMMON_MR                     0x0000U
#define W5500_COMMON_GAR                    0x0001U
#define W5500_COMMON_SUBR                   0x0005U
#define W5500_COMMON_SHAR                   0x0009U
#define W5500_COMMON_SIPR                   0x000FU
#define W5500_COMMON_INTLEVEL               0x0013U
#define W5500_COMMON_IR                     0x0015U
#define W5500_COMMON_IMR                    0x0016U
#define W5500_COMMON_SIR                    0x0017U
#define W5500_COMMON_SIMR                   0x0018U
#define W5500_COMMON_RTR                    0x0019U
#define W5500_COMMON_RCR                    0x001BU
#define W5500_COMMON_PHYCFGR                0x002EU
#define W5500_COMMON_VERSIONR               0x0039U

/* Socket n Register Block, section 3.2. */
#define W5500_SOCKET_MR                     0x0000U
#define W5500_SOCKET_CR                     0x0001U
#define W5500_SOCKET_IR                     0x0002U
#define W5500_SOCKET_SR                     0x0003U
#define W5500_SOCKET_PORT                   0x0004U
#define W5500_SOCKET_DHAR                   0x0006U
#define W5500_SOCKET_DIPR                   0x000CU
#define W5500_SOCKET_DPORT                  0x0010U
#define W5500_SOCKET_MSSR                   0x0012U
#define W5500_SOCKET_TOS                    0x0015U
#define W5500_SOCKET_TTL                    0x0016U
#define W5500_SOCKET_RXBUF_SIZE             0x001EU
#define W5500_SOCKET_TXBUF_SIZE             0x001FU
#define W5500_SOCKET_TX_FSR                 0x0020U
#define W5500_SOCKET_TX_RD                  0x0022U
#define W5500_SOCKET_TX_WR                  0x0024U
#define W5500_SOCKET_RX_RSR                 0x0026U
#define W5500_SOCKET_RX_RD                  0x0028U
#define W5500_SOCKET_RX_WR                  0x002AU
#define W5500_SOCKET_IMR                    0x002CU

/* Common MR, section 4.1. */
#define W5500_MR_RESET                      0x80U

/* PHYCFGR, section 4.1. */
#define W5500_PHYCFGR_RESET                 0x80U
#define W5500_PHYCFGR_OPMD                  0x40U
#define W5500_PHYCFGR_OPMDC_SHIFT           3U
#define W5500_PHYCFGR_LINK_UP               0x01U

/* Socket protocols, Sn_MR.P[3:0], section 4.2. */
#define W5500_SOCKET_MODE_CLOSED            0x00U
#define W5500_SOCKET_MODE_TCP               0x01U
#define W5500_SOCKET_MODE_UDP               0x02U
#define W5500_SOCKET_MODE_MACRAW            0x04U
#define W5500_SOCKET_MODE_MASK              0x0FU

/* Socket commands, Sn_CR, section 4.2. */
#define W5500_CMD_OPEN                      0x01U
#define W5500_CMD_LISTEN                    0x02U
#define W5500_CMD_CONNECT                   0x04U
#define W5500_CMD_DISCON                    0x08U
#define W5500_CMD_CLOSE                     0x10U
#define W5500_CMD_SEND                      0x20U
#define W5500_CMD_RECV                      0x40U

/* Socket states, Sn_SR, section 4.2. */
#define W5500_SOCK_CLOSED                   0x00U
#define W5500_SOCK_INIT                     0x13U
#define W5500_SOCK_LISTEN                   0x14U
#define W5500_SOCK_SYNSENT                  0x15U
#define W5500_SOCK_SYNRECV                  0x16U
#define W5500_SOCK_ESTABLISHED              0x17U
#define W5500_SOCK_FIN_WAIT                 0x18U
#define W5500_SOCK_CLOSING                  0x1AU
#define W5500_SOCK_TIME_WAIT                0x1BU
#define W5500_SOCK_CLOSE_WAIT               0x1CU
#define W5500_SOCK_LAST_ACK                 0x1DU
#define W5500_SOCK_UDP                      0x22U
#define W5500_SOCK_MACRAW                   0x42U

/* Socket interrupt bits, Sn_IR / Sn_IMR, section 4.2. */
#define W5500_SOCK_IR_CON                   0x01U
#define W5500_SOCK_IR_DISCON                0x02U
#define W5500_SOCK_IR_RECV                  0x04U
#define W5500_SOCK_IR_TIMEOUT               0x08U
#define W5500_SOCK_IR_SEND_OK               0x10U

#endif /* BSP_ETHERNET_IC_W5500_REGS_H */
