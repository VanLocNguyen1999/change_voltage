/*
 * LFP_40130FS.c
 *
 *  Created on: Oct 27, 2025
 *      Author: ADC
 *
 *  Rewritten to use macro-based parameter initializers so GCC accepts
 *  file-scope struct initializers that reference parameter blocks.
 */

#include "soc_cfg.h"
#include "soc_data.h"

#ifdef LFP_40130FS

/***********************************************************************************************************************
 * Nominal Capacity
 **********************************************************************************************************************/
//#define NOMINAL_CAPACITY_Ams		72000000 // 20(Ah)*3600000 = 72000000(Ams)
#define NOMINAL_CAPACITY_Ams		54000000 // 15(Ah)*3600000 = 54000000(Ams)

/***********************************************************************************************************************
 * Begin of OCV Configuration
 **********************************************************************************************************************/
#define OCV_VALUE_TYPE			ARRAY
#define OCV_LUT_SIZE			21
#define OCV_INTER_UP			5
#define OCV_INTER_DOWN			6

static const int64_t ocv_values_lut[OCV_LUT_SIZE] =
{
		3000000000, 3126831600, 3209141200, 3230323200, 3255852400, 3273920000, 3287253200,
		3295146600, 3297041600, 3298772200, 3300068000, 3302743800, 3305542400, 3311825600,
		3321321200, 3322860000, 3323936000, 3324944600, 3326237600, 3333897600, 3360000000
};

static const int64_t ocv_ref_lut[OCV_LUT_SIZE] =
{
		10000000,  50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#define LFP_OCV_INIT \
    PARAM_INIT(OCV_VALUE_TYPE, OCV_LUT_SIZE, OCV_INTER_UP, OCV_INTER_DOWN, ocv_values_lut, ocv_ref_lut)

/***********************************************************************************************************************
 * End of OCV Configuration
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Begin of R0 Configuration
 **********************************************************************************************************************/
#if BATTERY_MODEL_R0
#if R0_VALUE_TYPE
//#define R0_LUT_SIZE				21
//#define R0_INTER_UP				0
//#define R0_INTER_DOWN			0

//static const int64_t r0_value_lut[R0_LUT_SIZE] =
//{
//		2150, 1856, 1845, 1807, 1750, 1723, 1756,
//		1732, 1788, 1788, 1771, 1754, 1751, 1713,
//		1659, 1660, 1673, 1683, 1700, 1653, 1802
//};

//static const int64_t r0_ref_lut[R0_LUT_SIZE] =
//{
//		0,		   50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
//		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
//		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
//};

#define R0_LUT_SIZE				8
#define R0_INTER_UP				0
#define R0_INTER_DOWN			0

static const int64_t r0_value_lut[R0_LUT_SIZE] =
{
		3800, 3800, 3500, 3300, 3000, 2800, 2500, 2200
};

static const int64_t r0_ref_lut[R0_LUT_SIZE] =
{
		0, 700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#else // R0_VALUE_TYPE
#define R0_LUT_SIZE				1
#define R0_INTER_UP				0
#define R0_INTER_DOWN			0
static const int64_t r0_value_lut[1] = {3800};
static const int64_t r0_ref_lut[1] = {0};

#endif // R0_VALUE_TYPE

#define LFP_R0_INIT \
    PARAM_INIT(R0_VALUE_TYPE, R0_LUT_SIZE, R0_INTER_UP, R0_INTER_DOWN, r0_value_lut, r0_ref_lut)

#endif // BATTERY_MODEL_R0
/***********************************************************************************************************************
 * End of R0 Configuration
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Begin of RC1 Configuration
 **********************************************************************************************************************/
#if BATTERY_MODEL_RC1
/** Begin of R1 Configuration**/
#if R1_VALUE_TYPE
#define R1_LUT_SIZE				21
#define R1_INTER_UP				0
#define R1_INTER_DOWN			0
static const int64_t r1_value_lut[R1_LUT_SIZE] =
{
		6300, 5850, 4750, 4700, 4600, 4400, 4250,
		4450, 4450, 4450, 4400, 4400, 4300, 4200,
		4050, 3800, 3550, 3200, 3050, 2700, 2850
};
static const int64_t r1_ref_lut[R1_LUT_SIZE] =
{
		0,		   50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#else // R1_VALUE_TYPE
#define R1_LUT_SIZE				1
#define R1_INTER_UP				0
#define R1_INTER_DOWN			0
static const int64_t r1_value_lut[1] = {2500};
static const int64_t r1_ref_lut[1] = {0};

#endif // R1_VALUE_TYPE

#define LFP_R1_INIT \
    PARAM_INIT(R1_VALUE_TYPE, R1_LUT_SIZE, R1_INTER_UP, R1_INTER_DOWN, r1_value_lut, r1_ref_lut)

/** End of R1 Configuration**/

/** Begin of C1 Configuration**/
#if TAU1_VALUE_TYPE
#define TAU1_LUT_SIZE			21
#define TAU1_INTER_UP			0
#define TAU1_INTER_DOWN			0
static const int64_t tau1_value_lut[TAU1_LUT_SIZE] =
{
		10000, 10000, 10000, 10000, 10000, 10000, 10000,
		10000, 10000, 10000, 10000, 10000, 10000, 10000,
		10000, 10000, 10000, 10000, 10000, 10000, 10000
};
static const int64_t tau1_ref_lut[TAU1_LUT_SIZE] =
{
		0,		   50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#else // TAU1_VALUE_TYPE
#define TAU1_LUT_SIZE				1
#define TAU1_INTER_UP				0
#define TAU1_INTER_DOWN			0
static const int64_t tau1_value_lut[1] = {5000};
static const int64_t tau1_ref_lut[1] = {0};

#endif // TAU1_VALUE_TYPE

#define LFP_TAU1_INIT \
    PARAM_INIT(TAU1_VALUE_TYPE, TAU1_LUT_SIZE, TAU1_INTER_UP, TAU1_INTER_DOWN, tau1_value_lut, tau1_ref_lut)

/** End of C1 Configuration**/
#endif // BATTERY_MODEL_RC1
/***********************************************************************************************************************
 * End of RC1 Configuration
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Begin of RC2 Configuration
 **********************************************************************************************************************/
#if BATTERY_MODEL_RC2
/** Begin of R2 Configuration**/
#if R2_VALUE_TYPE
#define R2_LUT_SIZE				21
#define R2_INTER_UP				0
#define R2_INTER_DOWN			0
static const int64_t r2_value_lut[R2_LUT_SIZE] =
{
		5900, 5600, 5550, 5400, 5300, 5250, 5200,
		5150, 5100, 5050, 5050, 5050, 5050, 5050,
		5150, 5000, 4700, 4650, 4400, 4250, 4200
};
static const int64_t r2_ref_lut[R2_LUT_SIZE] =
{
		0,		   50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#else // R2_VALUE_TYPE
#define R2_LUT_SIZE				1
#define R2_INTER_UP				0
#define R2_INTER_DOWN			0
static const int64_t r2_value_lut[1] = {3000};
static const int64_t r2_ref_lut[1] = {0};

#endif // R2_VALUE_TYPE

#define LFP_R2_INIT \
    PARAM_INIT(R2_VALUE_TYPE, R2_LUT_SIZE, R2_INTER_UP, R2_INTER_DOWN, r2_value_lut, r2_ref_lut)

/** End of R2 Configuration**/

/** Begin of C2 Configuration**/
#if TAU2_VALUE_TYPE
#define TAU2_LUT_SIZE			21
#define TAU2_INTER_UP			0
#define TAU2_INTER_DOWN			0
static const int64_t tau2_value_lut[TAU2_LUT_SIZE] =
{
		95616, 95616, 56165, 56006, 45798, 43217, 42907,
		40997, 40002, 39031, 41698, 44044, 34074, 42738,
		52985, 48362, 35033, 33719, 32003, 31351, 38480
};
static const int64_t tau2_ref_lut[TAU2_LUT_SIZE] =
{
		0,		   50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#else // TAU2_VALUE_TYPE
#define TAU2_LUT_SIZE				1
#define TAU2_INTER_UP				0
#define TAU2_INTER_DOWN			0
static const int64_t tau2_value_lut[1] = {50000};
static const int64_t tau2_ref_lut[1] = {0};

#endif // TAU2_VALUE_TYPE

#define LFP_TAU2_INIT \
    PARAM_INIT(TAU2_VALUE_TYPE, TAU2_LUT_SIZE, TAU2_INTER_UP, TAU2_INTER_DOWN, tau2_value_lut, tau2_ref_lut)

/** End of C2 Configuration**/
#endif // BATTERY_MODEL_RC2
/***********************************************************************************************************************
 * End of RC2 Configuration
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Begin of RC3 Configuration
 **********************************************************************************************************************/
#if BATTERY_MODEL_RC3
/** Begin of R3 Configuration**/
#if R3_VALUE_TYPE
#define R3_LUT_SIZE				20
#define R3_INTER_UP				4
#define R3_INTER_DOWN			4
static const int64_t r3_value_lut[R3_INTER_UP] = {};
static const int64_t r3_ref_lut[R3_INTER_UP] = {};

#else // R3_VALUE_TYPE
#define R3_LUT_SIZE				1
#define R3_INTER_UP				0
#define R3_INTER_DOWN			0
static const int64_t r3_value_lut[1] = {};
static const int64_t r3_ref_lut[1] = {};

#endif // R3_VALUE_TYPE

#define LFP_R3_INIT \
    PARAM_INIT(R3_VALUE_TYPE, R3_LUT_SIZE, R3_INTER_UP, R3_INTER_DOWN, r3_value_lut, r3_ref_lut)

/** End of R3 Configuration**/

/** Begin of C3 Configuration**/
/** Begin of C3CHG Configuration**/
#if C3_CHG_EN
#define C3_CHG_DB_THRESHOLD		5
#if TAU3CHG_VALUE_TYPE
#define TAU3CHG_LUT_SIZE		20
#define TAU3CHG_INTER_UP		4
#define TAU3CHG_INTER_DOWN		4
static const int64_t tau3chg_value_lut[TAU3CHG_LUT_SIZE] = {};
static const int64_t tau3chg_ref_lut[TAU3CHG_LUT_SIZE] = {};

#else // TAU3CHG_VALUE_TYPE
#define TAU3CHG_LUT_SIZE			1
#define TAU3CHG_INTER_UP			0
#define TAU3CHG_INTER_DOWN		0
static const int64_t tau3chg_value_lut[1] = {};
static const int64_t tau3chg_ref_lut[1] = {};

#endif // TAU3CHG_VALUE_TYPE

#define LFP_TAU3CHG_INIT \
    PARAM_INIT(TAU3CHG_VALUE_TYPE, TAU3CHG_LUT_SIZE, TAU3CHG_INTER_UP, TAU3CHG_INTER_DOWN, tau3chg_value_lut, tau3chg_ref_lut)

#endif // C3_CHG_EN
/** End of C3CHG Configuration**/

/** Begin of C3DSG Configuration**/
#define C3_DSG_DB_THRESHOLD		-5
#if TAU3DSG_VALUE_TYPE
#define TAU3DSG_LUT_SIZE			20
#define TAU3DSG_INTER_UP			4
#define TAU3DSG_INTER_DOWN		4
static const int64_t tau3dsg_value_lut[TAU3DSG_LUT_SIZE] = {};
static const int64_t tau3dsg_ref_lut[TAU3DSG_LUT_SIZE] = {};

#else // TAU3DSG_VALUE_TYPE
#define TAU3DSG_LUT_SIZE			1
#define TAU3DSG_INTER_UP			0
#define TAU3DSG_INTER_DOWN		0
static const int64_t tau3dsg_value_lut[1] = {};
static const int64_t tau3dsg_ref_lut[1] = {};

#endif // TAU3DSG_VALUE_TYPE

#define LFP_TAU3DSG_INIT \
    PARAM_INIT(TAU3DSG_VALUE_TYPE, TAU3DSG_LUT_SIZE, TAU3DSG_INTER_UP, TAU3DSG_INTER_DOWN, tau3dsg_value_lut, tau3dsg_ref_lut)

/** End of C3DSG Configuration**/

/** Begin of C30 Configuration**/
#if TAU30_VALUE_TYPE
#define TAU30_LUT_SIZE			20
#define TAU30_INTER_UP			4
#define TAU30_INTER_DOWN			4
static const int64_t tau30_value_lut[TAU30_LUT_SIZE] = {};
static const int64_t tau30_ref_lut[TAU30_LUT_SIZE] = {};

#else // TAU30_VALUE_TYPE
#define TAU30_LUT_SIZE			1
#define TAU30_INTER_UP			0
#define TAU30_INTER_DOWN			0
static const int64_t tau30_value_lut[1] = {};
static const int64_t tau30_ref_lut[1] = {};

#endif // TAU30_VALUE_TYPE

#define LFP_TAU30_INIT \
    PARAM_INIT(TAU30_VALUE_TYPE, TAU30_LUT_SIZE, TAU30_INTER_UP, TAU30_INTER_DOWN, tau30_value_lut, tau30_ref_lut)

/** End of C30 Configuration**/
/** End of C3 Configuration**/
#endif // BATTERY_MODEL_RC3
/***********************************************************************************************************************
 * End of RC3 Configuration
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Begin of HYS Configuration
 **********************************************************************************************************************/
#if BATTERY_MODEL_HYS
#define HYS0_DB_THRESHOLD		100000000
#if HYS_VALUE_TYPE
#define HYS_LUT_SIZE			20
#define HYS_INTER_UP			4
#define HYS_INTER_DOWN			4
static const int64_t hys_value_lut[HYS_LUT_SIZE] = {};
static const int64_t hys_ref_lut[HYS_LUT_SIZE] = {};

#else // HYS_VALUE_TYPE
#define HYS_LUT_SIZE			1
#define HYS_INTER_UP			0
#define HYS_INTER_DOWN			0
static const int64_t hys_value_lut[1] = {100};
static const int64_t hys_ref_lut[1] = {0};

#endif // HYS_VALUE_TYPE

#define LFP_HYS_INIT \
    PARAM_INIT(HYS_VALUE_TYPE, HYS_LUT_SIZE, HYS_INTER_UP, HYS_INTER_DOWN, hys_value_lut, hys_ref_lut)

/** Begin of HYS0 Configuration**/
#if HYS0_EN
#if HYS0_VALUE_TYPE
#define HYS0_LUT_SIZE			21
#define HYS0_INTER_UP			0
#define HYS0_INTER_DOWN			0
static const int64_t hys0_value_lut[HYS0_LUT_SIZE] =
{
		145400000,	23382400,	11090800,	9282800,	13703600,	15830000,	13074800,
		7021399,	6114400,	6243800,	6312000,	6684200,	7901600,	5422400,
		3878800,	3460000,	3535999,	3255400,	2854400,	10608400,	11950000
};
static const int64_t hys0_ref_lut[HYS0_LUT_SIZE] =
{
		0,		   50000000,  100000000, 150000000, 200000000, 250000000, 300000000,
		350000000, 400000000, 450000000, 500000000, 550000000, 600000000, 650000000,
		700000000, 750000000, 800000000, 850000000, 900000000, 950000000, 1000000000,
};

#else // HYS0_VALUE_TYPE
#define HYS0_LUT_SIZE			1
#define HYS0_INTER_UP			0
#define HYS0_INTER_DOWN			0
static const int64_t hys0_value_lut[1] = {};
static const int64_t hys0_ref_lut[1] = {};

#endif // HYS0_VALUE_TYPE

#define LFP_HYS0_INIT \
    PARAM_INIT(HYS0_VALUE_TYPE, HYS0_LUT_SIZE, HYS0_INTER_UP, HYS0_INTER_DOWN, hys0_value_lut, hys0_ref_lut)

#endif // HYS0_EN
/** End of HYS0 Configuration**/
#endif // BATTERY_MODEL_HYS
/***********************************************************************************************************************
 * End of HYS Configuration
 **********************************************************************************************************************/

battery_model_ctrl_t battery_model_ctrl;

static int64_t get_soc_from_ocv(const parameter_t ocv_cfg)
{
	uint16_t index;
	for (index = 0; index < ocv_cfg.lut_size - 1; index++)
	{
		if (battery_model_ctrl.ocv <= ocv_cfg.value[index])
		{
			break;
		}
	}
	return ocv_cfg.ref[index];
}

static int64_t get_param_from_soc(const parameter_t param_cfg)
{
	int64_t result;
	uint16_t index;
	if (param_cfg.type == PARAM_TYPE_ARRAY)
	{
		for (index = 0; index < param_cfg.lut_size; index++)
		{
			if (battery_model_ctrl.soc < param_cfg.ref[index])
			{
				break;
			}
		}

		/* Lower boundary: below lowest reference */
		if (index == 0)
		{
			const int64_t dt = (param_cfg.ref[0] - battery_model_ctrl.soc);
			result =  param_cfg.value[0] - param_cfg.inter_down*dt;
		}
		/* Upper boundary: above highest reference */
		else if (index == param_cfg.lut_size)
		{
			const int64_t dt = battery_model_ctrl.soc - param_cfg.ref[param_cfg.lut_size - 1];
			result  =  param_cfg.value[param_cfg.lut_size - 1] + param_cfg.inter_up*dt;
		}
		/* Linear interpolation within range */
		else
		{
			const int64_t x1 = param_cfg.ref[index - 1];
			const int64_t x2 = param_cfg.ref[index];
			const int64_t y1 = param_cfg.value[index - 1];
			const int64_t y2 = param_cfg.value[index];

			const int64_t dx = (x2 - x1);
			const int64_t dy = (y2 - y1);

			/* Protect against division by zero */
			if (dx != 0)
			{
				result = y1 + ((battery_model_ctrl.soc - x1) * dy) / dx;
			}
			else
			{
				result = y1;
			}
		}
	}
	else
	{
		/* Scalar parameter */
		result = *(param_cfg.value);
	}
	return result;
}

#if R1_DECAY || R2_DECAY || R3_DECAY
static int64_t get_decay_param_from_soc(const parameter_t param_cfg)
{
	int64_t result;
	uint16_t index;
	if (param_cfg.type == PARAM_TYPE_ARRAY)
	{
		for (index = 0; index < param_cfg.lut_size; index++)
		{
			if (battery_model_ctrl.soc < param_cfg.ref[index])
			{
				break;
			}
		}

		/* Lower boundary: below lowest reference */
		if (index == 0)
		{
			const int64_t dt = (param_cfg.ref[0] - battery_model_ctrl.soc);
			result =  param_cfg.value[0] - param_cfg.inter_down*dt;
		}
		/* Upper boundary: above highest reference */
		else if (index == param_cfg.lut_size)
		{
			const int64_t dt = battery_model_ctrl.soc - param_cfg.ref[param_cfg.lut_size - 1];
			result  =  param_cfg.value[param_cfg.lut_size - 1] + param_cfg.inter_up*dt;
		}
		/* Linear interpolation within range */
		else
		{
			const int64_t x1 = param_cfg.ref[index - 1];
			const int64_t x2 = param_cfg.ref[index];
			const int64_t y1 = param_cfg.value[index - 1];
			const int64_t y2 = param_cfg.value[index];

			const int64_t dx = (x2 - x1);
			const int64_t dy = (y2 - y1);

			/* Protect against division by zero */
			if (dx != 0)
			{
				result = y1 + ((battery_model_ctrl.soc - x1) * dy) / dx;
			}
			else
			{
				result = y1;
			}
		}
	}
	else
	{
		/* Scalar parameter */
		result = *(param_cfg.value);
	}
	return result;
}
#endif

const battery_model_cfg_t battery_model_cfg =
{
	.nominal_capacity_Ams = NOMINAL_CAPACITY_Ams,
	.dt = BATTERY_MODEL_STEP,
	.soc_from_ocv = get_soc_from_ocv,
	.ocv_setting = LFP_OCV_INIT,
	.ocv_from_soc = get_param_from_soc,

#if BATTERY_MODEL_R0
	.R0_setting = LFP_R0_INIT,
	.r0_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_R0

#if BATTERY_MODEL_RC1
	.R1_setting = LFP_R1_INIT,
#if R1_DECAY
	.r1_from_soc = get_decay_param_from_soc,
#else // R1_DECAY
	.r1_from_soc = get_param_from_soc,
#endif // R1_DECAY
	.tau1_setting = LFP_TAU1_INIT,
	.tau1_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_RC1

#if BATTERY_MODEL_RC2
	.R2_setting = LFP_R2_INIT,
#if R2_DECAY
	.r2_from_soc = get_decay_param_from_soc,
#else // R2_DECAY
	.r2_from_soc = get_param_from_soc,
#endif // R2_DECAY
	.tau2_setting = LFP_TAU2_INIT,
	.tau2_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_RC2

#if BATTERY_MODEL_RC3
	.R3_setting = LFP_R3_INIT,
#if R3_DECAY
	.r3_from_soc = get_decay_param_from_soc,
#else // R3_DECAY
	.r3_from_soc = get_param_from_soc,
#endif
#if C3_CHG_EN
	.tau3Chg_setting = LFP_TAU3CHG_INIT,
	.tau3chg_from_soc = get_param_from_soc,
	.Chg_current_threshold = C3_CHG_DB_THRESHOLD,
#endif // C3_CHG_EN
	.tau3Dsg_setting = LFP_TAU3DSG_INIT,
	.tau3dsg_from_soc = get_param_from_soc,
	.Dsg_current_threshold = C3_DSG_DB_THRESHOLD,
	.tau30_setting = LFP_TAU30_INIT,
	.tau30_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_RC3

#if BATTERY_MODEL_HYS
	.Hys_setting = LFP_HYS_INIT,
	.hys_from_soc = get_param_from_soc,
	.Hys0_db_threshold = HYS0_DB_THRESHOLD,
#if HYS0_EN
	.Hys0_setting = LFP_HYS0_INIT,
	.hys0_from_soc = get_param_from_soc,
#endif // HYS0_EN
#endif // BATTERY_MODEL_HYS
};
#endif // LFP_40130FS
