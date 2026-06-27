#include "sm_types.h"
#include "ti_msp_dl_config.h"

typedef void sm_batter_current_t ;

sm_batter_current_t* sm_batter_current_create(void);
void sm_batter_current_update(sm_batter_current_t* _this);
int32_t sm_batter_current_get_value_filter(sm_batter_current_t* _this);
int32_t sm_batter_current_get_value_raw(sm_batter_current_t* _this);