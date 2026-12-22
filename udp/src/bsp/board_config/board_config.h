#ifndef BSP_BOARD_CONFIG_H
#define BSP_BOARD_CONFIG_H

#include "src/drivers/mcu/gpio/gpio.h"

/*
 * Board pin assignments.
 *
 * TODO(HARDWARE PLACEHOLDER): Replace every pin below with the actual PCB
 * wiring. GPIO numbers are local to the selected port (A/B: 0..31, C: 0..23).
 * The current values are valid F28335 placeholders and allow the project to build.
 *
 * F28335 SPI-A alternate pins:
 *   GPIO16/17/18/19 = SPISIMOA/SPISOMIA/SPICLKA/SPISTEA (mux 1)
 *   GPIO54/55/56/57 = SPISIMOA/SPISOMIA/SPICLKA/SPISTEA (mux 1)
 * W5500 SCSn is controlled as a normal GPIO so VDM frames can keep it low.
 */
#define BOARD_W5500_SPI_SIMO_PIN        GPIO_PIN_INITIALIZER(GPIO_PORT_A, 54U)
#define BOARD_W5500_SPI_SOMI_PIN        GPIO_PIN_INITIALIZER(GPIO_PORT_A, 55U)
#define BOARD_W5500_SPI_SCLK_PIN        GPIO_PIN_INITIALIZER(GPIO_PORT_A, 56U)
#define BOARD_W5500_CS_PIN              GPIO_PIN_INITIALIZER(GPIO_PORT_A, 57U)
#define BOARD_W5500_RST_PIN             GPIO_PIN_INITIALIZER(GPIO_PORT_A, 20U)
#define BOARD_W5500_INT_PIN             GPIO_PIN_INITIALIZER(GPIO_PORT_A, 21U)


#define BOARD_EPWM1A_PIN                GPIO_PIN_INITIALIZER(GPIO_PORT_A, 0U)
#define BOARD_EPWM1B_PIN                GPIO_PIN_INITIALIZER(GPIO_PORT_A, 1U)

#define BOARD_SPIA_MUX_VALUE            GPIO_MUX_PERIPHERAL_1
#define BOARD_EPWM1_MUX_VALUE           GPIO_MUX_PERIPHERAL_1


#define BOARD_LED_D3_PIN                GPIO_PIN_INITIALIZER(GPIO_PORT_A, 2U)
#define BOARD_LED_D2_PIN                GPIO_PIN_INITIALIZER(GPIO_PORT_A, 3U)
#define BOARD_LED_D6_PIN                GPIO_PIN_INITIALIZER(GPIO_PORT_A, 4U)
#endif /* BSP_BOARD_CONFIG_H */
