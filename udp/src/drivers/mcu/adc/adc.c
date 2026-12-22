#include "DSP2833x_Device.h"
#include "src/drivers/mcu/adc/adc.h"
#include "src/drivers/mcu/adc/adc_config.h"
#include "src/drivers/mcu/clock/clock.h"

extern void ADC_cal(void);

static const Uint16 adc_channel_sources[] = ADC_CONFIG_CHANNEL_LIST;
#define ADC_CONFIGURED_CHANNEL_COUNT ((Uint16)(sizeof(adc_channel_sources) / sizeof(adc_channel_sources[0])))

static volatile Uint16 adc_latest_values[ADC_CONFIGURED_CHANNEL_COUNT];
static volatile Uint16 adc_initialized = 0U;

static Uint16 adc_read_result_register(Uint16 index);
static void adc_configure_sequencer(void);
static __interrupt void adc_isr(void);

common_status_t adc_init(void)
{
    Uint16 index;

    if ((ADC_CONFIGURED_CHANNEL_COUNT == 0U) || (ADC_CONFIGURED_CHANNEL_COUNT > 8U))
    {
        return COMMON_STATUS_CONFIG_ERROR;
    }

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1U;
    ADC_cal();
    EDIS;

    AdcRegs.ADCTRL3.all = 0U;
    AdcRegs.ADCTRL3.bit.ADCCLKPS = ADC_ADCCLKPS_VALUE;
    AdcRegs.ADCTRL3.bit.ADCBGRFDN = 3U;
    AdcRegs.ADCTRL3.bit.ADCPWDN = 1U;
    clock_delay_us(ADC_POWER_UP_DELAY_US);

    AdcRegs.ADCTRL1.all = 0U;
    AdcRegs.ADCTRL1.bit.CPS = ADC_CORE_CLOCK_PRESCALER;
    AdcRegs.ADCTRL1.bit.ACQ_PS = ADC_ACQ_PS_VALUE;
    AdcRegs.ADCTRL1.bit.SEQ_CASC = ADC_SEQ_CASCADED_VALUE;
    AdcRegs.ADCTRL1.bit.CONT_RUN = ADC_CONT_RUN_VALUE;
    AdcRegs.ADCTRL1.bit.RESET = 1U;
    AdcRegs.ADCTRL1.bit.RESET = 0U;

    adc_configure_sequencer();

    AdcRegs.ADCTRL2.all = 0U;
    AdcRegs.ADCTRL2.bit.EPWM_SOCA_SEQ1 = 1U;
    AdcRegs.ADCTRL2.bit.INT_ENA_SEQ1 = 1U;
    AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1U;
    AdcRegs.ADCST.bit.INT_SEQ1_CLR = 1U;

    for (index = 0U; index < ADC_CONFIGURED_CHANNEL_COUNT; index++)
    {
        adc_latest_values[index] = 0U;
    }

    EALLOW;
    PieVectTable.ADCINT = &adc_isr;
    EDIS;
    PieCtrlRegs.PIEIER1.bit.INTx6 = 1U;

    adc_initialized = 1U;
    return COMMON_STATUS_OK;
}

common_status_t adc_get_latest(Uint16 *values)
{
    Uint16 interrupt_state;
    Uint16 index;

    if (values == (Uint16 *)0)
    {
        return COMMON_STATUS_INVALID_ARGUMENT;
    }
    if (adc_initialized == 0U)
    {
        return COMMON_STATUS_NOT_READY;
    }

    interrupt_state = __disable_interrupts();
    for (index = 0U; index < ADC_CONFIGURED_CHANNEL_COUNT; index++)
    {
        values[index] = adc_latest_values[index];
    }
    __restore_interrupts(interrupt_state);

    return COMMON_STATUS_OK;
}

Uint16 adc_get_channel_count(void)
{
    return ADC_CONFIGURED_CHANNEL_COUNT;
}

static void adc_configure_sequencer(void)
{
    Uint16 index;
    Uint16 seq1_word;
    Uint16 seq2_word;

    AdcRegs.ADCMAXCONV.all = 0U;
    AdcRegs.ADCMAXCONV.bit.MAX_CONV1 = (Uint16)(ADC_CONFIGURED_CHANNEL_COUNT - 1U);

    seq1_word = 0U;
    seq2_word = 0U;
    for (index = 0U; index < ADC_CONFIGURED_CHANNEL_COUNT; index++)
    {
        if (index < 4U)
        {
            seq1_word |= (Uint16)((adc_channel_sources[index] & 0x000FU) << (index * 4U));
        }
        else
        {
            seq2_word |= (Uint16)((adc_channel_sources[index] & 0x000FU) << ((index - 4U) * 4U));
        }
    }

    AdcRegs.ADCCHSELSEQ1.all = seq1_word;
    AdcRegs.ADCCHSELSEQ2.all = seq2_word;
}

static Uint16 adc_read_result_register(Uint16 index)
{
    switch (index)
    {
        case 0U: return AdcRegs.ADCRESULT0;
        case 1U: return AdcRegs.ADCRESULT1;
        case 2U: return AdcRegs.ADCRESULT2;
        case 3U: return AdcRegs.ADCRESULT3;
        case 4U: return AdcRegs.ADCRESULT4;
        case 5U: return AdcRegs.ADCRESULT5;
        case 6U: return AdcRegs.ADCRESULT6;
        case 7U: return AdcRegs.ADCRESULT7;
        default: return 0U;
    }
}

static __interrupt void adc_isr(void)
{
    Uint16 index;
    Uint16 raw_result;

    for (index = 0U; index < ADC_CONFIGURED_CHANNEL_COUNT; index++)
    {
        raw_result = adc_read_result_register(index);
        adc_latest_values[index] = (Uint16)(raw_result >> 4U);
    }

    AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1U;
    AdcRegs.ADCST.bit.INT_SEQ1_CLR = 1U;
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
}
