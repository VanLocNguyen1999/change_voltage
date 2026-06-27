#include "sm_vol_ctrl.h"
#include "sm_bsp.h"
#include "sm_elapsed_timer.h"

#define _impl(x)            ((sm_vol_ctrl_impl_t*)(x))
#define MAX_CTL_LV              4
#define TIME_OUT_PAUSE          10000

typedef struct vol_level_prof{
    uint32_t vol_up;
    uint32_t vol_down;
} vol_level_prof_t;

typedef struct sm_vol_ctrl_impl{

    sm_sys_vol_t* m_sys_vol;
    sm_batter_current_t* m_current;
    uint32_t m_vol;
    int32_t m_vol_lv;

    uint32_t m_vol_real;

    elapsed_timer_t m_timeout;
} sm_vol_ctrl_impl_t;

static sm_vol_ctrl_impl_t g_vol_ctrl;
// static vol_level_prof_t m_prof[MAX_CTL_LV] = {
//     {.vol_down = 62500, .vol_up = 100000},  // LV0
//     {.vol_down = 62000, .vol_up = 62500},  // LV0
//     {.vol_down = 60500, .vol_up = 61500},  // LV0
//     {.vol_down = 0,     .vol_up = 60500}
// };
static vol_level_prof_t m_prof[MAX_CTL_LV] = {
    {.vol_down = 62500, .vol_up = 100000},  // LV0
    {.vol_down = 62000, .vol_up = 62500},  // LV0
    {.vol_down = 61000, .vol_up = 61500},  // LV0
    {.vol_down = 0,     .vol_up = 61000}
};
static float m_vol_delta[MAX_CTL_LV] = {0, 4.5, 6, 7};

static int32_t sm_vol_ctrl(sm_vol_ctrl_impl_t* this, float delta_vol);
sm_vol_ctrl_t* sm_vol_ctrl_create(sm_sys_vol_t* _sys_vol, sm_batter_current_t* m_bat_current){
    
    if(!_sys_vol) return  NULL;

    g_vol_ctrl.m_sys_vol = _sys_vol;
    g_vol_ctrl.m_current = m_bat_current;
    g_vol_ctrl.m_vol_real = 0;
    g_vol_ctrl.m_vol_lv = -1;
    elapsed_timer_resetz(&g_vol_ctrl.m_timeout, TIME_OUT_PAUSE);
    sm_vol_ctrl(&g_vol_ctrl,0);
    return &g_vol_ctrl;
}

static int32_t sm_vol_ctrl(sm_vol_ctrl_impl_t* this, float delta_vol){

    if(!this || delta_vol < 0) return  -1;
    if(delta_vol < 500){

        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 500 && delta_vol < 1000) {

        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN );
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN);
    }else if (delta_vol >= 1000 && delta_vol < 2000) {

        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 2000 && delta_vol < 3000) {
        
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 3000 && delta_vol < 4000) {
        
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 4000 && delta_vol < 5000) {
        
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 5000 && delta_vol < 6000) {
        
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 5000 && delta_vol < 6000) {
        
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else if (delta_vol >= 6000 && delta_vol < 7000) {
        
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
        DL_GPIO_setPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }else {
        DL_GPIO_clearPins(GPIO_CTL_PORT, GPIO_CTL_LV1_PIN|GPIO_CTL_LV2_PIN|GPIO_CTL_LV3_PIN |GPIO_CTL_LV4_PIN);
    }
    return  0;
}

static float sm_vol_get_delta_vol(sm_vol_ctrl_impl_t* this){

    if(!this) return  0;
    for(uint8_t i = 0; i < MAX_CTL_LV; i ++){
        if(_impl(this)->m_vol_real <= m_prof[i].vol_up && _impl(this)->m_vol_real > m_prof[i].vol_down) {

            return m_vol_delta[i];
        }
    }
    return  0;
}

int32_t sm_vol_ctrl_process(sm_vol_ctrl_t* this){

    if(!this) return -1;
    if(elapsed_timer_get_remain(&_impl(this)->m_timeout)) 
        return 0;
    elapsed_timer_reset(&_impl(this)->m_timeout);
    _impl(this)->m_vol_real = sm_sys_vol_get_value_real(_impl(this)->m_sys_vol);
    uint32_t vol_cur = sm_sys_vol_get_value_filter(_impl(this)->m_sys_vol);

    uint32_t delta_cur = 0;
    if(_impl(this)->m_vol_real > vol_cur) {

        delta_cur = _impl(this)->m_vol_real - vol_cur;
    }else {

        delta_cur = vol_cur - _impl(this)->m_vol_real;
    }
    float delta_vol = sm_vol_get_delta_vol(this) - delta_cur;

    if(sm_vol_ctrl(this, delta_vol) < 0)
    {
        return -1;
    }
    return 0;
}