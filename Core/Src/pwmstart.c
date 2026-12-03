/*
 * pwmstart.c
 *
 *  Created on: 3 Dec 2026
 *      Author: MinhNhut
 */


#include "pwmstart.h"

/*
 * Gia dinh clock: HSI 8 MHz, APB2 /1 -> TIM1 clock = 8 MHz
 *   PSC = 7     -> tan so dem = 8MHz / 8 = 1 MHz (1 xung = 1 us)
 *   ARR = 19999 -> 20000 xung = 20 ms = 50 Hz
 *   CCR1        -> do rong xung tinh bang us
 */

void PWM_init(void)
{
    /* 1. Bat clock GPIOA va TIM1 (TIM1 nam tren APB2) */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_TIM1EN;

    /* 2. PA8 = Alternate function push-pull, 2 MHz (MODE8 = 10, CNF8 = 10) */
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);
    GPIOA->CRH |=  (GPIO_CRH_MODE8_1 | GPIO_CRH_CNF8_1);

    /* 3. Time-base: PSC, ARR */
    TIM1->PSC = 7;
    TIM1->ARR = 19999;

    /* 4. Kenh 1: output, PWM mode 1 (OC1M = 110), bat preload CCR1 */
    TIM1->CCMR1 &= ~(TIM_CCMR1_CC1S | TIM_CCMR1_OC1M);
    TIM1->CCMR1 |=  (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1);   /* 110 */
    TIM1->CCMR1 |=  TIM_CCMR1_OC1PE;

    /* 5. Cho phep xuat ra chan, active high */
    TIM1->CCER &= ~TIM_CCER_CC1P;
    TIM1->CCER |=  TIM_CCER_CC1E;

    /* 6. Do rong xung ban dau = 1500 us (giua hanh trinh) */
    TIM1->CCR1 = 1500;

    /* 7. Bat preload cho ARR */
    TIM1->CR1 |= TIM_CR1_ARPE;

    /* 8. TIM1 la timer nang cao: PHAI bat MOE thi chan moi xuat xung */
    TIM1->BDTR |= TIM_BDTR_MOE;

    /* 9. Ep update event de nap PSC, ARR, CCR1 vao ngay */
    TIM1->EGR |= TIM_EGR_UG;

    /* 10. Bat bo dem (CEN) - lam cuoi cung */
    TIM1->CR1 |= TIM_CR1_CEN;
}

void PWM_setPulse(uint16_t us)
{
    if (us < SERVO_MIN_US) us = SERVO_MIN_US;
    if (us > SERVO_MAX_US) us = SERVO_MAX_US;
    TIM1->CCR1 = us;   /* co preload: co hieu luc tu chu ky ke tiep */
}

uint16_t PWM_adcToPulse(uint16_t adc)
{
    /* pulse = MIN + adc * (MAX - MIN) / 4095, dung so nguyen 32-bit de khong tran */
    uint32_t span = SERVO_MAX_US - SERVO_MIN_US;
    return (uint16_t)(SERVO_MIN_US + ((uint32_t)adc * span) / 4095U);
}
