#include "DSP2833x_Device.h"
#include "src/drivers/mcu/epwm/epwm.h"
#include "src/project/system_init.h"

int main(void) {
  common_status_t init_status;

  DINT;
  init_status = system_init();
  if (init_status != COMMON_STATUS_OK) {
    system_fault_handler();
  }

  system_enable_interrupts();

  for (;;) {
    // static Uint16 pwm_counter = 0U;
    // pwm_counter++;
    // if (pwm_counter > 1000) {
    //   pwm_counter = 0U;
    // }
    epwm1_set_duty_permille(300U);
    //epwm1_set_duty_permille(pwm_counter);
    /* Background protocol and signal-processing tasks are added in later
     * stages. */
  }
}
