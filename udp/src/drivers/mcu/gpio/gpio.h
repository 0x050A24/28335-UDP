#ifndef DRIVERS_GPIO_H
#define DRIVERS_GPIO_H

#include "DSP2833x_Device.h"

/* Responsibility: GPIO mux, direction, pull-up, input qualification, and data access. */
typedef enum
{
    GPIO_PORT_A = 0,
    GPIO_PORT_B,
    GPIO_PORT_C
} gpio_port_t;

typedef enum
{
    GPIO_DIRECTION_INPUT = 0,
    GPIO_DIRECTION_OUTPUT = 1
} gpio_direction_t;

typedef struct
{
    gpio_port_t port;
    Uint16 number;
} gpio_pin_t;

#define GPIO_PIN_INITIALIZER(port_value, pin_number) { (port_value), (pin_number) }

#define GPIO_MUX_GPIO                  0U
#define GPIO_MUX_PERIPHERAL_1          1U
#define GPIO_MUX_PERIPHERAL_2          2U
#define GPIO_MUX_PERIPHERAL_3          3U

#define GPIO_INPUT_QUAL_SYNC_2SAMPLE   0U
#define GPIO_INPUT_QUAL_SYNC_3SAMPLE   1U
#define GPIO_INPUT_QUAL_SYNC_6SAMPLE   2U
#define GPIO_INPUT_QUAL_ASYNC          3U

#define GPIO_PULLUP_DISABLE            0U
#define GPIO_PULLUP_ENABLE             1U

void gpio_configure_mux(const gpio_pin_t pin, Uint16 mux_value);
void gpio_configure_direction(const gpio_pin_t pin, gpio_direction_t direction);
void gpio_configure_pullup(const gpio_pin_t pin, Uint16 enable_pullup);
void gpio_configure_input_qualification(const gpio_pin_t pin, Uint16 qualification);
void gpio_write(const gpio_pin_t pin, Uint16 high);
Uint16 gpio_read(const gpio_pin_t pin);
void gpio_toggle(const gpio_pin_t pin);

#endif /* DRIVERS_GPIO_H */
