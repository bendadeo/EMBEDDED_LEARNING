/*
 * adcstart.c
 *
 *  Created on: 2 Dec 2026
 *      Author: MinhNhut
 */



#include "adcstart.h"

void ADC_init(void)
{

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_ADC1EN;


    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);


    RCC->CFGR &= ~RCC_CFGR_ADCPRE;


    ADC1->SMPR2 &= ~ADC_SMPR2_SMP1;
    ADC1->SMPR2 |=  ADC_SMPR2_SMP1;

    ADC1->SQR1 &= ~ADC_SQR1_L;
    ADC1->SQR3 &= ~ADC_SQR3_SQ1;
    ADC1->SQR3 |=  (1U << 0);


    ADC1->CR2 |=  ADC_CR2_CONT;
    ADC1->CR2 &= ~ADC_CR2_ALIGN;
    ADC1->CR2 |=  ADC_CR2_EXTSEL;
    ADC1->CR2 |=  ADC_CR2_EXTTRIG;


    ADC1->CR2 |= ADC_CR2_ADON;
    for (volatile uint32_t i = 0; i < 100; i++) { }


    ADC1->CR2 |= ADC_CR2_RSTCAL;
    while (ADC1->CR2 & ADC_CR2_RSTCAL) { }

    ADC1->CR2 |= ADC_CR2_CAL;
    while (ADC1->CR2 & ADC_CR2_CAL) { }


    ADC1->CR2 |= ADC_CR2_SWSTART;
}

uint16_t ADC_value(void)
{
    while (!(ADC1->SR & ADC_SR_EOC)) { }
    return (uint16_t)(ADC1->DR & 0x0FFFU);
}
