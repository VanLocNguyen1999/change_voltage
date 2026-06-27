#include "sm_types.h"
#include "sm_sys_voltage.h"

typedef void sm_soc_est_t ;

sm_soc_est_t* sm_soc_est_create(sm_sys_vol_t* _sys_vol);
int32_t sm_soc_est_process (sm_soc_est_t* this);
int32_t sm_soc_est_get_soc_value (sm_soc_est_t* this);