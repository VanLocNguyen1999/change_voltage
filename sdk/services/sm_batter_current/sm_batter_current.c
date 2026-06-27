#include "sm_batter_current.h"
#include "sm_lowpass_filter.h"
#include "sm_bsp.h"

#define _impl(x)            ((sm_batter_current_impl_t*)(x))

#define FILTER_TAU      0.05f        // hằng số thời gian (s)
#define FILTER_TS       0.001f     // tần số cập nhật (Hz)

// module_hall_current
#define B_CF__CS__HALL_MAX_CURRENT				(400.0f)
#define B_CF__CS__HALL_MAX_VOLTAGE_OUPUT		(4.5f)
#define B_CF__CS__HALL_REF_VOLTAGE_OUPUT		(2.5f)
#define B_CF__CS__HALL_GAIN						(5.0f / 3.0f)
#define ADC_VREF							    (3300.0f)

#define ADC_CHECK_OFSET_NUMBER					(5)
typedef struct sm_batter_current_impl{

    float m_gain;
    int32_t m_current_raw;
    int32_t m_current_filter;

    uint32_t m_adc_offset;
    uint32_t offset_update_counter;
    bool adc_offset_check;
    sm_lowpass_f_t m_filter;
} sm_batter_current_impl_t;

static sm_batter_current_impl_t g_batter_current;

sm_batter_current_t* sm_batter_current_create(void){
    
    g_batter_current.m_current_raw = 0;
    g_batter_current.m_current_filter = 0;
    float i_hall_gain = B_CF__CS__HALL_MAX_CURRENT /((B_CF__CS__HALL_MAX_VOLTAGE_OUPUT
			- B_CF__CS__HALL_REF_VOLTAGE_OUPUT)/ B_CF__CS__HALL_GAIN);
	float i_phase_adc_gain = ADC_VREF/4096;
	float i_phase_gain = (i_phase_adc_gain * i_hall_gain);
    g_batter_current.m_gain = i_phase_gain;
    g_batter_current.m_adc_offset = sm_bsp_get_adc2_value(ADC12_0_INST);
    sm_lowpass_init(&g_batter_current.m_filter,0,FILTER_TAU,FILTER_TS);
    g_batter_current.m_adc_offset = 0;
    g_batter_current.adc_offset_check = false;
    return  &g_batter_current;
}
// #define  ADC_VALUE_OFFSET           15
// void sm_sys_vol_update(sm_sys_vol_t* _this){

//     if(!_this) return;
//     uint32_t adc_value = sm_bsp_get_adc_value(_impl(_this)->m_adc);
//     adc_value = (adc_value > ADC_VALUE_OFFSET) ? (adc_value - ADC_VALUE_OFFSET) : adc_value;
//     _impl(_this)->m_vol_raw = (uint32_t)((float)adc_value* 3300.0f / 4096.0f * _impl(_this)->m_gain);
//     _impl(_this)->m_vol_filter = (uint32_t)(sm_lowpass_update(&_impl(_this)->m_filter, (float)_impl(_this)->m_vol_raw));
// };

void sm_batter_current_update(sm_batter_current_t* _this){

    if(!_this) return;
    uint32_t adc_value = sm_bsp_get_adc2_value(ADC12_0_INST);
    if(!_impl(_this)->adc_offset_check){
        _impl(_this)->offset_update_counter ++;
        _impl(_this)->m_adc_offset = _impl(_this)->m_adc_offset + adc_value;
        if(_impl(_this)->offset_update_counter >= ADC_CHECK_OFSET_NUMBER){
            _impl(_this)->m_adc_offset = (uint32_t)(_impl(_this)->m_adc_offset / _impl(_this)->offset_update_counter)  ;
            _impl(_this)->adc_offset_check = true;
        }
        return;
    }

    _impl(_this)->m_current_raw = (int32_t)((float)(adc_value - _impl(_this)->m_adc_offset)* _impl(_this)->m_gain);
    _impl(_this)->m_current_filter = (int32_t)(sm_lowpass_update(&_impl(_this)->m_filter, (float)_impl(_this)->m_current_raw));
};

int32_t sm_batter_current_get_value_filter(sm_batter_current_t* _this){

    if(!_this) return 0;

    return _impl(_this)->m_current_filter;
}

int32_t sm_batter_current_get_value_raw(sm_batter_current_t* _this){

    if(!_this) return 0;

    return _impl(_this)->m_current_raw;
}