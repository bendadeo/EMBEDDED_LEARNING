#ifndef PWMSTART_H
#define PWMSTART_H

#include "stm32f1xx.h"

/* Gioi han do rong xung (us). Bat dau an toan 1000..2000,
 * sau do mo rong dan (toi da khoang 500..2500) khi biet gioi han that cua servo. */
#define SERVO_MIN_US   1000U
#define SERVO_MAX_US   2000U

/* Cau hinh TIM1 CH1 -> PA8, PWM 50 Hz, xung ban dau 1500 us, roi bat timer */
void PWM_init(void);

/* Ghi do rong xung (us) vao CCR1, tu dong gioi han trong [SERVO_MIN_US, SERVO_MAX_US] */
void PWM_setPulse(uint16_t us);

/* Doi gia tri ADC (0..4095) thanh do rong xung (us) */
uint16_t PWM_adcToPulse(uint16_t adc);

#endif /* PWMSTART_H */
