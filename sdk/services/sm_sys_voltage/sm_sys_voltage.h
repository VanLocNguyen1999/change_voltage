#include "sm_types.h"
#include "ti_msp_dl_config.h"
#include "sm_batter_current.h"
typedef void sm_sys_vol_t ;

sm_sys_vol_t* sm_sys_vol_create(ADC12_Regs* adc, sm_batter_current_t* cur);
void sm_sys_vol_update(sm_sys_vol_t* _this);
uint32_t sm_sys_vol_get_value_filter(sm_sys_vol_t* _this);
uint32_t sm_sys_vol_get_value_raw(sm_sys_vol_t* _this);
uint32_t sm_sys_vol_get_value_real(sm_sys_vol_t* _this);