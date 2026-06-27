#include "sm_sys_voltage.h"
#include "sm_lowpass_filter.h"
#include "sm_bsp.h"

#define _impl(x)            ((sm_sys_vol_impl_t*)(x))

#define FILTER_TAU      0.5f        // hằng số thời gian (s)
#define FILTER_TS       0.001f     // tần số cập nhật (Hz)

typedef struct sm_sys_vol_impl{

    ADC12_Regs* m_adc;
    sm_batter_current_t* m_current ;
    float m_gain;

    uint32_t m_vol_real;
    uint32_t m_vol_raw;
    uint32_t m_vol_filter;

    uint32_t m_bat_cur;
    sm_lowpass_f_t m_filter;
} sm_sys_vol_impl_t;

static sm_sys_vol_impl_t g_sys_vol;

sm_sys_vol_t* sm_sys_vol_create(ADC12_Regs* adc, sm_batter_current_t* cur){
    
    if(!adc) return  NULL;
    g_sys_vol.m_adc = adc;
    g_sys_vol.m_current = cur;
    g_sys_vol.m_vol_real = 0;
    g_sys_vol.m_vol_raw = 0;
    g_sys_vol.m_vol_filter = 0;
    g_sys_vol.m_gain = 28;
    g_sys_vol.m_bat_cur = 0;
    sm_lowpass_init(&g_sys_vol.m_filter,65000,FILTER_TAU,FILTER_TS);

    return  &g_sys_vol;
}
// #define  ADC_VALUE_OFFSET           15
// void sm_sys_vol_update(sm_sys_vol_t* _this){

//     if(!_this) return;
//     uint32_t adc_value = sm_bsp_get_adc_value(_impl(_this)->m_adc);
//     adc_value = (adc_value > ADC_VALUE_OFFSET) ? (adc_value - ADC_VALUE_OFFSET) : adc_value;
//     _impl(_this)->m_vol_raw = (uint32_t)((float)adc_value* 3300.0f / 4096.0f * _impl(_this)->m_gain);
//     _impl(_this)->m_vol_filter = (uint32_t)(sm_lowpass_update(&_impl(_this)->m_filter, (float)_impl(_this)->m_vol_raw));
// };

#define  ADC_VALUE_CALIB           0.992
void sm_sys_vol_update(sm_sys_vol_t* _this){

    if(!_this) return;
    uint32_t adc_value = sm_bsp_get_adc0_value(_impl(_this)->m_adc);
    _impl(_this)->m_vol_raw = (uint32_t)((float)adc_value* 3300.0f / 4096.0f * _impl(_this)->m_gain*ADC_VALUE_CALIB);
    _impl(_this)->m_vol_filter = (uint32_t)(sm_lowpass_update(&_impl(_this)->m_filter, (float)_impl(_this)->m_vol_raw));

    _impl(_this)->m_bat_cur = abs(sm_batter_current_get_value_raw(_impl(_this)->m_current));
  
    if(_impl(_this)->m_bat_cur < 500 ){

        _impl(_this)->m_vol_real = _impl(_this)->m_vol_filter;
    }
};

uint32_t sm_sys_vol_get_value_filter(sm_sys_vol_t* _this){

    if(!_this) return 0;

    return _impl(_this)->m_vol_filter;
}

uint32_t sm_sys_vol_get_value_raw(sm_sys_vol_t* _this){

    if(!_this) return 0;

    return _impl(_this)->m_vol_raw;
}

uint32_t sm_sys_vol_get_value_real(sm_sys_vol_t* _this){

    if(!_this) return 0;

    return _impl(_this)->m_vol_real;
}

