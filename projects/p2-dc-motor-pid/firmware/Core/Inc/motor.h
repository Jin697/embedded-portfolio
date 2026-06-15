/**
 * @file    motor.h
 * @brief   L298N 直流电机驱动（PWM + 方向控制）
 *
 * 硬件连接 (STM32F407)：
 *   TIM3_CH1 (PC6)  → ENA (PWM 调速)
 *   PC4             → IN1
 *   PC5             → IN2
 *
 * PWM 频率 = 20 kHz（避开人耳听觉范围）
 */

#ifndef __MOTOR_H
#define __MOTOR_H

#include <stdint.h>

void Motor_Init(void);
void Motor_SetSpeed(float duty);              /* duty: 0.0 ~ 1.0 */
void Motor_SetDirection(uint8_t forward);    /* 1=正转, 0=反转 */
void Motor_Stop(void);
void Motor_Brake(void);                      /* 快速刹车：短路制动 */

#endif /* __MOTOR_H */
