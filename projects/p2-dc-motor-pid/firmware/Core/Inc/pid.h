/**
 * @file    pid.h
 * @brief   增量式 & 位置式 PID 控制器
 * @author  Reson Jin
 *
 * 增量式 PID（推荐用于电机控制）：
 *   Δu = Kp*(e[k] - e[k-1]) + Ki*e[k] + Kd*(e[k] - 2*e[k-1] + e[k-2])
 *   u[k] = u[k-1] + Δu
 *
 * 特性：
 *   - 积分分离（误差大时不累计积分，防止积分饱和）
 *   - 输出限幅（u_min ~ u_max，防止 PWM 溢出）
 *   - 死区控制（误差很小时不调节，减少抖动）
 */

#ifndef __PID_H
#define __PID_H

#include <stdint.h>

typedef struct {
    /* 参数 */
    float Kp, Ki, Kd;           /* PID 系数 */
    float out_min, out_max;     /* 输出限幅 */
    float integral_limit;       /* 积分饱和限 */
    float deadband;             /* 死区 */

    /* 状态 */
    float setpoint;             /* 目标值 */
    float prev_error[3];        /* e[k-1], e[k-2] (增量式用) */
    float integral;             /* 积分累计 */
    float output;               /* 当前输出 */
} PID_Controller;

/**
 * @brief 初始化 PID 控制器
 */
void PID_Init(PID_Controller *pid,
              float Kp, float Ki, float Kd,
              float out_min, float out_max);

/**
 * @brief 增量式 PID 计算（推荐用于电机速度控制）
 * @param measurement 当前测量值（编码器反馈转速）
 * @return 新的输出值
 */
float PID_UpdateInc(PID_Controller *pid, float measurement);

/**
 * @brief 位置式 PID 计算（适用于对历史积分有需求的场景）
 */
float PID_UpdatePos(PID_Controller *pid, float measurement);

/**
 * @brief 在线修改参数
 */
void PID_SetTunings(PID_Controller *pid, float Kp, float Ki, float Kd);

/**
 * @brief 重置控制器状态（切换目标时调用）
 */
void PID_Reset(PID_Controller *pid);

#endif /* __PID_H */
