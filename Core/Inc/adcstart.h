/*
 * adcstart.h
 *
 *  Created on: 2 Dec 2026
 *      Author: MinhNhut
 */

#ifndef INC_ADCSTART_H_
#define INC_ADCSTART_H_


#include "stm32f103xb.h"

#define ADC_MAX_VALUE 4095U

void ADC_init(void);
uint16_t ADC_value(void);

#endif
