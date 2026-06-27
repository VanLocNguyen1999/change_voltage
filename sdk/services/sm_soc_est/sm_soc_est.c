#include "sm_soc_est.h"
#include "sm_elapsed_timer.h"
#include "soc_data.h"

#define _impl(x)            ((sm_soc_est_impl_t*)(x))
#define TIME_DETECT_VOL     100
#define DELTA_DETECT_VOL    50

#define TIME_DETECT_CUR     1000*60
typedef struct soc_ocv_unit{
    uint32_t soc;
    uint32_t vol;
} soc_ocv_unit_t;

typedef struct sm_soc_est_impl{

    sm_sys_vol_t* m_sys_vol;
    soc_instance_t m_soc_ins;
    bool m_soc_open_flag;
    uint32_t m_soc;
    uint32_t m_vol_current;
    uint32_t m_vol;
    uint32_t m_current_avg;
    float    m_rint;
    uint8_t    m_pin_numbs;
    elapsed_timer_t m_timeout;
} sm_soc_est_impl_t;

static sm_soc_est_impl_t g_soc_est;

sm_soc_est_t* sm_soc_est_create(sm_sys_vol_t* _sys_vol){
    
    if(!_sys_vol) return  NULL;
    g_soc_est.m_sys_vol = _sys_vol;
    g_soc_est.m_soc_ins = app_soc;
    g_soc_est.m_soc = 0;
    g_soc_est.m_vol_current = 0;
    g_soc_est.m_vol = 0;
    g_soc_est.m_current_avg = 0;
    g_soc_est.m_rint = 100.0f;
    g_soc_est.m_pin_numbs = 1;
    g_soc_est.m_soc_open_flag = false;
    elapsed_timer_resetz(&g_soc_est.m_timeout,TIME_DETECT_VOL);
    return  &g_soc_est;
}

static void sm_soc_est_start (sm_soc_est_t* this, uint32_t vol){

    if(!this ||  _impl(this)->m_soc_open_flag) return ;

    int32_t delta = _impl(this)->m_vol_current - vol;
    _impl(this)->m_vol_current = vol;
    if(abs(delta) > DELTA_DETECT_VOL){
        elapsed_timer_resetz(&_impl(this)->m_timeout,TIME_DETECT_VOL);
    }

    if(!elapsed_timer_get_remain(&_impl(this)->m_timeout) && !_impl(this)->m_soc_open_flag){

        elapsed_timer_resetz(&_impl(this)->m_timeout,TIME_DETECT_CUR);
        _impl(this)->m_soc_open_flag = true;
        _impl(this)->m_vol = vol;
        _impl(this)->m_soc_ins.p_api->open(&soc_ctrl,&soc_cfg);
    }

}

int32_t sm_soc_est_process (sm_soc_est_t* this){

    if(!this) return -1;
    uint32_t vol = sm_sys_vol_get_value_filter(_impl(this)->m_sys_vol);
    sm_soc_est_start(this,vol);


    if(_impl(this)->m_soc_open_flag) {
        if(!elapsed_timer_get_remain(&_impl(this)->m_timeout)){

        uint32_t dela_vol = _impl(this)->m_vol - vol;
        _impl(this)->m_vol = vol;
        _impl(this)->m_current_avg = (float)dela_vol/_impl(this)->m_rint/_impl(this)->m_pin_numbs;
        elapsed_timer_resetz(&_impl(this)->m_timeout,TIME_DETECT_CUR);
        }
        _impl(this)->m_soc_ins.p_api->update(&soc_ctrl);
        return 1;
    }
    return -1;
}
int32_t sm_soc_est_get_soc_value (sm_soc_est_t* this){

    if(!this) return 0;
    return _impl(this)->m_soc;
}
void soc_callback(soc_callback_arg_t *p_agr){

    g_soc_est.m_soc = p_agr->soc;  
}

uint32_t soc_get_voltage_mV(void){

    return g_soc_est.m_vol_current; 
}

int32_t soc_get_current_mA(void){
    return 0; 
}

