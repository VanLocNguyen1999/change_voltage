/*
 * soc_cfg.h
 *
 *  Created on: Nov 6, 2025
 *      Author: My PC
 */

#ifndef CFG_SOC_CFG_H_
#define CFG_SOC_CFG_H_

/** Macro Definition**/
#define CFG_DIS  				(0)
#define CFG_EN   				(1)

#define FIXED					(0)
#define ARRAY					(1)

/***********************************************************************************************************************
 * PARAM INIT MACRO
 *
 * Use this macro to create compile-time initializer expressions that
 * GCC accepts in file-scope initializers.
 **********************************************************************************************************************/
#define PARAM_INIT(_type, _size, _up, _down, _val, _ref) \
{ \
    .type       = (_type), \
    .lut_size   = (_size), \
    .inter_up   = (_up), \
    .inter_down = (_down), \
    .value      = (_val), \
    .ref        = (_ref)  \
}

#define COVARIANCE_LOW			0
#define COVARIANCE_MID			1
#define COVARIANCE_HIGH			2
/** End of Macro Definition**/

/**Begin of SOC Estimation Configuration **/
#define UKF_ESTIMATION			CFG_EN
#define UKF_DIST_METHOD_WEIGHT	CFG_DIS
#if UKF_DIST_METHOD_WEIGHT
#define M_WEIGHT_SIDE			500
#define C_WEIGHT_SIDE			500
#endif // UKF_DIST_METHOD_WEIGHT
#define SOC_CALIB_EN			CFG_DIS
/**End of SOC Estimation Configuration **/

/** Begin of SOC Application settings. */
#define UPDATE_CNT_THRESHOLD			(60)
#define TIMER_INTERRUPT_TIC				(10) // 10 mS
/** These time settings must be consistent with the timer-interrupt interval */
#define BATTERY_MODEL_STEP				UPDATE_CNT_THRESHOLD*TIMER_INTERRUPT_TIC
#define IDLE_CNT_THRESHOLD				(180000) // 30ph
#define UPDATE_CURRENT_THRESHOLD_mA		(100)
/** End of SOC Application settings. */

/** Begin of SOC Pack settings. */
#define NUM_OF_SERIAL					(19)
#define NUM_OF_PARALLEL					(1)
#define PACK_MAX_VOLTAGE_mV				(69350)
#define PACK_MIN_VOLTAGE_mV				(47000)
#define PACK_MAX_CURRENT_mA				(30000)
#define PACK_MIN_CURRENT_mA				(-80000)
/** End of SOC Pack settings. */

/** Begin of SOC Interface settings. */
#define FILTER_THRESHOLD_mA				(0)
#define DB_UPPER_THRESHOLD_mA			(100)
#define DB_LOWER_THRESHOLD_mA			(-100)
#define SOC_UPDATE_STEP_f				(1)
#define SOC_SLEEP_STEP_f				(100)
#define SLEEP_CNT_THRESHOLD_10mS		(3000)	// 30s
#define SLEEP_CHG_THRESHOLD_mAs			(300000)// 300As
/** End of SOC Interface settings. */

/**Battery Type Setting **/
#define LFP_40130FS
//#define NMC_21700_48X

/**Battery Model Configuration **/
#if UKF_ESTIMATION
#define SOC_COVARIANCE			COVARIANCE_HIGH
#define BATTERY_MODEL_R0		CFG_EN
#define BATTERY_MODEL_RC1		CFG_EN
#define BATTERY_MODEL_RC2		CFG_EN
#define BATTERY_MODEL_RC3		CFG_DIS
#define BATTERY_MODEL_HYS		CFG_DIS
#define BATTERY_PARAMS_NUM		(BATTERY_MODEL_RC1+BATTERY_MODEL_RC2+BATTERY_MODEL_RC3+BATTERY_MODEL_HYS)

#if BATTERY_MODEL_R0
#define R0_VALUE_TYPE			ARRAY
#endif

#if BATTERY_MODEL_RC1
#define R1_VALUE_TYPE			FIXED
#define R1_DECAY				CFG_DIS
#define TAU1_VALUE_TYPE			FIXED
#define RC1_COVARIANCE			COVARIANCE_HIGH
#endif

#if BATTERY_MODEL_RC2
#define R2_VALUE_TYPE			FIXED
#define R2_DECAY				CFG_DIS
#define TAU2_VALUE_TYPE			FIXED
#define RC2_COVARIANCE			COVARIANCE_HIGH
#endif

#if BATTERY_MODEL_RC3
#define R3_VALUE_TYPE			ARRAY
#define R3_DECAY				CFG_EN
#define C3_CHG_EN				CFG_EN
#if C3_CHG_EN
#define TAU3CHG_VALUE_TYPE		ARRAY
#endif
#define TAU3DSG_VALUE_TYPE		ARRAY
#define TAU30_VALUE_TYPE		ARRAY
#define RC3_COVARIANCE			COVARIANCE_MID
#endif

#if BATTERY_MODEL_HYS
#define HYS_VALUE_TYPE			FIXED
#define HYS0_EN					CFG_EN
#if HYS0_EN
#define HYS0_VALUE_TYPE			ARRAY
#endif
#define HYS_COVARIANCE			COVARIANCE_MID
#endif

#endif

/**Auto-Generated Configuration Section -- Do not edit**/
/**If using NMC_21700_48X, overwrite the proper working Configuration **/
#ifdef NMC_21700_48X
#if UKF_ESTIMATION

#if BATTERY_MODEL_R0
#undef R0_VALUE_TYPE
#else
#undef BATTERY_MODEL_R0
#define BATTERY_MODEL_R0		CFG_EN
#endif
#define R0_VALUE_TYPE			FIXED

#if BATTERY_MODEL_RC1
#undef R1_VALUE_TYPE
#undef R1_DECAY
#undef TAU1_VALUE_TYPE
#undef RC1_COVARIANCE
#else
#undef BATTERY_MODEL_RC1
#define BATTERY_MODEL_RC1		CFG_EN
#endif
#define R1_VALUE_TYPE			FIXED
#define R1_DECAY				CFG_DIS
#define TAU1_VALUE_TYPE			FIXED
#define RC1_COVARIANCE			COVARIANCE_MID

#if BATTERY_MODEL_RC2
#undef R2_VALUE_TYPE
#undef R2_DECAY
#undef TAU2_VALUE_TYPE
#undef RC2_COVARIANCE
#undef BATTERY_MODEL_RC2
#define BATTERY_MODEL_RC2		CFG_DIS
#endif

#if BATTERY_MODEL_RC3
#undef R3_VALUE_TYPE
#undef R3_DECAY
#if C3_CHG_EN
#undef TAU3CHG_VALUE_TYPE
#undef C3_CHG_EN
#endif
#undef TAU3DSG_VALUE_TYPE
#undef TAU30_VALUE_TYPE
#undef RC3_COVARIANCE
#undef BATTERY_MODEL_RC3
#define BATTERY_MODEL_RC3		CFG_DIS
#endif

#if BATTERY_MODEL_HYS
#undef HYS_VALUE_TYPE
#if HYS0_EN
#undef HYS0_VALUE_TYPE
#undef HYS0_EN
#endif
#undef HYS_COVARIANCE
#undef BATTERY_MODEL_HYS
#define BATTERY_MODEL_HYS		CFG_DIS
#endif

#undef BATTERY_PARAMS_NUM
#define BATTERY_PARAMS_NUM		(BATTERY_MODEL_RC1+BATTERY_MODEL_RC2+BATTERY_MODEL_RC3+BATTERY_MODEL_HYS)

#endif
#endif
/**End of overwrite **/

#if NUM_OF_SERIAL
#else
#undef NUM_OF_SERIAL
#define NUM_OF_SERIAL			(16)
#endif

#if NUM_OF_PARALLEL
#else
#undef NUM_OF_PARALLEL
#define NUM_OF_PARALLEL			(4)
#endif

#ifndef BATTERY_PARAMS_NUM
#define BATTERY_PARAMS_NUM		(0)
#endif

#define UKF_STATE_DIM			(1+BATTERY_PARAMS_NUM)
#define UKF_SIGMA_FACTOR		(1+2*UKF_STATE_DIM)

/**End of Auto-Generated Configuration Section **/

#endif /* CFG_SOC_CFG_H_ */
