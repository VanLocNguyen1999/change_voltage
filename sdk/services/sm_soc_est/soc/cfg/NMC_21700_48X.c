/*
 * NMC_21700_48X.c
 *
 *  Created on: Oct 27, 2025
 *      Author: ADC
 *
 *  Rewritten to use macro-based parameter initializers so GCC accepts
 *  file-scope struct initializers that reference parameter blocks.
 */

#include "soc_cfg.h"
#include "soc_data.h"

#ifdef NMC_21700_48X

/***********************************************************************************************************************
 * Nominal Capacity
 **********************************************************************************************************************/
#define NOMINAL_CAPACITY_Ams		17280000 // 4.8Ah*3600000=17280000(Ams)

/***********************************************************************************************************************
 * Begin of OCV Configuration
 **********************************************************************************************************************/
#define OCV_VALUE_TYPE			ARRAY
#define OCV_LUT_SIZE			203
#define OCV_INTER_UP			4
#define OCV_INTER_DOWN			4

static const int64_t ocv_values_lut[OCV_LUT_SIZE] =
{
	3184500000, 3204500000, 3222400000, 3239000000, 3254400000, 3268800000, 3282700000, 3296200000, 3309200000, 3321900000, 3333700000,
				3344400000, 3353900000, 3362600000, 3370500000, 3377900000, 3385100000, 3391900000, 3398500000, 3405100000, 3411400000,
				3417800000, 3424200000, 3431200000, 3437800000, 3443400000, 3448400000, 3453000000, 3457500000, 3461900000, 3466100000,
				3470300000, 3474400000, 3478600000, 3482900000, 3487400000, 3491900000, 3496800000, 3501900000, 3507200000, 3512400000,
				3517600000, 3522700000, 3527900000, 3532900000, 3538100000, 3543300000, 3548500000, 3553500000, 3558200000, 3562700000,
				3566900000, 3571000000, 3575000000, 3579000000, 3582700000, 3586600000, 3590500000, 3594200000, 3598000000, 3601700000,
				3605400000, 3609000000, 3612400000, 3615900000, 3619200000, 3622500000, 3625700000, 3628800000, 3631900000, 3635000000,
				3638200000, 3641300000, 3644400000, 3647500000, 3650700000, 3653900000, 3657000000, 3660300000, 3663700000, 3667000000,
				3670400000, 3673900000, 3677500000, 3681100000, 3684900000, 3688600000, 3692600000, 3696500000, 3700500000, 3704700000,
				3708900000, 3713100000, 3717400000, 3721700000, 3726200000, 3730600000, 3735100000, 3739600000, 3744100000, 3748600000,
				3753000000, 3757400000, 3761900000, 3766400000, 3770800000, 3775300000, 3780000000, 3784600000, 3789400000, 3794100000,
				3799000000, 3804000000, 3809200000, 3814400000, 3819600000, 3824900000, 3830300000, 3835600000, 3840900000, 3846100000,
				3851200000, 3856200000, 3861200000, 3866000000, 3870700000, 3875200000, 3879500000, 3883400000, 3887400000, 3890900000,
				3894500000, 3897900000, 3901200000, 3904500000, 3907700000, 3910900000, 3914100000, 3917500000, 3920900000, 3924400000,
				3928100000, 3931900000, 3935800000, 3939900000, 3944100000, 3948600000, 3953200000, 3958100000, 3963100000, 3968300000,
				3973700000, 3979200000, 3984700000, 3990500000, 3996300000, 4002000000, 4007800000, 4013500000, 4019200000, 4024700000,
				4030000000, 4035300000, 4040200000, 4045100000, 4049700000, 4054200000, 4058200000, 4062100000, 4065500000, 4068500000,
				4071000000, 4073000000, 4074700000, 4076200000, 4077500000, 4078700000, 4080000000, 4081100000, 4082500000, 4083700000,
				4084900000, 4086300000, 4087800000, 4089300000, 4090900000, 4092700000, 4094500000, 4096600000, 4098800000, 4101200000,
				4104100000, 4107200000, 4110600000, 4114500000, 4118800000, 4123700000, 4129400000, 4135700000, 4142900000, 4160700000,
				4178500000, 4200000000
};
static const int64_t ocv_ref_lut[OCV_LUT_SIZE] =
{
	0, 	5000000, 	10000000,  15000000,  20000000,  25000000,  30000000,  35000000,  40000000,  45000000,  50000000,
		55000000, 	60000000,  65000000,  70000000,  75000000,  80000000,  85000000,  90000000,  95000000, 100000000,
		105000000, 110000000, 115000000, 120000000, 125000000, 130000000, 135000000, 140000000, 145000000, 150000000,
		155000000, 160000000, 165000000, 170000000, 175000000, 180000000, 185000000, 190000000, 195000000, 200000000,
		205000000, 210000000, 215000000, 220000000, 225000000, 230000000, 235000000, 240000000, 245000000, 250000000,
		255000000, 260000000, 265000000, 270000000, 275000000, 280000000, 285000000, 290000000, 295000000, 300000000,
		305000000, 310000000, 315000000, 320000000, 325000000, 330000000, 335000000, 340000000, 345000000, 350000000,
		355000000, 360000000, 365000000, 370000000, 375000000, 380000000, 385000000, 390000000, 395000000, 400000000,
		405000000, 410000000, 415000000, 420000000, 425000000, 430000000, 435000000, 440000000, 445000000, 450000000,
		455000000, 460000000, 465000000, 470000000, 475000000, 480000000, 485000000, 490000000, 495000000, 500000000,
		505000000, 510000000, 515000000, 520000000, 525000000, 530000000, 535000000, 540000000, 545000000, 550000000,
		555000000, 560000000, 565000000, 570000000, 575000000, 580000000, 585000000, 590000000, 595000000, 600000000,
		605000000, 610000000, 615000000, 620000000, 625000000, 630000000, 635000000, 640000000, 645000000, 650000000,
		655000000, 660000000, 665000000, 670000000, 675000000, 680000000, 685000000, 690000000, 695000000, 700000000,
		705000000, 710000000, 715000000, 720000000, 725000000, 730000000, 735000000, 740000000, 745000000, 750000000,
		755000000, 760000000, 765000000, 770000000, 775000000, 780000000, 785000000, 790000000, 795000000, 800000000,
		805000000, 810000000, 815000000, 820000000, 825000000, 830000000, 835000000, 840000000, 845000000, 850000000,
		855000000, 860000000, 865000000, 870000000, 875000000, 880000000, 885000000, 890000000, 895000000, 900000000,
		905000000, 910000000, 915000000, 920000000, 925000000, 930000000, 935000000, 940000000, 945000000, 950000000,
		955000000, 960000000, 965000000, 970000000, 975000000, 980000000, 985000000, 990000000, 995000000, 1000000000,
		1005000000, 1010000000
};

#define NMC_OCV_INIT \
    PARAM_INIT(OCV_VALUE_TYPE, OCV_LUT_SIZE, OCV_INTER_UP, OCV_INTER_DOWN, ocv_values_lut, ocv_ref_lut)

/***********************************************************************************************************************
 * End of OCV Configuration
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Begin of R0 Configuration
 **********************************************************************************************************************/
#if BATTERY_MODEL_R0
#if R0_VALUE_TYPE
#define R0_LUT_SIZE				20
#define R0_INTER_UP				4
#define R0_INTER_DOWN			4
static const int64_t r0_value_lut[R0_LUT_SIZE] = {};
static const int64_t r0_ref_lut[R0_LUT_SIZE] = {};

#else // R0_VALUE_TYPE
#define R0_LUT_SIZE				1
#define R0_INTER_UP				0
#define R0_INTER_DOWN			0
static const int64_t r0_value_lut[1] = {50};
static const int64_t r0_ref_lut[1] = {0};

#endif // R0_VALUE_TYPE

#define NMC_R0_INIT \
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
#define R1_LUT_SIZE				20
#define R1_INTER_UP				4
#define R1_INTER_DOWN			4
static const int64_t r1_value_lut[R1_LUT_SIZE] = {};
static const int64_t r1_ref_lut[R1_LUT_SIZE] = {};

#else // R1_VALUE_TYPE
#define R1_LUT_SIZE				1
#define R1_INTER_UP				0
#define R1_INTER_DOWN			0
static const int64_t r1_value_lut[1] = {50};
static const int64_t r1_ref_lut[1] = {0};

#endif // R1_VALUE_TYPE

#define NMC_R1_INIT \
    PARAM_INIT(R1_VALUE_TYPE, R1_LUT_SIZE, R1_INTER_UP, R1_INTER_DOWN, r1_value_lut, r1_ref_lut)

/** End of R1 Configuration**/

/** Begin of C1 Configuration**/
#if TAU1_VALUE_TYPE
#define TAU1_LUT_SIZE			20
#define TAU1_INTER_UP			4
#define TAU1_INTER_DOWN			4
static const int64_t tau1_value_lut[C1_LUT_SIZE] = {};
static const int64_t tau1_ref_lut[C1_LUT_SIZE] = {};

#else // TAU1_VALUE_TYPE
#define TAU1_LUT_SIZE			1
#define TAU1_INTER_UP			0
#define TAU1_INTER_DOWN			0
static const int64_t tau1_value_lut[1] = {50};
static const int64_t tau1_ref_lut[1] = {0};

#endif // TAU1_VALUE_TYPE

#define NMC_TAU1_INIT \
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
#define R2_LUT_SIZE				20
#define R2_INTER_UP				4
#define R2_INTER_DOWN			4
static const int64_t r2_value_lut[R2_LUT_SIZE] = {};
static const int64_t r2_ref_lut[R2_LUT_SIZE] = {};

#else // R2_VALUE_TYPE
#define R2_LUT_SIZE				1
#define R2_INTER_UP				0
#define R2_INTER_DOWN			0
static const int64_t r2_value_lut[1] = {};
static const int64_t r2_ref_lut[1] = {};

#endif // R2_VALUE_TYPE

#define NMC_R2_INIT \
    PARAM_INIT(R2_VALUE_TYPE, R2_LUT_SIZE, R2_INTER_UP, R2_INTER_DOWN, r2_value_lut, r2_ref_lut)

/** End of R2 Configuration**/

/** Begin of C2 Configuration**/
#if TAU2_VALUE_TYPE
#define TAU2_LUT_SIZE			20
#define TAU2_INTER_UP			4
#define TAU2_INTER_DOWN			4
static const int64_t tau2_value_lut[C2_LUT_SIZE] = {};
static const int64_t tau2_ref_lut[C2_LUT_SIZE] = {};

#else // TAU2_VALUE_TYPE
#define TAU2_LUT_SIZE			1
#define TAU2_INTER_UP			0
#define TAU2_INTER_DOWN			0
static const int64_t tau2_value_lut[1] = {};
static const int64_t tau2_ref_lut[1] = {};

#endif // TAU2_VALUE_TYPE

#define NMC_TAU2_INIT \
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

#define NMC_R3_INIT \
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
static const int64_t tau3chg_value_lut[C3CHG_LUT_SIZE] = {};
static const int64_t tau3chg_ref_lut[C3CHG_LUT_SIZE] = {};

#else // TAU3CHG_VALUE_TYPE
#define TAU3CHG_LUT_SIZE		1
#define TAU3CHG_INTER_UP		0
#define TAU3CHG_INTER_DOWN		0
static const int64_t tau3chg_value_lut[1] = {};
static const int64_t tau3chg_ref_lut[1] = {};

#endif // TAU3CHG_VALUE_TYPE

#define NMC_TAU3CHG_INIT \
    PARAM_INIT(TAU3CHG_VALUE_TYPE, TAU3CHG_LUT_SIZE, TAU3CHG_INTER_UP, TAU3CHG_INTER_DOWN, tau3chg_value_lut, tau3chg_ref_lut)

#endif // C3_CHG_EN
/** End of C3CHG Configuration**/

/** Begin of C3DSG Configuration**/
#define C3_DSG_DB_THRESHOLD		-5
#if TAU3DSG_VALUE_TYPE
#define TAU3DSG_LUT_SIZE		20
#define TAU3DSG_INTER_UP		4
#define TAU3DSG_INTER_DOWN		4
static const int64_t tau3dsg_value_lut[C3DSG_LUT_SIZE] = {};
static const int64_t tau3dsg_ref_lut[C3DSG_LUT_SIZE] = {};

#else // TAU3DSG_VALUE_TYPE
#define TAU3DSG_LUT_SIZE		1
#define TAU3DSG_INTER_UP		0
#define TAU3DSG_INTER_DOWN		0
static const int64_t tau3dsg_value_lut[1] = {};
static const int64_t tau3dsg_ref_lut[1] = {};

#endif // TAU3DSG_VALUE_TYPE

#define NMC_TAU3DSG_INIT \
    PARAM_INIT(TAU3DSG_VALUE_TYPE, TAU3DSG_LUT_SIZE, TAU3DSG_INTER_UP, TAU3DSG_INTER_DOWN, tau3dsg_value_lut, tau3dsg_ref_lut)

/** End of C3DSG Configuration**/

/** Begin of C30 Configuration**/
#if TAU30_VALUE_TYPE
#define TAU30_LUT_SIZE			20
#define TAU30_INTER_UP			4
#define TAU30_INTER_DOWN		4
static const int64_t tau30_value_lut[C30_LUT_SIZE] = {};
static const int64_t tau30_ref_lut[C30_LUT_SIZE] = {};

#else // TAU30_VALUE_TYPE
#define TAU30_LUT_SIZE			1
#define TAU30_INTER_UP			0
#define TAU30_INTER_DOWN		0
static const int64_t tau30_value_lut[1] = {};
static const int64_t tau30_ref_lut[1] = {};

#endif // TAU30_VALUE_TYPE

#define NMC_TAU30_INIT \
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
static const int64_t hys_value_lut[1] = {};
static const int64_t hys_ref_lut[1] = {};

#endif // HYS_VALUE_TYPE

#define NMC_HYS_INIT \
    PARAM_INIT(HYS_VALUE_TYPE, HYS_LUT_SIZE, HYS_INTER_UP, HYS_INTER_DOWN, hys_value_lut, hys_ref_lut)

/** Begin of HYS0 Configuration**/
#if HYS0_EN
#define HYS0_DB_THRESHOLD		5
#if HYS0_VALUE_TYPE
#define HYS0_LUT_SIZE			20
#define HYS0_INTER_UP			4
#define HYS0_INTER_DOWN			4
static const int64_t hys0_value_lut[HYS0_LUT_SIZE] = {};
static const int64_t hys0_ref_lut[HYS0_LUT_SIZE] = {};

#else // HYS0_VALUE_TYPE
#define HYS0_LUT_SIZE			1
#define HYS0_INTER_UP			0
#define HYS0_INTER_DOWN			0
static const int64_t hys0_value_lut[1] = {};
static const int64_t hys0_ref_lut[1] = {};

#endif // HYS0_VALUE_TYPE

#define NMC_HYS0_INIT \
    PARAM_INIT(HYS0_VALUE_TYPE, HYS0_LUT_SIZE, HYS0_INTER_UP, HYS0_INTER_DOWN, hys0_value_lut, hys0_ref_lut)

#endif // HYS0_EN
/** End of HYS0 Configuration**/
#endif // BATTERY_MODEL_HYS
/***********************************************************************************************************************
 * End of HYS Configuration
 **********************************************************************************************************************/

const battery_model_ctrl_t battery_model_ctrl;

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

		// Lower boundary: below lowest reference
		if (index == 0)
		{
			const int64_t dt = (param_cfg.value[0] - battery_model_ctrl.soc);
			result =  param_cfg.value[0] - param_cfg.inter_down*dt;
		}
		// Upper boundary: above highest reference
		else if (index == param_cfg.lut_size)
		{
			const int64_t dt = battery_model_ctrl.soc - param_cfg.value[param_cfg.lut_size - 1];
			result  =  param_cfg.value[param_cfg.lut_size - 1] + param_cfg.inter_up*dt;
		}
		// Linear interpolation within range
		else
		{
			const int64_t x1 = param_cfg.ref[index - 1];
			const int64_t x2 = param_cfg.ref[index];
			const int64_t y1 = param_cfg.value[index - 1];
			const int64_t y2 = param_cfg.value[index];

			const int64_t dx = (x2 - x1);
			const int64_t dy = (y2 - y1);

			// Protect against division by zero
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
		// Scalar parameter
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

		// Lower boundary: below lowest reference
		if (index == 0)
		{
			const int64_t dt = (param_cfg.value[0] - battery_model_ctrl.soc);
			result =  param_cfg.value[0] - param_cfg.inter_down*dt;
		}
		// Upper boundary: above highest reference
		else if (index == param_cfg.lut_size)
		{
			const int64_t dt = battery_model_ctrl.soc - param_cfg.value[param_cfg.lut_size - 1];
			result  =  param_cfg.value[param_cfg.lut_size - 1] + param_cfg.inter_up*dt;
		}
		// Linear interpolation within range
		else
		{
			const int64_t x1 = param_cfg.ref[index - 1];
			const int64_t x2 = param_cfg.ref[index];
			const int64_t y1 = param_cfg.value[index - 1];
			const int64_t y2 = param_cfg.value[index];

			const int64_t dx = (x2 - x1);
			const int64_t dy = (y2 - y1);

			// Protect against division by zero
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
		// Scalar parameter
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
	.ocv_setting = NMC_OCV_INIT,
	.ocv_from_soc = get_param_from_soc,
#if BATTERY_MODEL_R0
	.R0_setting = NMC_R0_INIT,
	.r0_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_R0

#if BATTERY_MODEL_RC1
	.R1_setting = NMC_R1_INIT,
#if R1_DECAY
	.r1_from_soc = get_decay_param_from_soc,
#else // R1_DECAY
	.r1_from_soc = get_param_from_soc,
#endif // R1_DECAY
	.tau1_setting = NMC_TAU1_INIT,
	.tau1_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_RC1

#if BATTERY_MODEL_RC2
	.R2_setting = NMC_R2_INIT,
#if R2_DECAY
	.r2_from_soc = get_decay_param_from_soc,
#else // R2_DECAY
	.r2_from_soc = get_param_from_soc,
#endif // R2_DECAY
	.tau2_setting = NMC_TAU2_INIT,
	.tau2_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_RC2

#if BATTERY_MODEL_RC3
	.R3_setting = NMC_R3_INIT,
#if R3_DECAY
	.r3_from_soc = get_decay_param_from_soc,
#else // R3_DECAY
	.r3_from_soc = get_param_from_soc,
#endif
#if C3_CHG_EN
	.tau3Chg_setting = NMC_TAU3CHG_INIT,
	.tau3chg_from_soc = get_param_from_soc,
	.Chg_current_threshold = C3_CHG_DB_THRESHOLD,
#endif // C3_CHG_EN
	.tau3Dsg_setting = NMC_TAU3DSG_INIT,
	.tau3dsg_from_soc = get_param_from_soc,
	.Dsg_current_threshold = C3_DSG_DB_THRESHOLD,
	.tau30_setting = NMC_TAU30_INIT,
	.tau30_from_soc = get_param_from_soc,
#endif // BATTERY_MODEL_RC3

#if BATTERY_MODEL_HYS
	.Hys_setting = NMC_HYS_INIT,
	.hys_from_soc = get_param_from_soc,
	.Hys0_db_threshold = HYS0_DB_THRESHOLD,
#if HYS0_EN
	.Hys0_setting = NMC_HYS0_INIT,
	.hys0_from_soc = get_param_from_soc,
#endif // HYS0_EN
#endif // BATTERY_MODEL_HYS
};

#endif // NMC_21700_48X
