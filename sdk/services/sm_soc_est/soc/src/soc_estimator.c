/*
 * soc_estimator.c
 *
 *  Created on: Nov 5, 2025
 *      Author: My PC
 */

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "soc_estimator.h"
#include "soc_data.h"
#include "sm_math.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define SOC_DIVISOR					(10000)
#define SOC_HALF_DIVISOR      	 	(SOC_DIVISOR/2)
#ifdef NMC_21700_48X
#define SOC_UPPER_LIMIT      		(1000000000/SOC_DIVISOR)
#else
#define SOC_UPPER_LIMIT      		(battery_model_cfg.ocv_setting.ref[battery_model_cfg.ocv_setting.lut_size-1]/SOC_DIVISOR)
#endif
#define SOC_LOWER_LIMIT       	 	(0)
#define OFFSET_MAX_TOLERANCE		(uint64_t)(SOC_UPPER_LIMIT/10)
#define SOC_FLOAT_TO_INT			(SOC_UPPER_LIMIT/100)
#define SOC_HALF_INT				(500)
#define SOC_LOWER_INT				(150)
#define SOC_UPPER_INT				(850)

#define SIGMA_POINT_NUMERATOR		(15)
#define SIGMA_POINT_DENOMINATOR		(1000)

#define KALMAN_GAIN_RATIO			(100000000)
#define STATE_UPDATE_RATIO			(100000000)
#define STATE_COVARIANCE_RATIO_1	(100000000)
#define STATE_COVARIANCE_RATIO_2	(100000000)
//#define DEFAULT_STATE_COVARIANCE_SOC	(100000000000000)
//#define DEFAULT_STATE_COVARIANCE_RC1	(100000000000000)
//#define DEFAULT_MEASUREMENT_COVARIANCE	(10000000000000000)
//#define DEFAULT_M_WEIGHT_SIDE		(500)
//#define DEFAULT_C_WEIGHT_SIDE		(500)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function declarations
 **********************************************************************************************************************/

static soc_err_t soc_input_filter_reset(soc_ctrl_t * const p_ctrl);
static void soc_resister_init(soc_ctrl_t * const p_ctrl);
static void soc_register_reset(soc_ctrl_t * const p_ctrl);
static void soc_interface_reset(soc_ctrl_t * const p_ctrl);

static void soc_input_filter_update(soc_ctrl_t * const p_ctrl);
static void soc_stm_update(soc_ctrl_t * const p_ctrl);
static void soc_set_state(soc_ctrl_t * const p_ctrl, estimator_state_t state);
static void soc_register_update(soc_ctrl_t * const p_ctrl);
static soc_err_t soc_interface_update(soc_ctrl_t * const p_ctrl);

static void register_update(soc_ctrl_t * const p_ctrl);
static void time_update_sigma_points(soc_ctrl_t * const p_ctrl);

#if UKF_ESTIMATION
static void create_sigma_points(soc_ctrl_t * const p_ctrl);

static void predict_state(soc_ctrl_t * const p_ctrl);
static void sigma_point_errors(soc_ctrl_t * const p_ctrl);
static void time_update_state_covariance(soc_ctrl_t * const p_ctrl);
static void update_sigma_measurement(soc_ctrl_t * const p_ctrl);
static void predict_measurement(soc_ctrl_t * const p_ctrl);
static void sigma_measurement_errors(soc_ctrl_t * const p_ctrl);
static void update_measurement_covariance(soc_ctrl_t * const p_ctrl);
static void update_cross_covariance(soc_ctrl_t * const p_ctrl);
static void update_Kalman_gain(soc_ctrl_t * const p_ctrl);
static void update_state(soc_ctrl_t * const p_ctrl);
static void update_state_covariance(soc_ctrl_t * const p_ctrl);
#endif

static void soc_call_callback(soc_ctrl_t * p_ctrl, uint32_t soc, soc_event_t event);

static inline estimator_state_t soc_get_state(soc_ctrl_t * const p_ctrl)
{
	return p_ctrl->state;
}


/***********************************************************************************************************************
 * Private variables
 **********************************************************************************************************************/
static uint8_t i; // loop counter
#if UKF_ESTIMATION
static int64_t dt;
static uint8_t j; // loop counter
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
static soc_err_t soc_open(soc_ctrl_t * const p_ctrl, soc_cfg_t * p_cfg)
{
	soc_err_t err = SOC_SUCCESS;

	p_ctrl->p_cfg = p_cfg;
	p_ctrl->p_callback = p_cfg->p_callback;
	p_ctrl->p_context = p_cfg->p_context;
	p_ctrl->p_callback_memory = NULL;
	p_ctrl->p_model = p_cfg->p_model;
	p_ctrl->p_get_pack_voltage = p_cfg->p_get_voltage_mV;
	p_ctrl->p_get_pack_current = p_cfg->p_get_current_mA;

	/* Reset the input filter. */
	err = soc_input_filter_reset(p_ctrl);
	SOC_ERROR_RETURN(SOC_SUCCESS == err, err);
	p_ctrl->cell_voltage = p_ctrl->filter.filtered_pack_vol * p_ctrl->p_cfg->pack_cfg.pack_to_cell_vol_gain;
	p_ctrl->cell_current = 0;

	/* Open the battery model instance. */
	err = p_ctrl->p_model->p_api->open(p_ctrl->p_model->p_ctrl, p_ctrl->p_model->p_cfg);
	SOC_ERROR_RETURN(SOC_SUCCESS == err, err);

	/* Reset the SOC register. */
	soc_resister_init(p_ctrl);
	soc_register_reset(p_ctrl);

	p_ctrl->state = SOC_ST_UPDATE;
	p_ctrl->sys_cnt = 0;

	/* Reset the SOC interface. */
	soc_interface_reset(p_ctrl);

	p_ctrl->callback_soc = p_ctrl->intf.SOC;
	soc_call_callback(p_ctrl, p_ctrl->callback_soc, SOC_EVENT_OPEN);
	p_ctrl->open = SOC_OPEN;
	return err;
}

static soc_err_t soc_set(soc_ctrl_t * const p_ctrl, uint32_t const SOC)
{
	if (!p_ctrl->open)
	{
		return SOC_ERR_NOT_OPEN;
	}
	else
	{
		p_ctrl->p_model->p_ctrl->soc = SOC*SOC_FLOAT_TO_INT*SOC_DIVISOR;
		p_ctrl->cell_voltage = p_ctrl->p_model->p_ctrl->ocv_from_soc(p_ctrl->p_model->p_ctrl->p_cfg->ocv_setting);
		/* Reset the SOC register. */
		soc_register_reset(p_ctrl);
		p_ctrl->state = SOC_ST_UPDATE;
		p_ctrl->sys_cnt = 0;

		/* Reset the SOC interface. */
		soc_interface_reset(p_ctrl);

		p_ctrl->callback_soc = p_ctrl->intf.SOC;
		soc_call_callback(p_ctrl, p_ctrl->callback_soc, SOC_EVENT_RESET_COMPLETE);
		return SOC_SUCCESS;
	}
}

static soc_err_t soc_update(soc_ctrl_t * const p_ctrl)
{
	soc_err_t err = SOC_SUCCESS;

	if (!p_ctrl->open)
	{
		return SOC_ERR_NOT_OPEN;
	}
	else
	{
		/* Update the input filter. */
		soc_input_filter_update(p_ctrl);

		/* Update the SOC StateMachine. */
		soc_stm_update(p_ctrl);

		/* Update the SOC register. */
		soc_register_update(p_ctrl);

		/* Update the SOC interface. */
		err = soc_interface_update(p_ctrl);
	}

	if(p_ctrl->callback_soc != p_ctrl->intf.SOC)
	{
		p_ctrl->callback_soc = p_ctrl->intf.SOC;
		if(NULL != p_ctrl->p_callback)
		{
			soc_call_callback(p_ctrl, p_ctrl->callback_soc, SOC_EVENT_UPDATE_COMPLETE);
		}
	}
	return err;
}

static soc_err_t soc_callbackSet(soc_ctrl_t * const p_ctrl,
								void (* p_callback)(soc_callback_arg_t *),
								void const * const p_context,
								soc_callback_arg_t * const p_callback_memory)
{
	p_ctrl->p_callback = p_callback;
	p_ctrl->p_context = p_context;
	p_ctrl->p_callback_memory = p_callback_memory;
	return SOC_SUCCESS;
}


static soc_err_t soc_close(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->open = SOC_CLOSE;
	return SOC_SUCCESS;
}

static soc_err_t soc_input_filter_reset(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->filter.pack_vol = p_ctrl->p_get_pack_voltage();

	if (p_ctrl->filter.pack_vol > p_ctrl->p_cfg->pack_cfg.pack_max_voltage_mV)
	{
		p_ctrl->filter.pack_vol = p_ctrl->p_cfg->pack_cfg.pack_max_voltage_mV;
	}
	else if (p_ctrl->filter.pack_vol < p_ctrl->p_cfg->pack_cfg.pack_min_voltage_mV)
	{
		p_ctrl->filter.pack_vol = p_ctrl->p_cfg->pack_cfg.pack_min_voltage_mV;
	}
	p_ctrl->filter.total_pack_vol = 0;
	p_ctrl->filter.filtered_pack_vol = p_ctrl->filter.pack_vol;
	p_ctrl->filter.pack_cur = 0;
	p_ctrl->filter.total_pack_cur = 0;
	p_ctrl->filter.filtered_pack_cur = 0;
	p_ctrl->filter.cnt = 0;
    return SOC_SUCCESS;
}

static void soc_resister_init(soc_ctrl_t * const p_ctrl)
{
#if UKF_ESTIMATION
	switch (p_ctrl->p_cfg->weight.dist_m)
	{
	case DIST_AVERAGE:
		for (i = 0; i < UKF_SIGMA_FACTOR; i++)
		{
			p_ctrl->reg.m_weight[i] = 1;
		}
		p_ctrl->reg.m_weight_total = UKF_SIGMA_FACTOR;
		break;
	case DIST_WEIGHTED:
		p_ctrl->reg.m_weight[0] = -p_ctrl->p_cfg->weight.m_weight_side*UKF_SIGMA_FACTOR + 1;
		for (i = 1; i < UKF_SIGMA_FACTOR; i++)
		{
			p_ctrl->reg.m_weight[i] = p_ctrl->p_cfg->weight.m_weight_side;
		}
		p_ctrl->reg.m_weight_total = 1;
		break;
	default:
		break;
	}
	p_ctrl->reg.c_weight[0] = -p_ctrl->p_cfg->weight.c_weight_side*UKF_SIGMA_FACTOR - 2;
	for (i = 1; i < UKF_SIGMA_FACTOR; i++)
	{
		p_ctrl->reg.c_weight[i] = p_ctrl->p_cfg->weight.c_weight_side;
	}
#endif
}

static void soc_register_reset(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->reg.cnt = 0;
#if UKF_ESTIMATION
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		p_ctrl->reg.est_state[i] = 0;
		p_ctrl->reg.state_cov[i] = p_ctrl->p_cfg->state_cov.setting[i];
		p_ctrl->reg.kalman_gain[i] = 0;

	}
#endif
	p_ctrl->p_model->p_ctrl->ocv = p_ctrl->cell_voltage;
	p_ctrl->reg.est_state[0] = p_ctrl->p_model->p_ctrl->soc_from_ocv(p_ctrl->p_model->p_ctrl->p_cfg->ocv_setting);
}

static void soc_interface_reset(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->intf.SOC_f = (uint32_t) (p_ctrl->reg.est_state[0] / SOC_DIVISOR);
	p_ctrl->intf.cnt = 0;
	p_ctrl->intf.sleep_current = 0;
	p_ctrl->intf.last_SOC = p_ctrl->intf.SOC_f;
	p_ctrl->intf.offset = 0;
	if (p_ctrl->intf.last_SOC > SOC_UPPER_LIMIT)
	{
		p_ctrl->intf.last_SOC = SOC_UPPER_LIMIT;
	}
	if (p_ctrl->intf.last_SOC < SOC_LOWER_LIMIT)
	{
		p_ctrl->intf.last_SOC = SOC_LOWER_LIMIT;
	}

	p_ctrl->intf.mod = p_ctrl->intf.SOC_f % SOC_FLOAT_TO_INT;
	if (p_ctrl->intf.mod >= SOC_HALF_INT)
	{
		p_ctrl->intf.SOC = p_ctrl->intf.SOC_f / ((uint32_t)SOC_FLOAT_TO_INT) + 1;
	}
	else
	{
		p_ctrl->intf.SOC = p_ctrl->intf.SOC_f / ((uint32_t)SOC_FLOAT_TO_INT);
	}
}

static void soc_input_filter_update(soc_ctrl_t * const p_ctrl)
{
	uint32_t pack_voltage_mV = p_ctrl->p_cfg->p_get_voltage_mV();
	int32_t pack_current_mA = p_ctrl->p_cfg->p_get_current_mA();
	if (pack_voltage_mV > p_ctrl->p_cfg->pack_cfg.pack_min_voltage_mV
			&& pack_voltage_mV < p_ctrl->p_cfg->pack_cfg.pack_max_voltage_mV)
	{
		p_ctrl->filter.pack_vol = pack_voltage_mV;
	}
	if (pack_current_mA > p_ctrl->p_cfg->pack_cfg.pack_min_current_mA
			&& pack_current_mA < p_ctrl->p_cfg->pack_cfg.pack_max_current_mA)
	{
		p_ctrl->filter.pack_cur = pack_current_mA;
	}
	p_ctrl->filter.cnt++;
	p_ctrl->filter.total_pack_vol += p_ctrl->filter.pack_vol;
	p_ctrl->filter.total_pack_cur += p_ctrl->filter.pack_cur;
	if (p_ctrl->p_cfg->app_cfg.update_cnt_threshold > 0)
	{
		if (p_ctrl->filter.cnt >= p_ctrl->p_cfg->app_cfg.update_cnt_threshold)
		{
			p_ctrl->filter.filtered_pack_vol = p_ctrl->filter.total_pack_vol / p_ctrl->filter.cnt;
			p_ctrl->filter.filtered_pack_cur = p_ctrl->filter.total_pack_cur / p_ctrl->filter.cnt;
			p_ctrl->filter.total_pack_vol = 0;
			p_ctrl->filter.total_pack_cur = 0;
			p_ctrl->filter.cnt = 0;
			p_ctrl->callback_soc = p_ctrl->intf.SOC;
			soc_call_callback(p_ctrl, p_ctrl->callback_soc, SOC_EVENT_INPUT_UPDATE);
		}
	}
}

static void soc_stm_update(soc_ctrl_t * const p_ctrl)
{
	switch (soc_get_state(p_ctrl))
	{
	case SOC_ST_UPDATE:
		p_ctrl->sys_cnt++;
		if (sm_math_absolute_64t(p_ctrl->filter.pack_cur) > p_ctrl->p_cfg->app_cfg.cur_update_threshold_mA)
		{
			p_ctrl->sys_cnt = 0;
		}
		if (p_ctrl->sys_cnt >= p_ctrl->p_cfg->app_cfg.idle_cnt_threshold)
		{
			p_ctrl->sys_cnt = 0;
//			soc_set_state(p_ctrl, SOC_ST_SLEEP);
		}
		break;
	case SOC_ST_SLEEP:
		if (sm_math_absolute_64t(p_ctrl->filter.pack_cur) > p_ctrl->p_cfg->app_cfg.cur_update_threshold_mA)
		{
			soc_set_state(p_ctrl, SOC_ST_UPDATE);
		}
		break;
	default:
		break;
	}
}

static void soc_set_state(soc_ctrl_t * const p_ctrl, estimator_state_t state)
{
	p_ctrl->intf.cnt = 0;
	p_ctrl->intf.sleep_current = 0;
	p_ctrl->state = state;
#if SOC_CALIB_EN
	soc_register_reset(p_ctrl);
#endif
}



static void soc_register_update(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->reg.cnt++;
	switch (soc_get_state(p_ctrl))
	{
	case SOC_ST_UPDATE:
		if (p_ctrl->reg.cnt >= p_ctrl->p_cfg->app_cfg.update_cnt_threshold)
		{
			p_ctrl->reg.cnt = 0;
			p_ctrl->cell_voltage = p_ctrl->filter.filtered_pack_vol * p_ctrl->p_cfg->pack_cfg.pack_to_cell_vol_gain;
			p_ctrl->cell_current = p_ctrl->filter.filtered_pack_cur * p_ctrl->p_cfg->pack_cfg.pack_to_cell_cur_gain;
			register_update(p_ctrl);
		}
		break;
	case SOC_ST_SLEEP:
		if (p_ctrl->reg.cnt >= p_ctrl->p_cfg->app_cfg.idle_cnt_threshold)
		{
			p_ctrl->reg.cnt = 0;
			p_ctrl->cell_voltage = p_ctrl->filter.filtered_pack_vol * p_ctrl->p_cfg->pack_cfg.pack_to_cell_vol_gain;
			p_ctrl->cell_current = p_ctrl->filter.filtered_pack_cur * p_ctrl->p_cfg->pack_cfg.pack_to_cell_cur_gain;
//			soc_register_reset(p_ctrl);
		}
		break;
	default:
		break;
	}
}

static soc_err_t soc_interface_update(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->intf.last_SOC = p_ctrl->reg.est_state[0] / SOC_DIVISOR;
	if (p_ctrl->intf.last_SOC > SOC_UPPER_LIMIT)
	{
		p_ctrl->intf.last_SOC = SOC_UPPER_LIMIT;
	}
	if (p_ctrl->intf.last_SOC < SOC_LOWER_LIMIT)
	{
		p_ctrl->intf.last_SOC = SOC_LOWER_LIMIT;
	}
	p_ctrl->intf.offset = (int32_t) p_ctrl->intf.last_SOC - (int32_t) p_ctrl->intf.SOC_f;
	if (sm_math_absolute_64t((int64_t) p_ctrl->intf.offset) > OFFSET_MAX_TOLERANCE)
	{
		soc_open(p_ctrl, p_ctrl->p_cfg);
		return SOC_ERR_INVALID_DATA;
	}
	switch (soc_get_state(p_ctrl)) {
		case SOC_ST_UPDATE:
			if (sm_math_absolute_64t(p_ctrl->filter.filtered_pack_cur) > p_ctrl->p_cfg->intf_setting.filter_threshold_mA)
			{
				if (p_ctrl->intf.offset < 0
						&& p_ctrl->filter.filtered_pack_cur < p_ctrl->p_cfg->intf_setting.db_lower_threshold_mA)
				{
					p_ctrl->intf.SOC_f -= p_ctrl->p_cfg->intf_setting.soc_update_step;
				}
				if (p_ctrl->intf.offset > 0
						&& p_ctrl->filter.filtered_pack_cur > p_ctrl->p_cfg->intf_setting.db_upper_threshold_mA)
				{
					p_ctrl->intf.SOC_f += p_ctrl->p_cfg->intf_setting.soc_update_step;
				}
			}
			break;
		case SOC_ST_SLEEP:
			p_ctrl->intf.cnt++;
			p_ctrl->intf.sleep_current += p_ctrl->filter.filtered_pack_cur;
			if (p_ctrl->intf.cnt >= p_ctrl->p_cfg->intf_setting.sleep_cnt_threshold)
			{
				p_ctrl->intf.cnt = 0;
				if (p_ctrl->intf.offset < -p_ctrl->p_cfg->intf_setting.soc_sleep_step)
				{
					p_ctrl->intf.SOC_f -= (uint32_t) p_ctrl->p_cfg->intf_setting.soc_sleep_step;
				}
				if (p_ctrl->intf.offset > p_ctrl->p_cfg->intf_setting.soc_sleep_step
						&& p_ctrl->intf.sleep_current > p_ctrl->p_cfg->intf_setting.sleep_chg_threshold)
				{
					p_ctrl->intf.SOC_f += (uint32_t) p_ctrl->p_cfg->intf_setting.soc_sleep_step;
				}
				p_ctrl->intf.sleep_current = 0;
			}
			break;
		default:
			break;
	}
	p_ctrl->intf.mod = p_ctrl->intf.SOC_f % SOC_FLOAT_TO_INT;
	if (p_ctrl->intf.mod < SOC_LOWER_INT
			|| p_ctrl->intf.mod > SOC_UPPER_INT)
	{
		if (p_ctrl->intf.mod > SOC_HALF_INT)
		{
			p_ctrl->intf.SOC = p_ctrl->intf.SOC_f / ((uint32_t)SOC_FLOAT_TO_INT) + 1;
		}
		else
		{
			p_ctrl->intf.SOC = p_ctrl->intf.SOC_f / ((uint32_t)SOC_FLOAT_TO_INT);
		}
	}
	return SOC_SUCCESS;
}

static void register_update(soc_ctrl_t * const p_ctrl)
{
#if UKF_ESTIMATION
	create_sigma_points(p_ctrl);
#endif
	time_update_sigma_points(p_ctrl);

#if UKF_ESTIMATION
	predict_state(p_ctrl);
	sigma_point_errors(p_ctrl);
	time_update_state_covariance(p_ctrl);
	create_sigma_points(p_ctrl);
	update_sigma_measurement(p_ctrl);
	predict_measurement(p_ctrl);
	sigma_measurement_errors(p_ctrl);
	update_measurement_covariance(p_ctrl);
	update_cross_covariance(p_ctrl);
	update_Kalman_gain(p_ctrl);
	update_state(p_ctrl);
	update_state_covariance(p_ctrl);
#else
	p_ctrl->reg.est_state[0] = p_ctrl->reg.sig_point[0];
#endif
}

static void time_update_sigma_points(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_SIGMA_FACTOR; i++)
	{
		p_ctrl->p_model->p_ctrl->soc = p_ctrl->reg.sig_point[i];
		p_ctrl->p_model->p_ctrl->cell_current = p_ctrl->cell_current;
#if UKF_ESTIMATION
		for (j = 1; j < UKF_STATE_DIM; j ++)
		{
			p_ctrl->p_model->p_ctrl->est_voltage[j] = p_ctrl->reg.sig_point[j*UKF_SIGMA_FACTOR+i];
		}
#endif
		p_ctrl->p_model->p_api->update(p_ctrl->p_model->p_ctrl);

		p_ctrl->reg.sig_point[i] = p_ctrl->p_model->p_ctrl->soc;
#if UKF_ESTIMATION
		for (j = 1; j < UKF_STATE_DIM; j ++)
		{
			p_ctrl->reg.sig_point[j*UKF_SIGMA_FACTOR+i] = p_ctrl->p_model->p_ctrl->est_voltage[j];
		}
#endif
	}
}

#if UKF_ESTIMATION
static void create_sigma_points(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		for (j = 0; j < UKF_SIGMA_FACTOR; j++)
		{
			p_ctrl->reg.sig_point[i*UKF_SIGMA_FACTOR+j] = p_ctrl->reg.est_state[i];
		}
	}
	for (i = 0; i < UKF_STATE_DIM; i ++)
	{
		dt = sm_math_nearest_int_sqrt(p_ctrl->reg.state_cov[i]);
		dt = dt * SIGMA_POINT_NUMERATOR;
		dt = dt / SIGMA_POINT_DENOMINATOR;
		p_ctrl->reg.sig_point[i*UKF_SIGMA_FACTOR+i+1] += dt;
		p_ctrl->reg.sig_point[i*UKF_SIGMA_FACTOR+i+UKF_STATE_DIM+1] -= dt;
	}
}

static void predict_state(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		p_ctrl->reg.est_state[i] = 0;
	}
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		for (j = 0; j < UKF_SIGMA_FACTOR; j++)
		{
			p_ctrl->reg.est_state[i] += p_ctrl->reg.sig_point[i*UKF_SIGMA_FACTOR+j] * p_ctrl->reg.m_weight[j];
		}
	}
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		p_ctrl->reg.est_state[i] = p_ctrl->reg.est_state[i] / p_ctrl->reg.m_weight_total;
	}
}

static void sigma_point_errors(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		for (j = 0; j < UKF_SIGMA_FACTOR; j++)
		{
			p_ctrl->reg.sig_point_err[i*UKF_SIGMA_FACTOR+j] = p_ctrl->reg.est_state[i] - p_ctrl->reg.sig_point[i*UKF_SIGMA_FACTOR+j];
		}
	}
}

static void time_update_state_covariance(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		p_ctrl->reg.state_cov[i] = p_ctrl->p_cfg->state_cov.setting[i];
	}
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		for (j = 0; j < UKF_SIGMA_FACTOR; j++)
		{
			p_ctrl->reg.state_cov[i] += p_ctrl->reg.c_weight[j]*p_ctrl->reg.sig_point_err[i*UKF_SIGMA_FACTOR+j]*p_ctrl->reg.sig_point_err[i*UKF_SIGMA_FACTOR+j];
		}
	}
}

static void update_sigma_measurement(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_SIGMA_FACTOR; i++)
	{
		p_ctrl->p_model->p_ctrl->soc = p_ctrl->reg.sig_point[i];
		p_ctrl->reg.sig_meas[i] = p_ctrl->p_model->p_ctrl->ocv_from_soc(p_ctrl->p_model->p_ctrl->p_cfg->ocv_setting);
#if BATTERY_MODEL_R0
		p_ctrl->reg.sig_meas[i] += p_ctrl->p_model->p_ctrl->est_voltage[0];
#endif // BATTERY_MODEL_R0
		for (j = 1; j < UKF_STATE_DIM; j++)
		{
			p_ctrl->reg.sig_meas[i] += p_ctrl->reg.sig_point[j*UKF_SIGMA_FACTOR+i];
		}
#if HYS0_EN
		p_ctrl->reg.sig_meas[i] += p_ctrl->p_model->p_ctrl->Hys0*p_ctrl->p_model->p_ctrl->current_sign;
#endif // HYS0_EN
	}
}

static void predict_measurement(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->reg.est_meas = 0;
	for (i = 0; i < UKF_SIGMA_FACTOR; i++)
	{
		p_ctrl->reg.est_meas += p_ctrl->reg.m_weight[i]*p_ctrl->reg.sig_meas[i];
	}
	p_ctrl->reg.est_meas = p_ctrl->reg.est_meas/p_ctrl->reg.m_weight_total;
}

static void sigma_measurement_errors(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_SIGMA_FACTOR; i++)
	{
		p_ctrl->reg.sig_meas_err[i] = p_ctrl->reg.est_meas - p_ctrl->reg.sig_meas[i];
	}
}

static void update_measurement_covariance(soc_ctrl_t * const p_ctrl)
{
	p_ctrl->reg.meas_cov = p_ctrl->p_cfg->meas_cov;
	for (i = 0; i < UKF_SIGMA_FACTOR; i++)
	{
		p_ctrl->reg.meas_cov += p_ctrl->reg.c_weight[i]*p_ctrl->reg.sig_meas_err[i]*p_ctrl->reg.sig_meas_err[i];
	}
}

static void update_cross_covariance(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		p_ctrl->reg.cross_cov[i] = 0;
	}
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		for (j = 0; j < UKF_SIGMA_FACTOR; j++)
		{
			p_ctrl->reg.cross_cov[i] += p_ctrl->reg.c_weight[j]*p_ctrl->reg.sig_point_err[i*UKF_SIGMA_FACTOR+j]*p_ctrl->reg.sig_meas_err[j];
		}
	}
}

static void update_Kalman_gain(soc_ctrl_t * const p_ctrl)
{
	dt = p_ctrl->reg.meas_cov/KALMAN_GAIN_RATIO;
	if (dt != 0)
	{
		for (i = 0; i < UKF_STATE_DIM; i++)
		{
			p_ctrl->reg.kalman_gain[i] = p_ctrl->reg.cross_cov[i] / dt;
		}
	}
}

static void update_state(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		dt = p_ctrl->reg.kalman_gain[i] * (p_ctrl->cell_voltage - p_ctrl->reg.est_meas);
		p_ctrl->reg.est_state[i] += dt/STATE_UPDATE_RATIO;
	}
}

static void update_state_covariance(soc_ctrl_t * const p_ctrl)
{
	for (i = 0; i < UKF_STATE_DIM; i++)
	{
		dt = p_ctrl->reg.meas_cov/STATE_COVARIANCE_RATIO_1;
		dt = dt*p_ctrl->reg.kalman_gain[i];
		dt = dt/STATE_COVARIANCE_RATIO_2;
		p_ctrl->reg.state_cov[i] -= p_ctrl->reg.kalman_gain[i]*dt;
		if (p_ctrl->reg.state_cov[i] < 0)
		{
			p_ctrl->reg.state_cov[i] = p_ctrl->p_cfg->state_cov.setting[i];
			p_ctrl->reg.kalman_gain[i] = 0;
		}
	}
}

#endif

static void soc_call_callback(soc_ctrl_t * p_ctrl, uint32_t soc, soc_event_t event)
{
	soc_callback_arg_t args;

	soc_callback_arg_t * p_args = p_ctrl->p_callback_memory;
	if(NULL == p_args)
	{
		p_args = &args;
	}
	else
	{
		args = *p_args;
	}
	p_args->event = event;
	p_args->soc = soc;
	p_args->p_context = p_ctrl->p_context;

	p_ctrl->p_callback(p_args);

	if(NULL != p_ctrl->p_callback_memory)
	{
		*p_ctrl->p_callback_memory = args;
	}
}

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
const soc_api_t soc_api =
{
	.open = soc_open,
	.setSOC = soc_set,
	.update = soc_update,
	.callbackSet = soc_callbackSet,
	.close = soc_close
};
