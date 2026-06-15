#include "pid.h"
#include <math.h>
#include <string.h>

void PID_Init(PID_Controller *pid,
              float Kp, float Ki, float Kd,
              float out_min, float out_max) {
    memset(pid, 0, sizeof(PID_Controller));
    pid->Kp = Kp;  pid->Ki = Ki;  pid->Kd = Kd;
    pid->out_min = out_min;
    pid->out_max = out_max;
    pid->integral_limit = (out_max - out_min) * 0.3f;  /* 积分限幅 30% 量程 */
    pid->deadband = 0.01f * (out_max - out_min);        /* 死区 1% */
}

float PID_UpdateInc(PID_Controller *pid, float measurement) {
    float error = pid->setpoint - measurement;

    /* ─ 死区：误差很小时不调节 ─ */
    if (fabsf(error) < pid->deadband) return pid->output;

    /* ─ 增量式计算 ─ */
    float P_term = pid->Kp * (error - pid->prev_error[0]);
    float I_term = pid->Ki * error;
    float D_term = pid->Kd * (error - 2.0f * pid->prev_error[0] + pid->prev_error[1]);

    /* ─ 积分分离：误差较大时减弱积分作用 ─ */
    if (fabsf(error) > pid->integral_limit) {
        I_term *= 0.2f;  /* 积分衰减至 20% */
    }

    float delta_u = P_term + I_term + D_term;
    pid->output += delta_u;

    /* ─ 输出限幅 ─ */
    if (pid->output > pid->out_max) pid->output = pid->out_max;
    if (pid->output < pid->out_min) pid->output = pid->out_min;

    /* ─ 更新误差历史 ─ */
    pid->prev_error[1] = pid->prev_error[0];
    pid->prev_error[0] = error;

    return pid->output;
}

float PID_UpdatePos(PID_Controller *pid, float measurement) {
    float error = pid->setpoint - measurement;

    pid->integral += error;
    /* 积分限幅（防饱和） */
    if (pid->integral >  pid->integral_limit) pid->integral =  pid->integral_limit;
    if (pid->integral < -pid->integral_limit) pid->integral = -pid->integral_limit;

    float derivative = error - pid->prev_error[0];
    pid->prev_error[0] = error;

    pid->output = pid->Kp * error
                + pid->Ki * pid->integral
                + pid->Kd * derivative;

    if (pid->output > pid->out_max) pid->output = pid->out_max;
    if (pid->output < pid->out_min) pid->output = pid->out_min;

    return pid->output;
}

void PID_SetTunings(PID_Controller *pid, float Kp, float Ki, float Kd) {
    if (Kp >= 0) pid->Kp = Kp;
    if (Ki >= 0) pid->Ki = Ki;
    if (Kd >= 0) pid->Kd = Kd;
}

void PID_Reset(PID_Controller *pid) {
    memset(pid->prev_error, 0, sizeof(pid->prev_error));
    pid->integral = 0.0f;
    pid->output   = 0.0f;
}
