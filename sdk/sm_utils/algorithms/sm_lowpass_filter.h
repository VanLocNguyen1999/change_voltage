#include "stdint.h"


typedef struct sm_lowpass_f sm_lowpass_f_t;

struct sm_lowpass_f{
	float output;
	float epow;
};
/**
 * @brief
 * @param _this
 * @param _cutOffFrequency
 * @param _freq_sample_rate
 */
void sm_lowpass_init(sm_lowpass_f_t *_this, float output ,float _tau, float _ts);
/**
 * @brief
 * @param _this
 * @param _input
 * @return
 */
float sm_lowpass_update(sm_lowpass_f_t *_this,float _input);
/**
 * @brief
 * @param _this
 * @return
 */
static inline float sm_lowpass_get_update(sm_lowpass_f_t *_this){
	return _this->output;
}