/**
 * @file    config.h
 * @brief   全局配置 — PID 默认参数、控制周期等
 */

#ifndef __CONFIG_H
#define __CONFIG_H

/* ── 控制周期 (ms) ───────────────── */
#define CONTROL_PERIOD_MS   10      /* PID 计算频率 = 100 Hz */

/* ── PID 默认参数 (初始值，可通过串口在线调整) ── */
#define PID_KP_DEFAULT      2.5f
#define PID_KI_DEFAULT      0.8f
#define PID_KD_DEFAULT      0.1f
#define PID_OUT_MIN         0.0f
#define PID_OUT_MAX         1.0f    /* 对应 PWM 100% 占空比 */

/* ── 编码器采样周期 (ms) ──────────── */
#define ENCODER_SAMPLE_MS   50      /* 每 50ms 计算一次 RPM */

/* ── 串口调试波特率 ──────────────── */
#define DEBUG_BAUDRATE      115200

#endif /* __CONFIG_H */
