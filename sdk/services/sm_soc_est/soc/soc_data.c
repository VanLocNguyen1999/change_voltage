/*
 * soc_data.c
 *
 *  Created on: Oct 28, 2025
 *      Author: My PC
 */

#include "soc_data.h"

const battery_model_instance_t battery_model =
{
	.p_ctrl = &battery_model_ctrl,
	.p_cfg	= &battery_model_cfg,
	.p_api	= &battery_model_api
};

soc_ctrl_t soc_ctrl;

soc_cfg_t soc_cfg =
{
	.app_cfg.update_cnt_threshold = UPDATE_CNT_THRESHOLD,
	.app_cfg.idle_cnt_threshold = IDLE_CNT_THRESHOLD,
	.app_cfg.cur_update_threshold_mA = UPDATE_CURRENT_THRESHOLD_mA,

	.pack_cfg.pack_to_cell_vol_gain = 1000000/NUM_OF_SERIAL,
	.pack_cfg.pack_to_cell_cur_gain = 1000000/NUM_OF_PARALLEL,
	.pack_cfg.pack_max_voltage_mV = PACK_MAX_VOLTAGE_mV,
	.pack_cfg.pack_min_voltage_mV = PACK_MIN_VOLTAGE_mV,
	.pack_cfg.pack_max_current_mA = PACK_MAX_CURRENT_mA,
	.pack_cfg.pack_min_current_mA = PACK_MIN_CURRENT_mA,

#if UKF_ESTIMATION
	.weight.dist_m = UKF_DIST_METHOD_WEIGHT,
#if UKF_DIST_METHOD_WEIGHT
	.weight.m_weight_side = M_WEIGHT_SIDE,
	.weight.c_weight_side = C_WEIGHT_SIDE,
#else // UKF_DIST_METHOD_WEIGHT
	.weight.m_weight_side = 1,
	.weight.c_weight_side = 1,
#endif // UKF_DIST_METHOD_WEIGHT
#if SOC_COVARIANCE == COVARIANCE_LOW
	.state_cov.soc_cov = 10000000000000,
#elif SOC_COVARIANCE == COVARIANCE_MID
	.state_cov.soc_cov = 100000000000000,
#elif SOC_COVARIANCE == COVARIANCE_HIGH
	.state_cov.soc_cov = 2000000000000000,
#endif // SOC_COVARIANCE

#if BATTERY_MODEL_RC1
#if RC1_COVARIANCE == COVARIANCE_LOW
	.state_cov.u1_cov = 10000000000000,
#elif RC1_COVARIANCE == COVARIANCE_MID
	.state_cov.u1_cov = 100000000000000,
#elif RC1_COVARIANCE == COVARIANCE_HIGH
	.state_cov.u1_cov = 1000000000000000,
#endif // RC1_COVARIANCE
#endif //BATTERY_MODEL_RC1

#if BATTERY_MODEL_RC2
#if RC2_COVARIANCE == COVARIANCE_LOW
	.state_cov.u2_cov = 10000000000000,
#elif RC2_COVARIANCE == COVARIANCE_MID
	.state_cov.u2_cov = 100000000000000,
#elif RC2_COVARIANCE == COVARIANCE_HIGH
	.state_cov.u2_cov = 1000000000000000,
#endif // RC2_COVARIANCE
#endif // BATTERY_MODEL_RC2

#if BATTERY_MODEL_RC3
#if RC3_COVARIANCE == COVARIANCE_LOW
	.state_cov.u3_cov = 10000000000000,
#elif RC3_COVARIANCE == COVARIANCE_MID
	.state_cov.u3_cov = 100000000000000,
#elif RC3_COVARIANCE == COVARIANCE_HIGH
	.state_cov.u3_cov = 1000000000000000,
#endif // RC3_COVARIANCE
#endif // BATTERY_MODEL_RC3

#if BATTERY_MODEL_HYS
#if HYS_COVARIANCE == COVARIANCE_LOW
	.state_cov.hys_cov = 10000000000000,
#elif HYS_COVARIANCE == COVARIANCE_MID
	.state_cov.hys_cov = 100000000000000,
#elif HYS_COVARIANCE == COVARIANCE_HIGH
	.state_cov.hys_cov = 1000000000000000,
#endif // HYS_COVARIANCE
#endif // BATTERY_MODEL_HYS
	.meas_cov = 400000000000000,
#endif // UKF_ESTIMATION

	.intf_setting.filter_threshold_mA = FILTER_THRESHOLD_mA,
	.intf_setting.db_upper_threshold_mA = DB_UPPER_THRESHOLD_mA,
	.intf_setting.db_lower_threshold_mA = DB_LOWER_THRESHOLD_mA,
	.intf_setting.soc_update_step = SOC_UPDATE_STEP_f,
	.intf_setting.soc_sleep_step = SOC_SLEEP_STEP_f,
	.intf_setting.sleep_cnt_threshold = SLEEP_CNT_THRESHOLD_10mS,
	.intf_setting.sleep_chg_threshold = SLEEP_CHG_THRESHOLD_mAs,

	.p_model = &battery_model,
	.p_callback = soc_callback,
	.p_context = NULL,
	.p_get_voltage_mV = soc_get_voltage_mV,
	.p_get_current_mA = soc_get_current_mA,
};

const soc_instance_t app_soc =
{
	.p_ctrl = &soc_ctrl,
	.p_cfg = &soc_cfg,
	.p_api = &soc_api
};
