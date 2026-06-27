/*
 * soc_estimator.h
 *
 *  Created on: Nov 5, 2025
 *      Author: My PC
 */

#ifndef INC_SOC_ESTIMATOR_H_
#define INC_SOC_ESTIMATOR_H_

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "soc_common.h"
#include "battery_model.h"
#include "soc_cfg.h"


/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** SOC Event codes */
typedef enum e_soc_event
{
	SOC_EVENT_OPEN				= (1UL << 0), ///< SOC initial event
	SOC_EVENT_UPDATE_COMPLETE	= (1UL << 1), ///< Update complete event
	SOC_EVENT_RESET_COMPLETE	= (1UL << 2), ///< Reset complete event
	SOC_EVENT_INPUT_UPDATE		= (1UL << 3), ///< Input update event
} soc_event_t;

/** SOC Application settings. */
typedef struct st_soc_app_cfg
{
	uint16_t update_cnt_threshold;
	uint32_t idle_cnt_threshold;
	uint64_t cur_update_threshold_mA;
} soc_app_cfg_t;

/** SOC Pack level settings. */
typedef struct st_soc_pack_cfg
{
	int64_t pack_to_cell_vol_gain;
	int64_t pack_to_cell_cur_gain;
	int64_t pack_max_voltage_mV;
	int64_t pack_min_voltage_mV;
	int64_t pack_max_current_mA;
	int64_t pack_min_current_mA;
} soc_pack_cfg_t;

#if UKF_ESTIMATION
typedef enum e_distribution_method
{
	DIST_AVERAGE = 0,
	DIST_WEIGHTED
} distribution_method_t;

typedef struct st_weight_setting
{
	distribution_method_t dist_m;
	uint32_t m_weight_side;
	uint32_t c_weight_side;
} weight_setting_t;

/** UKF State Co-variance settings. */
typedef union
{
	struct
	{
		int64_t soc_cov;					///< SOC Co-variance setting
#if BATTERY_MODEL_RC1
		int64_t u1_cov;						///< U1 Co-variance on RC pair 1 setting
#endif
#if BATTERY_MODEL_RC2
	    int64_t u2_cov;						///< U2 Co-variance on RC pair 2 setting
	#endif
#if BATTERY_MODEL_RC3
	    int64_t u3_cov;						///< U3 Co-variance on RC pair 3 setting
	#endif
#if BATTERY_MODEL_HYS
	    int64_t hys_cov;					///< UH Co-variance on hysteresis setting
	#endif
	};
	int64_t setting[UKF_STATE_DIM];
} state_cov_setting_t;
#endif

/** SOC Interface settings. */
typedef struct st_interface_setting
{
	uint64_t filter_threshold_mA;
	int64_t db_upper_threshold_mA;
	int64_t db_lower_threshold_mA;
	uint32_t soc_update_step;
	int32_t soc_sleep_step;
	uint32_t sleep_cnt_threshold;
	int64_t sleep_chg_threshold;
} interface_setting_t;

typedef struct st_soc_input_filter
{
	int64_t pack_vol;
	int64_t total_pack_vol;
	int64_t filtered_pack_vol;
	int64_t pack_cur;
	int64_t total_pack_cur;
	int64_t filtered_pack_cur;
	uint32_t cnt;
} input_filter_t;

typedef enum e_estimator_state
{
	SOC_ST_UPDATE = 0,
	SOC_ST_SLEEP
} estimator_state_t;

typedef struct st_soc_register
{
	int64_t est_state[UKF_STATE_DIM];
	int64_t sig_point[UKF_STATE_DIM*UKF_SIGMA_FACTOR];
#if UKF_ESTIMATION
	int64_t sig_point_err[UKF_STATE_DIM*UKF_SIGMA_FACTOR];
	int64_t m_weight[UKF_SIGMA_FACTOR];
	int64_t m_weight_total;
	int64_t state_cov[UKF_STATE_DIM];
	int64_t est_meas;
	int64_t sig_meas[UKF_SIGMA_FACTOR];
	int64_t sig_meas_err[UKF_SIGMA_FACTOR];
	int64_t c_weight[UKF_SIGMA_FACTOR];
	int64_t meas_cov;
	int64_t cross_cov[UKF_STATE_DIM];
	int64_t kalman_gain[UKF_STATE_DIM];
#endif
	uint32_t cnt;
} soc_register_t;

typedef struct st_soc_interface
{
	uint32_t SOC_f;
	uint32_t SOC;
	uint32_t cnt;
	int32_t offset;
	int64_t sleep_current;
	int64_t last_SOC;
	int64_t mod;
} soc_interface_t;

typedef struct st_soc_callback_arg
{
	soc_event_t 	event;		///< Event code
	uint32_t soc;
	void const * p_context;		///< Context provided to user during callback
} soc_callback_arg_t;

typedef struct st_soc_cfg
{
	soc_app_cfg_t app_cfg;
	soc_pack_cfg_t pack_cfg;
	battery_model_instance_t const * p_model;		///< To use battery model, link a battery model instance here.

#if UKF_ESTIMATION
	state_cov_setting_t state_cov;
	int64_t				meas_cov;
	weight_setting_t	weight;
#endif
	interface_setting_t intf_setting;
	uint32_t (* p_get_voltage_mV)(void);
	int32_t (* p_get_current_mA)(void);
	void (* p_callback)(soc_callback_arg_t * p_args); ///< Pointer to callback function
	void const * p_context;                           ///< User defined context passed into callback function
} soc_cfg_t;

typedef struct st_soc_ctrl
{
	uint32_t        	  			  open;
	soc_cfg_t		 				* p_cfg;
	battery_model_instance_t const  * p_model;
	int64_t				  			  cell_voltage;
	int64_t				  			  cell_current;
	input_filter_t		  			  filter;
	soc_interface_t		  			  intf;
	estimator_state_t	  			  state;
	uint32_t 			  			  sys_cnt;
	soc_register_t		  			  reg;
	uint32_t						  callback_soc;
	uint32_t 				  		  (* p_get_pack_voltage)(void);
	int32_t 				  		  (* p_get_pack_current)(void);
	void							  (* p_callback)(soc_callback_arg_t *); // Pointer to callback that is called when a soc_event_t occurs.
	soc_callback_arg_t				* p_callback_memory;					// Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.
	void const 						* p_context;							// Pointer to context to be passed into callback function.
} soc_ctrl_t;

typedef struct st_soc_api
{
	soc_err_t (* open)(soc_ctrl_t * const p_ctrl, soc_cfg_t * p_cfg);
	soc_err_t (* setSOC)(soc_ctrl_t * const p_ctrl, uint32_t const SOC);
	soc_err_t (* update)(soc_ctrl_t * const p_ctrl);
	soc_err_t (* callbackSet)(soc_ctrl_t * const p_ctrl, void (* p_callback)(soc_callback_arg_t *),
							  void const * const p_context, soc_callback_arg_t * const p_callback_memory);
	soc_err_t (* close)(soc_ctrl_t * const p_ctrl);
} soc_api_t;

typedef struct st_soc_instance
{
	soc_ctrl_t * p_ctrl;		///< Modified by driver
	soc_cfg_t * p_cfg;			///< Read-Only
	soc_api_t const * p_api;	///< Global, never modified
} soc_instance_t;

extern const soc_api_t soc_api;

#endif /* INC_SOC_ESTIMATOR_H_ */
