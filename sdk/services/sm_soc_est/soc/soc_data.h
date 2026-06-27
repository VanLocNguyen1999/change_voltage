/*
 * soc_data.h
 *
 *  Created on: Oct 28, 2025
 *      Author: My PC
 */

#ifndef SOC_DATA_H_
#define SOC_DATA_H_

#include "battery_model.h"
#include "soc_estimator.h"

/** Battery Model Instance. */
extern const battery_model_instance_t battery_model;

/** Access the Battery Model instance using these structures when calling API functions directly (::p_api is not used). */
extern battery_model_ctrl_t battery_model_ctrl;
extern const battery_model_cfg_t battery_model_cfg;

/** SOC Estimate Instance. */
extern const soc_instance_t app_soc;

/** Access the SOC Estimate instance using these structures when calling API functions directly (::p_api is not used). */
extern soc_ctrl_t soc_ctrl;
extern soc_cfg_t soc_cfg;

#ifndef soc_callback
void soc_callback(soc_callback_arg_t *p_agr);
#endif

#ifndef soc_get_voltage_mV
uint32_t soc_get_voltage_mV(void);
#endif

#ifndef soc_get_current_mA
int32_t soc_get_current_mA(void);
#endif

#endif /* SOC_DATA_H_ */
