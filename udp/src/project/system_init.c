#include "DSP2833x_Device.h"

#include "system_init.h"
#include "src/bsp/board_config/board_init.h"

#include "src/drivers/mcu/clock/clock.h"
#include "src/drivers/mcu/spi/spi.h"
#include "src/drivers/mcu/epwm/epwm.h"
#include "src/drivers/mcu/adc/adc.h"
#include "src/drivers/external/ethernet_ic/w5500.h"


extern void InitPieCtrl(void);
extern void InitPieVectTable(void);


static void system_init_interrupt_controller(void);


common_status_t system_init(void)
{
    common_status_t status;

    /* Disable global interrupts during system initialization. */
    DINT;

    /* 1. Initialize system clock and peripheral clock configuration. */
    status = clock_init();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    /* 2. Initialize CPU interrupt controller and PIE vector table. */
    system_init_interrupt_controller();

    /* 3. Configure board-level GPIOs and peripheral pin multiplexing. */
    board_init();

    /* 4. Initialize MCU peripheral drivers. */
    //status = spi_init();
    //if (status != COMMON_STATUS_OK)
    //{
    //    return status;
    //}

    status = epwm1_init();
    if (status != COMMON_STATUS_OK)
    {
        return status;
    }

    //status = adc_init();
    //if (status != COMMON_STATUS_OK)
    //{
    //    return status;
    //}

    /* 5. Initialize external Ethernet controller. */
    //status = w5500_init();
    //if (status != COMMON_STATUS_OK)
    //{
    //    return status;
   // }

    /*
     * 6. Start ePWM only after all related peripherals are configured.
     */
    epwm1_start();

    return COMMON_STATUS_OK;
}


void system_enable_interrupts(void)
{
    IER |= M_INT1;

    EINT;
    ERTM;
}


void system_fault_handler(void)
{
    asm(" ESTOP0");

    for (;;)
    {
    }
}


static void system_init_interrupt_controller(void)
{
    DINT;

    InitPieCtrl();

    IER = 0x0000U;
    IFR = 0x0000U;

    InitPieVectTable();
}
