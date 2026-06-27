#include "sm_lowpass_filter.h"

#include "math.h"
/**
 *
 * @param _this
 * @param _cutOffFrequency
 * @param _time_sample_rate
 */
void sm_lowpass_init(sm_lowpass_f_t *_this, float output ,float _tau, float _ts){
    _this->output = output;
    _this->epow = 1.0f - expf(-_ts / _tau);
}

/**
 *
 * @param _this
 * @param _input
 * @return
 */
float sm_lowpass_update(sm_lowpass_f_t *_this,float _input){
	_this->output += (_input - _this->output) * _this->epow;
	return sm_lowpass_get_update(_this);
}