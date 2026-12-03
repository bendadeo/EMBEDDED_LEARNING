/*
 * tinhtoan.c
 *
 *  Created on: 3 Dec 2026
 *      Author: MinhNhut
 */


#include "tinhtoan.h"


uint16_t pulse_calculation(uint16_t ADC){
	uint16_t ccr = (500 + (ADC*(2500 - 500))/4095);
	return (uint16_t) ccr;
}
