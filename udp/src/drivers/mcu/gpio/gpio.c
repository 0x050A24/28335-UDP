#include "DSP2833x_Device.h"
#include "src/drivers/mcu/gpio/gpio.h"

static Uint16 gpio_pin_is_valid(const gpio_pin_t pin);
static volatile Uint32 *gpio_mux_register(const gpio_pin_t pin);
static volatile Uint32 *gpio_qualification_register(const gpio_pin_t pin);
static volatile Uint32 *gpio_direction_register(const gpio_pin_t pin);
static volatile Uint32 *gpio_pullup_register(const gpio_pin_t pin);
static volatile Uint32 *gpio_data_register(const gpio_pin_t pin, Uint16 register_type);

#define GPIO_DATA_DAT      0U
#define GPIO_DATA_SET      1U
#define GPIO_DATA_CLEAR    2U
#define GPIO_DATA_TOGGLE   3U

void gpio_configure_mux(const gpio_pin_t pin, Uint16 mux_value)
{
    volatile Uint32 *reg;
    Uint32 shift;
    Uint32 mask;

    if ((gpio_pin_is_valid(pin) == 0U) || (mux_value > GPIO_MUX_PERIPHERAL_3))
    {
        return;
    }

    reg = gpio_mux_register(pin);
    shift = (Uint32)(pin.number & 0x000FU) * 2UL;
    mask = 3UL << shift;

    EALLOW;
    *reg = (*reg & ~mask) | ((Uint32)mux_value << shift);
    EDIS;
}

void gpio_configure_direction(const gpio_pin_t pin, gpio_direction_t direction)
{
    volatile Uint32 *reg;
    Uint32 mask;

    if (gpio_pin_is_valid(pin) == 0U)
    {
        return;
    }

    reg = gpio_direction_register(pin);
    mask = 1UL << pin.number;

    EALLOW;
    if (direction == GPIO_DIRECTION_OUTPUT)
    {
        *reg |= mask;
    }
    else
    {
        *reg &= ~mask;
    }
    EDIS;
}

void gpio_configure_pullup(const gpio_pin_t pin, Uint16 enable_pullup)
{
    volatile Uint32 *reg;
    Uint32 mask;

    if (gpio_pin_is_valid(pin) == 0U)
    {
        return;
    }

    reg = gpio_pullup_register(pin);
    mask = 1UL << pin.number;

    EALLOW;
    if (enable_pullup != 0U)
    {
        *reg &= ~mask;
    }
    else
    {
        *reg |= mask;
    }
    EDIS;
}

void gpio_configure_input_qualification(const gpio_pin_t pin, Uint16 qualification)
{
    volatile Uint32 *reg;
    Uint32 shift;
    Uint32 mask;

    if ((gpio_pin_is_valid(pin) == 0U) || (qualification > GPIO_INPUT_QUAL_ASYNC))
    {
        return;
    }

    reg = gpio_qualification_register(pin);
    if (reg == (volatile Uint32 *)0)
    {
        return;
    }
    shift = (Uint32)(pin.number & 0x000FU) * 2UL;
    mask = 3UL << shift;

    EALLOW;
    *reg = (*reg & ~mask) | ((Uint32)qualification << shift);
    EDIS;
}

void gpio_write(const gpio_pin_t pin, Uint16 high)
{
    volatile Uint32 *reg;

    if (gpio_pin_is_valid(pin) == 0U)
    {
        return;
    }

    reg = gpio_data_register(pin, (high != 0U) ? GPIO_DATA_SET : GPIO_DATA_CLEAR);
    *reg = 1UL << pin.number;
}

Uint16 gpio_read(const gpio_pin_t pin)
{
    volatile Uint32 *reg;

    if (gpio_pin_is_valid(pin) == 0U)
    {
        return 0U;
    }

    reg = gpio_data_register(pin, GPIO_DATA_DAT);
    return (Uint16)(((*reg) >> pin.number) & 1UL);
}

void gpio_toggle(const gpio_pin_t pin)
{
    volatile Uint32 *reg;

    if (gpio_pin_is_valid(pin) == 0U)
    {
        return;
    }

    reg = gpio_data_register(pin, GPIO_DATA_TOGGLE);
    *reg = 1UL << pin.number;
}

static Uint16 gpio_pin_is_valid(const gpio_pin_t pin)
{
    if ((pin.port == GPIO_PORT_A) || (pin.port == GPIO_PORT_B))
    {
        return (pin.number < 32U) ? 1U : 0U;
    }
    if (pin.port == GPIO_PORT_C)
    {
        return (pin.number < 24U) ? 1U : 0U;
    }
    return 0U;
}

static volatile Uint32 *gpio_mux_register(const gpio_pin_t pin)
{
    if (pin.port == GPIO_PORT_A)
    {
        return (pin.number < 16U) ? &GpioCtrlRegs.GPAMUX1.all : &GpioCtrlRegs.GPAMUX2.all;
    }
    if (pin.port == GPIO_PORT_B)
    {
        return (pin.number < 16U) ? &GpioCtrlRegs.GPBMUX1.all : &GpioCtrlRegs.GPBMUX2.all;
    }
    return (pin.number < 16U) ? &GpioCtrlRegs.GPCMUX1.all : &GpioCtrlRegs.GPCMUX2.all;
}

static volatile Uint32 *gpio_qualification_register(const gpio_pin_t pin)
{
    if (pin.port == GPIO_PORT_A)
    {
        return (pin.number < 16U) ? &GpioCtrlRegs.GPAQSEL1.all : &GpioCtrlRegs.GPAQSEL2.all;
    }
    if (pin.port == GPIO_PORT_B)
    {
        return (pin.number < 16U) ? &GpioCtrlRegs.GPBQSEL1.all : &GpioCtrlRegs.GPBQSEL2.all;
    }
    /* F28335 GPIO C pins do not expose input qualification control registers. */
    return (volatile Uint32 *)0;
}

static volatile Uint32 *gpio_direction_register(const gpio_pin_t pin)
{
    if (pin.port == GPIO_PORT_A)
    {
        return &GpioCtrlRegs.GPADIR.all;
    }
    if (pin.port == GPIO_PORT_B)
    {
        return &GpioCtrlRegs.GPBDIR.all;
    }
    return &GpioCtrlRegs.GPCDIR.all;
}

static volatile Uint32 *gpio_pullup_register(const gpio_pin_t pin)
{
    if (pin.port == GPIO_PORT_A)
    {
        return &GpioCtrlRegs.GPAPUD.all;
    }
    if (pin.port == GPIO_PORT_B)
    {
        return &GpioCtrlRegs.GPBPUD.all;
    }
    return &GpioCtrlRegs.GPCPUD.all;
}

static volatile Uint32 *gpio_data_register(const gpio_pin_t pin, Uint16 register_type)
{
    if (pin.port == GPIO_PORT_A)
    {
        if (register_type == GPIO_DATA_SET)
        {
            return &GpioDataRegs.GPASET.all;
        }
        if (register_type == GPIO_DATA_CLEAR)
        {
            return &GpioDataRegs.GPACLEAR.all;
        }
        if (register_type == GPIO_DATA_TOGGLE)
        {
            return &GpioDataRegs.GPATOGGLE.all;
        }
        return &GpioDataRegs.GPADAT.all;
    }
    if (pin.port == GPIO_PORT_B)
    {
        if (register_type == GPIO_DATA_SET)
        {
            return &GpioDataRegs.GPBSET.all;
        }
        if (register_type == GPIO_DATA_CLEAR)
        {
            return &GpioDataRegs.GPBCLEAR.all;
        }
        if (register_type == GPIO_DATA_TOGGLE)
        {
            return &GpioDataRegs.GPBTOGGLE.all;
        }
        return &GpioDataRegs.GPBDAT.all;
    }

    if (register_type == GPIO_DATA_SET)
    {
        return &GpioDataRegs.GPCSET.all;
    }
    if (register_type == GPIO_DATA_CLEAR)
    {
        return &GpioDataRegs.GPCCLEAR.all;
    }
    if (register_type == GPIO_DATA_TOGGLE)
    {
        return &GpioDataRegs.GPCTOGGLE.all;
    }
    return &GpioDataRegs.GPCDAT.all;
}
