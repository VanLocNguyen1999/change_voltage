#include "ti_msp_dl_config.h"
#include "sm_bsp.h"
#include "sm_sys_voltage.h"
#include "sm_vol_ctrl.h"
#include "sm_soc_est.h"
#include "sm_batter_current.h"
#include "sm_time_utils.h"

volatile uint32_t vol = 0;
volatile int32_t current = 0;
volatile uint32_t time_check = 0;
volatile uint32_t vol_real = 0;
volatile int64_t sys_tick = 0;

static int32_t timer0_update_1ms(void* arg);
static int32_t timer1_update_10ms(void* arg);
int64_t get_tick_count();
typedef struct change_voltage {

    sm_sys_vol_t* m_vol_sys;
    sm_vol_ctrl_t* m_vol_ctrl; 
    sm_soc_est_t* m_soc_est;
    sm_batter_current_t* m_current;
}change_voltage_t;

static change_voltage_t g_change_voltage = {
    .m_vol_ctrl = NULL,
    .m_vol_sys = NULL
};
int main(void){

    /* Power on GPIO, initialize pins as digital outputs */
    sm_bsp_init();
    ADC12_Regs* adc = sm_bsp_get_vol_adc_chanel();
    g_change_voltage.m_current = sm_batter_current_create();
    g_change_voltage.m_vol_sys = sm_sys_vol_create(adc,g_change_voltage.m_current);
    g_change_voltage.m_soc_est = sm_soc_est_create(g_change_voltage.m_vol_sys); 
    g_change_voltage.m_vol_ctrl = sm_vol_ctrl_create(g_change_voltage.m_vol_sys, g_change_voltage.m_current);

    sm_bsp_set_time0_callback(timer0_update_1ms,&g_change_voltage);
    sm_bsp_set_time1_callback(timer1_update_10ms,&g_change_voltage);
    while (1) {
        sm_bsp_adc_process(ADC12_0_INST);
    }
}

int64_t get_tick_count(){
    return sys_tick;
}
void SysTick_Handler (void){
    sys_tick++;
}

static int32_t timer0_update_1ms(void* arg){

    change_voltage_t* app = (change_voltage_t*)arg;
    sm_sys_vol_update(app->m_vol_sys);
    sm_vol_ctrl_process(app->m_vol_ctrl);
    sm_batter_current_update(app->m_current);
    vol = sm_sys_vol_get_value_filter(app->m_vol_sys);
    vol_real = sm_sys_vol_get_value_real(app->m_vol_sys);
    current = sm_batter_current_get_value_filter(app->m_current);
    return 0;
}

static int32_t timer1_update_10ms(void* arg){

(void)arg;
    // time_check ++;
    // change_voltage_t* app = (change_voltage_t*)arg;
    // return sm_soc_est_process(app->m_soc_est);
    return 0;
}