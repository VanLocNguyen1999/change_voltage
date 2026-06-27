#include "sm_bsp.h"

volatile bool gCheckADC = true;
volatile uint32_t gAdcResult = 0;
void sm_bsp_init(void){

    SYSCFG_DL_init();
    NVIC_EnableIRQ(ADC12_0_INST_INT_IRQN);  /* Bật ngắt chuyen doi adc */
    DL_ADC12_enableInterrupt(
        ADC12_0_INST,
        DL_ADC12_INTERRUPT_MEM1_RESULT_LOADED);
    NVIC_EnableIRQ(SysTick_IRQn);   /* Bật ngắt SysTick */
    NVIC_EnableIRQ(TIME_0_INST_INT_IRQN);
    NVIC_EnableIRQ(TIME_1_INST_INT_IRQN);
}

ADC12_Regs* sm_bsp_get_vol_adc_chanel(void){

    return  ADC12_0_INST;
}
uint32_t gAdcResult0 = 0;
uint32_t gAdcResult2 = 0;
void sm_bsp_adc_process(ADC12_Regs *_this)
{
    gCheckADC = false;

    DL_ADC12_startConversion(ADC12_0_INST);

    while (gCheckADC == false)
    {
        __WFE();
    }

    gAdcResult0 =
        DL_ADC12_getMemResult(
            ADC12_0_INST,
            DL_ADC12_MEM_IDX_0);

    gAdcResult2 =
        DL_ADC12_getMemResult(
            ADC12_0_INST,
            DL_ADC12_MEM_IDX_1);
}

void ADC12_0_INST_IRQHandler(void)
{
    switch (DL_ADC12_getPendingInterrupt(ADC12_0_INST))
    {
        case DL_ADC12_IIDX_MEM1_RESULT_LOADED:
            gCheckADC = true;
            break;

        default:
            break;
    }
}
uint32_t sm_bsp_get_adc0_value(ADC12_Regs* _this){

    return gAdcResult0;
}
uint32_t sm_bsp_get_adc2_value(ADC12_Regs* _this){

    return gAdcResult2;
}
GPIO_Regs* sm_bsp_set_io_lv_port(void){

    return  GPIO_CTL_PORT;
}

uint32_t sm_bsp_set_io_lv_pin(uint8_t pin){

    switch (pin) {
        case 1:
            return GPIO_CTL_LV1_PIN;
        case 2:
            return GPIO_CTL_LV2_PIN;
        case 3:
            return GPIO_CTL_LV3_PIN;
        case 4:
            return GPIO_CTL_LV4_PIN;
        default:
            return 0;
    }
}

int32_t sm_bsp_set_io_lv_value(GPIO_Regs* _this, uint32_t pin ,uint8_t value){

    if(!_this) return  -1;
    if(value == 0){

        DL_GPIO_clearPins(_this, pin );
        return  value;
    }
    DL_GPIO_setPins(_this, pin);
    return  value;
}

static sm_bsp_cb_fn time_0_cb = NULL;
static void* time_0_arg = NULL;
int32_t sm_bsp_set_time0_callback(sm_bsp_cb_fn cb, void* arg)
{
    if(!cb) return -1;
    time_0_cb = cb;
    time_0_arg = arg;
    return  0;
}
void TIME_0_INST_IRQHandler(void)
{
    if(time_0_cb){
    time_0_cb(time_0_arg);
    }
    DL_TimerG_startCounter(TIME_0_INST);
}

static sm_bsp_cb_fn time_1_cb = NULL;
static void* time_1_arg = NULL;
int32_t sm_bsp_set_time1_callback(sm_bsp_cb_fn cb, void* arg)
{
    if(!cb) return -1;
    time_1_cb = cb;
    time_1_arg = arg;
    return  0;
}
void TIME_1_INST_IRQHandler(void)
{
    if(time_1_cb){
    time_1_cb(time_1_arg);
    }
    DL_TimerA_startCounter(TIME_1_INST);
}