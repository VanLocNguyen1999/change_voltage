
#include "sm_math.h"
#include "stdio.h"
#include "math.h"

int8_t sm_math_check_float_equal(float a, float b, float epsilon) {
    return fabs(a - b) < epsilon;
}

uint32_t sm_math_get_two_complement_value(uint32_t _number){
    return ~_number + 1;
}

int32_t sm_math_compare_char_arr(char* _first, char* _second, uint32_t _len){
    if(!_first || !_second){
        return -2;
    }
    for(uint32_t i = 0; i < _len; i++){
        if(_first[i] < _second[i]){
            return -1;
        }
        if(_first[i] > _second[i]){
            return 1;
        }
    }
    return 0;
}

float sm_math_get_min_f(float value1, float value2) {
        float min;
        min = (value1 < value2) ? value1 : value2;
        return min;
}

float sm_math_get_max_f(float value1, float value2) {
        float max;
        max = (value1 > value2) ? value1 : value2;
        return max;
}

float sm_math_absolute_f(float x) {
	if (x < 0)
		x = -x;
	return x;
}

uint64_t sm_math_absolute_64t(int64_t x) {
	if (x < 0)
		x = -x;
	return (uint64_t) x;
}

float sm_math_square_root_f(float x) {
        float guess = 1;

        while (sm_math_absolute_f((guess * guess) / x - 1) >= 0.000001)
                guess = ((x / guess) + guess) / 2;

        return guess;
}

int64_t sm_math_nearest_int_sqrt(int64_t n){
	if (n < 0){
		return -1;
	}
	if (n == 0 || n == 1){
		return n;
	}
	int64_t low = 0, high = n, mid, best = 0;
	while (low <= high){
		mid = low + (high - low) / 2;
		if (mid <= n / mid){
			best = mid;
			low = mid + 1;
		} else {
			high = mid - 1;
		}
	}
	int64_t lower_diff = n - (best * best);
	int64_t upper_diff = ((best + 1) * (best + 1)) - n;
	if (upper_diff < lower_diff){
		return best + 1;
	} else{
		return best;
	}
}

float sm_math_cube_root_f(float x) {
        float start = 0, end = x;
        float mid = (start + end) / 2;
        float error = sm_math_diff_f(x, mid);
        if (x > 0) {
                while (error > 0.001) {
                        // If mid*mid*mid is greater than x set
                        // end = mid
                        if ((mid * mid * mid) > x) {
                                end = mid;
                        }
                        // If mid*mid*mid is less than x set
                        // start = mid
                        else {
                                start = mid;
                        }
                        mid = (start + end) / 2;
                        error = sm_math_diff_f(x, mid);
                }
                // If error is less than e then mid is
                // our answer so return mid
                if (error <= 0.001) {
                        return mid;
                }
        }
        else {
                while (error > 0.001) {
                        // If mid*mid*mid is greater than x set  end = mid
                        if ((mid * mid * mid) < x) {
                                end = mid;
                        }
                        // If mid*mid*mid is less than x set start = mid
                        else {
                                start = mid;
                        }
                        mid = (start + end) / 2;
                        error = sm_math_diff_f(x, mid);
                }
                // If error is less than e then mid is our answer so return mid
                if (error <= 0.001) {
                        return mid;
                }
        }
        return mid;
}

float sm_math_diff_f(float x, float y) {
        if (x > (y * y * y))
                return (x - (y * y * y));
        else
                return ((y * y * y) - x);
}

float sm_math_exponent_f(float x) {
        return (1 + x + x * x / 2);             // Taylor approximate
}

int64_t sm_math_exponent_i(int64_t numerator, int64_t denominator, int64_t pow)
{
	const int64_t taylor1 = pow * numerator
			/ denominator;
	const int64_t taylor2 = pow * numerator * numerator
			/ (2 * denominator * denominator);
//	const int64_t taylor2 = numerator * numerator * numerator * digit
//			/ (6 * denominator * denominator * denominator);
//	const int64_t taylor3 = numerator * numerator * numerator * numerator * digit
//			/ (24 * denominator * denominator * denominator * denominator);
	return (pow+taylor1+taylor2);
}

float sm_math_sign_f(float value) {

        if(value <0.0f) return (-1.0f);
        if(value >0.0f) return (1.0f);
        return 0.0f;
}

int64_t sm_math_sign_64(int64_t value)
{
    if(value <0) return (-1);
    if(value >0) return (1);
    return 0;
}

int32_t sm_math_binary_search_f(float data, const float * const array, int32_t max_size) {

        int32_t lower_bound = 0;
        int32_t upper_bound = max_size - 1;
        int32_t mid_point = -1;
        int32_t index = -1;

        while (lower_bound <= upper_bound) {
                // compute the mid point
                // midPoint = (lowerBound + upperBound) / 2;
        	/*
        		* If the decimal value of the number provided is less than
        		* or equal to 0.5 then the value returned will be the integer
        		* smaller than the number provided in the argument.
        	*/
                mid_point =(int32_t)(lower_bound + (upper_bound - lower_bound) / 2);
                // data found
                if (sm_math_absolute_f(array[mid_point] - data) < 0.00001f) {
                        index = mid_point;
                        break;
                }
                else {
                        // if data is larger
                        if (array[mid_point] > data) {
                                // data is in upper half
                                lower_bound = (int32_t)(mid_point + 1);
                        }
                        // data is smaller
                        else {
                                // data is in lower half
                                upper_bound =(int32_t) (mid_point - 1);
                        }
                }
        }
        if (lower_bound > upper_bound) {
                index = (int32_t)lower_bound;
        }
        return index;
}

uint16_t sm_math_binary_search_int(const uint16_t data, const uint16_t *array,
                const uint16_t max_size) {

        int16_t lower_bound = 0;
        int16_t upper_bound = (int16_t) (max_size - 1);
        int16_t mid_point = -1;
        int16_t index = -1;

        while (lower_bound <= upper_bound) {
                // compute the mid point
                // midPoint = (lowerBound + upperBound) / 2;
        	/*
        		* If the decimal value of the number provided is less than
        		* or equal to 0.5 then the value returned will be the integer
        		* smaller than the number provided in the argument.
        	*/
                mid_point =(int16_t)(lower_bound + (upper_bound - lower_bound) / 2);
                // data found
                if (array[mid_point] == data) {
                        index = mid_point;
                        break;
                }
                else {
                        // if data is larger
                        if (array[mid_point] > data) {
                                // data is in upper half
                                lower_bound = (int16_t)(mid_point + 1);
                        }
                        // data is smaller
                        else {
                                // data is in lower half
                                upper_bound =(int16_t) (mid_point - 1);
                        }
                }
        }
        if (lower_bound > upper_bound) {
                index = (int16_t)lower_bound;
        }
        return (uint16_t)index;
}
