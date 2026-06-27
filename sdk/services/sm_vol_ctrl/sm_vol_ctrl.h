#include "sm_types.h"
#include "ti_msp_dl_config.h"
#include "sm_sys_voltage.h"
#include "sm_batter_current.h"

typedef void sm_vol_ctrl_t ;

sm_vol_ctrl_t* sm_vol_ctrl_create(sm_sys_vol_t* _sys_vol, sm_batter_current_t* m_bat_current);
int32_t sm_vol_ctrl_process(sm_vol_ctrl_t* this);