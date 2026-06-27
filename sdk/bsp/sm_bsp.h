#include "ti_msp_dl_config.h"
#include "sm_types.h"

typedef int32_t(*sm_bsp_cb_fn)(void*) ;

void sm_bsp_init(void);

ADC12_Regs* sm_bsp_get_vol_adc_chanel(void);
void sm_bsp_adc_process(ADC12_Regs* _this);
uint32_t sm_bsp_get_adc0_value(ADC12_Regs* _this);
uint32_t sm_bsp_get_adc2_value(ADC12_Regs* _this);

GPIO_Regs* sm_bsp_set_io_lv_port(void);
uint32_t sm_bsp_set_io_lv_pin(uint8_t pin);
int32_t sm_bsp_set_io_lv_value(GPIO_Regs* _this, uint32_t pin ,uint8_t value);

int32_t sm_bsp_set_time0_callback(sm_bsp_cb_fn cb, void* arg);
int32_t sm_bsp_set_time1_callback(sm_bsp_cb_fn cb, void* arg);