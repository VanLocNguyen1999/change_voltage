/*
 * battery_model.h
 *
 *  Created on: Nov 5, 2025
 *      Author: My PC
 */

#ifndef INC_BATTERY_MODEL_H_
#define INC_BATTERY_MODEL_H_

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

/* Includes board and MCU related header files. */
#include "soc_common.h"
#include "soc_cfg.h"

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Value type definition */
typedef enum e_value_type
{
	PARAM_TYPE_FIXED = 0,
	PARAM_TYPE_ARRAY
} value_type_t;

/** Parameter definition */
typedef struct st_parameter
{
	value_type_t type;
	uint8_t lut_size;
	int64_t inter_up;
	int64_t inter_down;
	int64_t const * value;
	int64_t const * ref;
} parameter_t;

/** Battery Model Configuration */
typedef struct st_battery_model_cfg
{
	int64_t nominal_capacity_Ams;
	int64_t dt;
	int64_t (* soc_from_ocv)(const parameter_t);
	parameter_t ocv_setting;
	int64_t (* ocv_from_soc)(const parameter_t);
#if UKF_ESTIMATION
#if BATTERY_MODEL_R0
	parameter_t R0_setting;
	int64_t (* r0_from_soc)(const parameter_t);
#endif
#if BATTERY_MODEL_RC1
	parameter_t R1_setting;
	int64_t (* r1_from_soc)(const parameter_t);
	parameter_t tau1_setting;
	int64_t (* tau1_from_soc)(const parameter_t);
#endif
#if BATTERY_MODEL_RC2
	parameter_t R2_setting;
	int64_t (* r2_from_soc)(const parameter_t);
	parameter_t tau2_setting;
	int64_t (* tau2_from_soc)(const parameter_t);
#endif
#if BATTERY_MODEL_RC3
	parameter_t R3_setting;
	int64_t (* r3_from_soc)(const parameter_t);
#if C3_CHG_EN
	parameter_t tau3Chg_setting;
	int64_t (* tau3chg_from_soc)(const parameter_t);
	int64_t Chg_current_threshold;
#endif
	parameter_t tau3Dsg_setting;
	int64_t (* tau3dsg_from_soc)(const parameter_t);
	int64_t Dsg_current_threshold;
	parameter_t tau30_setting;
	int64_t (* tau30_from_soc)(const parameter_t);
#endif
#if BATTERY_MODEL_HYS
	parameter_t Hys_setting;
	int64_t (* hys_from_soc)(const parameter_t);
	uint64_t Hys0_db_threshold;
#if HYS0_EN
	parameter_t Hys0_setting;
	int64_t (* hys0_from_soc)(const parameter_t);
#endif
#endif
#endif
} battery_model_cfg_t;

/** Cell Model control block.  Allocate an instance specific control block to pass into the Cell Model API calls.
 */
typedef struct st_battery_model_ctrl
{
	uint32_t  open;
	battery_model_cfg_t const * p_cfg;
	int64_t (* soc_from_ocv)(const parameter_t);
	int64_t (* ocv_from_soc)(const parameter_t);
	int64_t cell_current;
	int64_t soc;
	int64_t ocv;
#if UKF_ESTIMATION
#if BATTERY_MODEL_R0
	int64_t R0;
	int64_t (* r0_from_soc)(const parameter_t);
#endif // BATTERY_MODEL_R0
#if BATTERY_MODEL_RC1
	int64_t R1_current;
	int64_t R1;
	int64_t (* r1_from_soc)(const parameter_t);
	int64_t tau1;
	int64_t (* tau1_from_soc)(const parameter_t);
#endif // BATTERY_MODEL_RC1
#if BATTERY_MODEL_RC2
	int64_t R2_current;
	int64_t R2;
	int64_t (* r2_from_soc)(const parameter_t);
	int64_t tau2;
	int64_t (* tau2_from_soc)(const parameter_t);
#endif // BATTERY_MODEL_RC2
#if BATTERY_MODEL_RC3
	int64_t R3_current;
	int64_t R3;
	int64_t (* r3_from_soc)(const parameter_t);
	int64_t tau3;
#if C3_CHG_EN
	int64_t (* tau3chg_from_soc)(const parameter_t);
#endif // C3_CHG_EN
	int64_t (* tau3dsg_from_soc)(const parameter_t);
	int64_t (* tau30_from_soc)(const parameter_t);
#endif // BATTERY_MODEL_RC3
#if BATTERY_MODEL_HYS
	int64_t Hys_aplitude;
	int64_t Hys;
	int64_t (* hys_from_soc)(const parameter_t);
#if HYS0_EN
	int64_t current_sign;
	int64_t Hys0;
	int64_t (* hys0_from_soc)(const parameter_t);
#endif // HYS0_EN
#endif // BATTERY_MODEL_HYS
	int64_t est_voltage[BATTERY_MODEL_R0 + BATTERY_PARAMS_NUM];
#endif // UKF_ESTIMATION
} battery_model_ctrl_t;

/** Shared Interface definition for Cell Model */
typedef struct st_cell_model_api
{
	soc_err_t (* open)(battery_model_ctrl_t * const p_ctrl, battery_model_cfg_t const * const p_cfg);

	soc_err_t (* update)(battery_model_ctrl_t * const p_ctrl);

	soc_err_t (* close)(battery_model_ctrl_t * const p_ctrl);
} battery_model_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_battery_model_instance
{
	battery_model_ctrl_t * p_ctrl;			///< Pointer to the control structure for this instance
	battery_model_cfg_t const * p_cfg;		///< Pointer to the configuration structure for this instance
	battery_model_api_t const * p_api;		///< Pointer to the API structure for this instance
} battery_model_instance_t;

extern const battery_model_api_t battery_model_api;

#endif /* INC_BATTERY_MODEL_H_ */
