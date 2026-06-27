/*
 * sm_math.h
 *
 *  Created on: Oct 25, 2024
 *      Author: vuonglk
 */

#ifndef EV_SDK_UTILS_SM_MATH_H_
#define EV_SDK_UTILS_SM_MATH_H_
#include "stdint.h"

int8_t sm_math_check_float_equal(float a, float b, float epsilon);

uint32_t sm_math_get_two_complement_value(uint32_t _number);

int32_t sm_math_compare_char_arr(char* _first, char* _second, uint32_t _len);

float sm_math_get_min_f(float value1, float value2);
float sm_math_get_max_f(float value1, float value2);
float sm_math_absolute_f(float x);
uint64_t sm_math_absolute_64t(int64_t x);
float sm_math_square_root_f(float x);
int64_t sm_math_nearest_int_sqrt(int64_t n);
float sm_math_cube_root_f(float x);
float sm_math_diff_f(float x, float y);
float sm_math_exponent_f(float x);
int64_t sm_math_exponent_i(int64_t numerator, int64_t denominator, int64_t pow);
float sm_math_sign_f(float value);
int64_t sm_math_sign_64(int64_t value);
int32_t sm_math_binary_search_f(float data, const float * const array, int32_t max_size);
uint16_t sm_math_binary_search_int(const uint16_t data, const uint16_t *array,
                const uint16_t max_size);

#endif /* EV_SDK_UTILS_SM_MATH_H_ */
