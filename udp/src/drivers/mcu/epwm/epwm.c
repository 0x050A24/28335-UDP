#include "DSP2833x_Device.h"
#include "DSP2833x_EPwm_defines.h"
#include "src/drivers/mcu/clock/clock_config.h"
#include "src/drivers/mcu/epwm/epwm.h"
#include "src/drivers/mcu/epwm/epwm_config.h"

static Uint16 epwm1_duty_to_compare(Uint16 duty_permille);

common_status_t epwm1_init(void)
{
    Uint16 compare_value;

    compare_value = epwm1_duty_to_compare(EPWM1_INITIAL_DUTY_PERMILLE);

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0U;
    EDIS;

    EPwm1Regs.TBCTL.all = 0U;
    EPwm1Regs.TBSTS.all = 0U;
    EPwm1Regs.TBPRD = (Uint16)EPWM1_PERIOD_COUNTS;
    EPwm1Regs.TBPHS.half.TBPHS = 0U;
    EPwm1Regs.TBCTR = 0U;

    /* TBCLK = SYSCLKOUT / 1 / 1. The counter runs continuously up and down. */
    EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    /* The period is not changed at run time, so load TBPRD immediately. */
    EPwm1Regs.TBCTL.bit.PRDLD = TB_IMMEDIATE;
    EPwm1Regs.TBCTL.bit.SYNCOSEL = TB_SYNC_DISABLE;
    EPwm1Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
    EPwm1Regs.TBCTL.bit.CLKDIV = TB_DIV1;

    EPwm1Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm1Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm1Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    EPwm1Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
    EPwm1Regs.CMPA.half.CMPA = compare_value;
    EPwm1Regs.CMPB = 0U;

    /* A is set on compare-up and cleared on compare-down, giving a centered pulse. */
    EPwm1Regs.AQCTLA.bit.ZRO = AQ_NO_ACTION;
    EPwm1Regs.AQCTLA.bit.PRD = AQ_NO_ACTION;
    EPwm1Regs.AQCTLA.bit.CAU = AQ_SET;
    EPwm1Regs.AQCTLA.bit.CAD = AQ_CLEAR;
    EPwm1Regs.AQCTLB.all = 0U;

    /* Generate ADC SOCA once every PWM period, without generating an ePWM CPU interrupt. */
    EPwm1Regs.ETSEL.all = 0U;
    EPwm1Regs.ETSEL.bit.SOCASEL = EPWM1_SOCA_EVENT_SELECT;
    EPwm1Regs.ETSEL.bit.SOCAEN = 1U;
    EPwm1Regs.ETPS.bit.SOCAPRD = ET_1ST;

    return COMMON_STATUS_OK;
}

common_status_t epwm1_set_duty_permille(Uint16 duty_permille)
{
    if (duty_permille > 1000U)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }

    /* CMPA is shadowed and is copied on the next counter-zero event. */
    EPwm1Regs.CMPA.half.CMPA = epwm1_duty_to_compare(duty_permille);
    return COMMON_STATUS_OK;
}

void epwm1_start(void)
{
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1U;
    EDIS;
}

static Uint16 epwm1_duty_to_compare(Uint16 duty_permille)
{
    Uint32 compare_value;

    compare_value = ((Uint32)EPWM1_PERIOD_COUNTS * (Uint32)duty_permille) / 1000UL;
    return (Uint16)compare_value;
}
