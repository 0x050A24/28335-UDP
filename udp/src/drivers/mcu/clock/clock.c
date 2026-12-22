#include "DSP2833x_Device.h"
#include "src/drivers/mcu/clock/clock.h"
#include "src/drivers/mcu/clock/clock_config.h"

extern void DSP28x_usDelay(Uint32 count);

#if defined(__TI_COMPILER_VERSION__) && (__TI_COMPILER_VERSION__ >= 15009000)
#pragma CODE_SECTION(clock_configure_flash, ".TI.ramfunc");
#endif

static void clock_disable_watchdog(void);
static common_status_t clock_wait_pll_lock(void);
static void clock_configure_flash(void);
static void clock_enable_peripherals(void);

common_status_t clock_init(void)
{
    common_status_t status;

    clock_disable_watchdog();

    if (SysCtrlRegs.PLLSTS.bit.MCLKSTS != 0U)
    {
        return COMMON_STATUS_TIMEOUT;
    }

    if (SysCtrlRegs.PLLSTS.bit.DIVSEL != 0U)
    {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 0U;
        EDIS;
    }

    EALLOW;
    SysCtrlRegs.PLLSTS.bit.MCLKOFF = 1U;
    SysCtrlRegs.PLLCR.bit.DIV = CLOCK_PLL_MULTIPLIER;
    EDIS;

    status = clock_wait_pll_lock();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    EALLOW;
    SysCtrlRegs.PLLSTS.bit.MCLKOFF = 0U;
    SysCtrlRegs.PLLSTS.bit.DIVSEL = CLOCK_PLL_DIVSEL_REG_VALUE;
    EDIS;

    clock_configure_flash();
    clock_enable_peripherals();

    return COMMON_STATUS_OK;
}

void clock_delay_us(Uint32 microseconds)
{
    Uint32 loop_count;

    loop_count = microseconds * CLOCK_DELAY_LOOPS_PER_US;
    if (loop_count != 0UL)
    {
        DSP28x_usDelay(loop_count);
    }
}

static void clock_disable_watchdog(void)
{
    EALLOW;
    SysCtrlRegs.WDCR = 0x0068U;
    EDIS;
}

static common_status_t clock_wait_pll_lock(void)
{
    Uint32 timeout;

    for (timeout = CLOCK_PLL_LOCK_TIMEOUT_LOOPS; timeout > 0UL; timeout--)
    {
        if (SysCtrlRegs.PLLSTS.bit.PLLLOCKS != 0U)
        {
            return COMMON_STATUS_OK;
        }
    }

    return COMMON_STATUS_TIMEOUT;
}

static void clock_configure_flash(void)
{
    EALLOW;
    FlashRegs.FOPT.bit.ENPIPE = CLOCK_FLASH_PIPE_ENABLE;
    FlashRegs.FBANKWAIT.bit.PAGEWAIT = CLOCK_FLASH_PAGE_WAIT_STATES;
    FlashRegs.FBANKWAIT.bit.RANDWAIT = CLOCK_FLASH_RANDOM_WAIT_STATES;
    FlashRegs.FOTPWAIT.bit.OTPWAIT = CLOCK_FLASH_OTP_WAIT_STATES;
    FlashRegs.FSTDBYWAIT.bit.STDBYWAIT = CLOCK_FLASH_STANDBY_WAIT_STATES;
    FlashRegs.FACTIVEWAIT.bit.ACTIVEWAIT = CLOCK_FLASH_ACTIVE_WAIT_STATES;
    EDIS;

    asm(" RPT #7 || NOP");
}

static void clock_enable_peripherals(void)
{
    EALLOW;
    SysCtrlRegs.HISPCP.all = CLOCK_HISPCP_VALUE;
    SysCtrlRegs.LOSPCP.all = CLOCK_LOSPCP_VALUE;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0U;
#if CLOCK_ADC_CLOCK_ENABLE
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1U;
#endif
#if CLOCK_SPIA_CLOCK_ENABLE
    SysCtrlRegs.PCLKCR0.bit.SPIAENCLK = 1U;
#endif
#if CLOCK_EPWM1_CLOCK_ENABLE
    SysCtrlRegs.PCLKCR1.bit.EPWM1ENCLK = 1U;
#endif
#if CLOCK_GPIO_INPUT_CLOCK_ENABLE
    SysCtrlRegs.PCLKCR3.bit.GPIOINENCLK = 1U;
#endif
    EDIS;
}
