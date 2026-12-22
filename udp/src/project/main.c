#include "DSP2833x_Device.h"
#include "src/project/system_init.h"

int main(void)
{
    common_status_t init_status;

    DINT;
    init_status = system_init();
    if (init_status != COMMON_STATUS_OK)
    {
        system_fault_handler();
    }

    system_enable_interrupts();

    for (;;)
    {
        /* Background protocol and signal-processing tasks are added in later stages. */
    }
}
