/**
 * @file    encoder.h
 * @brief   正交编码器测速（TIM2 编码器模式）
 *
 * 硬件：STM32F407 TIM2_CH1 (PA0) / TIM2_CH2 (PA1)
 * AB 相正交编码器，4 倍频计数。
 * 通过定时中断采样计数值计算转速 (RPM)。
 */

#ifndef __ENCODER_H
#define __ENCODER_H

#include <stdint.h>

#define ENCODER_PPR  11        /* 编码器线数（每转脉冲数），例如 11 线霍尔编码器 */
#define GEAR_RATIO   30        /* 减速比，例如 1:30 */

void Encoder_Init(void);
float Encoder_GetRPM(void);    /* 获取当前转速 (RPM) */
int32_t Encoder_GetCount(void); /* 获取原始计数值 */

#endif /* __ENCODER_H */
