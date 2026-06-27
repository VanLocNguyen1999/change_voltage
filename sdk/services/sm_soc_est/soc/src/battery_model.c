/*
 * battery_model.c
 *
 *  Created on: Nov 5, 2025
 *      Author: My PC
 */

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "battery_model.h"
#include "sm_math.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define PARAM_MULTIPLICATION			(1000000)
#define HYS_EXPONENTIAL					(996671)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function declarations
 **********************************************************************************************************************/
#if BATTERY_MODEL_RC1 || BATTERY_MODEL_RC2 || BATTERY_MODEL_RC3
static void RC_dynamic_step(int64_t * R_current,
							int64_t const current,
							int64_t const tau,
							int64_t const dt);
#endif
#if BATTERY_MODEL_HYS
static void HYS_dynamic_step( int64_t * amplitude,
							int64_t const current_sign,
							int64_t const dt);
#endif

/***********************************************************************************************************************
 * Private variables
 **********************************************************************************************************************/
#if UKF_ESTIMATION
static uint8_t i; // loop counter
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

static soc_err_t battery_model_open(battery_model_ctrl_t * const p_ctrl, battery_model_cfg_t const * const p_cfg)
{
	p_ctrl->p_cfg = p_cfg;
	p_ctrl->ocv_from_soc = p_cfg->ocv_from_soc;
	p_ctrl->soc_from_ocv = p_cfg->soc_from_ocv;
#if BATTERY_MODEL_R0
	p_ctrl->r0_from_soc = p_cfg->r0_from_soc;
#endif // BATTERY_MODEL_R0
#if BATTERY_MODEL_RC1
	p_ctrl->r1_from_soc = p_cfg->r1_from_soc;
	p_ctrl->tau1_from_soc = p_cfg->tau1_from_soc;
#endif // BATTERY_MODEL_RC1
#if BATTERY_MODEL_RC2
	p_ctrl->r2_from_soc = p_cfg->r2_from_soc;
	p_ctrl->tau2_from_soc = p_cfg->tau2_from_soc;
#endif // BATTERY_MODEL_RC2
#if BATTERY_MODEL_RC3
	p_ctrl->r3_from_soc = p_cfg->r3_from_soc;
#if C3_CHG_EN
	p_ctrl->tau3chg_from_soc = p_cfg->tau3chg_from_soc;
#endif // C3_CHG_EN
	p_ctrl->tau3dsg_from_soc = p_cfg->tau3dsg_from_soc;
	p_ctrl->tau30_from_soc = p_cfg->tau30_from_soc;
#endif // BATTERY_MODEL_RC3
#if BATTERY_MODEL_HYS
	p_ctrl->hys_from_soc = p_cfg->hys_from_soc;
#if HYS0_EN
	p_ctrl->hys0_from_soc = p_cfg->hys0_from_soc;
	p_ctrl->current_sign = 0;
#endif // HYS0_EN
#endif // BATTERY_MODEL_HYS
	p_ctrl->open = SOC_OPEN;
	return SOC_SUCCESS;
}

static soc_err_t battery_model_update(battery_model_ctrl_t * const p_ctrl)
{
	if (!p_ctrl->open)
	{
		return SOC_ERR_NOT_OPEN;
	}
	else
	{
		const int64_t dQ_Ams = p_ctrl->cell_current*p_ctrl->p_cfg->dt;
		p_ctrl->soc += dQ_Ams/p_ctrl->p_cfg->nominal_capacity_Ams;
#if UKF_ESTIMATION
		i = 0;
#if BATTERY_MODEL_R0
		p_ctrl->R0 = p_ctrl->r0_from_soc(p_ctrl->p_cfg->R0_setting);
		p_ctrl->est_voltage[i] = p_ctrl->cell_current*p_ctrl->R0;
		p_ctrl->est_voltage[i] = p_ctrl->est_voltage[i]/PARAM_MULTIPLICATION;
		i++;
#endif // BATTERY_MODEL_R0
#if BATTERY_MODEL_RC1
		p_ctrl->R1 = p_ctrl->r1_from_soc(p_ctrl->p_cfg->R1_setting);
		p_ctrl->tau1 = p_ctrl->tau1_from_soc(p_ctrl->p_cfg->tau1_setting);
		p_ctrl->R1_current = p_ctrl->est_voltage[i]*PARAM_MULTIPLICATION;
		p_ctrl->R1_current = p_ctrl->R1_current/p_ctrl->R1;
		RC_dynamic_step(&p_ctrl->R1_current, p_ctrl->cell_current,
				p_ctrl->tau1, p_ctrl->p_cfg->dt);
		p_ctrl->est_voltage[i] = p_ctrl->R1_current*p_ctrl->R1/PARAM_MULTIPLICATION;
		i++;
#endif // BATTERY_MODEL_RC1
#if BATTERY_MODEL_RC2
		p_ctrl->R2 = p_ctrl->r2_from_soc(p_ctrl->p_cfg->R2_setting);
		p_ctrl->tau2 = p_ctrl->tau2_from_soc(p_ctrl->p_cfg->tau2_setting);
		p_ctrl->R2_current = p_ctrl->est_voltage[i]*PARAM_MULTIPLICATION;
		p_ctrl->R2_current = p_ctrl->R2_current/p_ctrl->R2;
		RC_dynamic_step(&p_ctrl->R2_current, p_ctrl->cell_current,
				p_ctrl->tau2, p_ctrl->p_cfg->dt);
		p_ctrl->est_voltage[i] = p_ctrl->R2_current*p_ctrl->R2/PARAM_MULTIPLICATION;
		i++;
#endif // BATTERY_MODEL_RC2
#if BATTERY_MODEL_RC3
		p_ctrl->R3 = p_ctrl->r3_from_soc(p_ctrl->p_cfg->R3_setting);
#if C3_CHG_EN
		if (p_ctrl->cell_current > p_ctrl->p_cfg->Chg_current_threshold)
		{
			p_ctrl->tau3 = p_ctrl->tau3chg_from_soc(p_ctrl->p_cfg->tau3Chg_setting);
		}
		else
#endif // C3_CHG_EN
		if (p_ctrl->cell_current < p_ctrl->p_cfg->Dsg_current_threshold)
		{
			p_ctrl->tau3 = p_ctrl->tau3dsg_from_soc(p_ctrl->p_cfg->tau3Dsg_setting);
		}
		else
		{
			p_ctrl->tau3 = p_ctrl->tau30_from_soc(p_ctrl->p_cfg->tau30_setting);
		}
		p_ctrl->R3_current = p_ctrl->est_voltage[i]*PARAM_MULTIPLICATION;
		p_ctrl->R3_current = p_ctrl->R3_current/p_ctrl->R3;
		RC_dynamic_step(&p_ctrl->R3_current, p_ctrl->cell_current,
				p_ctrl->tau3, p_ctrl->p_cfg->dt);
		p_ctrl->est_voltage[i] = p_ctrl->R3_current*p_ctrl->R3/PARAM_MULTIPLICATION;
		i++;
#endif // BATTERY_MODEL_RC3
#if BATTERY_MODEL_HYS
		p_ctrl->Hys = p_ctrl->hys_from_soc(p_ctrl->p_cfg->Hys_setting);
		if (sm_math_absolute_64t(p_ctrl->cell_current) > p_ctrl->p_cfg->Hys0_db_threshold)
		{
			p_ctrl->current_sign = sm_math_sign_64(p_ctrl->cell_current);
		}
#if HYS0_EN
		p_ctrl->Hys0 = p_ctrl->hys0_from_soc(p_ctrl->p_cfg->Hys0_setting);
#endif // HYS0_EN
		p_ctrl->Hys_aplitude = (PARAM_MULTIPLICATION*p_ctrl->est_voltage[i])/p_ctrl->Hys;
		if (p_ctrl->Hys_aplitude > PARAM_MULTIPLICATION)
		{
			p_ctrl->Hys_aplitude = PARAM_MULTIPLICATION;
		}
		if (p_ctrl->Hys_aplitude < -PARAM_MULTIPLICATION)
		{
			p_ctrl->Hys_aplitude = -PARAM_MULTIPLICATION;
		}
		if (sm_math_absolute_64t(p_ctrl->cell_current) > p_ctrl->p_cfg->Hys0_db_threshold)
		{
			HYS_dynamic_step(&p_ctrl->Hys_aplitude, p_ctrl->current_sign, p_ctrl->p_cfg->dt);
		}
		p_ctrl->est_voltage[i] = (p_ctrl->Hys_aplitude*p_ctrl->Hys)/PARAM_MULTIPLICATION;
#endif // BATTERY_MODEL_HYS
#endif // UKF_ESTIMATION
	}
	return SOC_SUCCESS;
}


static soc_err_t battery_model_close(battery_model_ctrl_t * const p_ctrl)
{
	p_ctrl->open = SOC_CLOSE;
	return SOC_SUCCESS;
}

#if BATTERY_MODEL_RC1 || BATTERY_MODEL_RC2 || BATTERY_MODEL_RC3
static void RC_dynamic_step(int64_t * R_current,
							int64_t const current,
							int64_t const tau,
							int64_t const dt)
{
	const int64_t nominator = sm_math_exponent_i(-dt, tau, PARAM_MULTIPLICATION);

	*R_current = *R_current*nominator;
	*R_current += current*(PARAM_MULTIPLICATION - nominator);
	*R_current = *R_current/PARAM_MULTIPLICATION;
}
#endif
#if BATTERY_MODEL_HYS
static void HYS_dynamic_step(int64_t * amplitude,
							int64_t const current_sign,
							int64_t const dt)
{
	if (current_sign != 0)
	{
		*amplitude = *amplitude * HYS_EXPONENTIAL;
		*amplitude += current_sign*PARAM_MULTIPLICATION*(PARAM_MULTIPLICATION - HYS_EXPONENTIAL);
		*amplitude = *amplitude/PARAM_MULTIPLICATION;
	}
}
#endif

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

const battery_model_api_t battery_model_api =
{
	.open = battery_model_open,
	.update = battery_model_update,
	.close = battery_model_close
};
