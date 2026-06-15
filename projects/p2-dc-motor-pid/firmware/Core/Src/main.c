/**
 * @file    main.c
 * @brief   直流电机 PID 闭环调速控制系统
 * @author  Reson Jin
 *
 * 系统功能：
 *  1. 增量式 PID 控制直流电机转速
 *  2. 正交编码器实时测速反馈
 *  3. L298N PWM 驱动 + 方向控制
 *  4. 串口命令行在线调参（set/tune/status/stop）
 *  5. 串口数据流输出供 Python 上位机分析
 *
 * 硬件：STM32F407 + L298N + 编码器直流电机（11线/30减速比）
 */

#include <stdio.h>
#include "pid.h"
#include "encoder.h"
#include "motor.h"
#include "config.h"

/* ── 全局 PID 控制器 ── */
PID_Controller g_pid;

/* ── 串口命令处理（在 serial_cmd.c 中） ── */
extern void SerialCmd_ProcessChar(char ch);

/* ── 初始化 ── */
static void Hardware_Init(void) {
    HAL_Init();
    SystemClock_Config();   /* F407: 168 MHz — 由 CubeMX 生成 */

    Encoder_Init();
    Motor_Init();

    PID_Init(&g_pid,
             PID_KP_DEFAULT, PID_KI_DEFAULT, PID_KD_DEFAULT,
             PID_OUT_MIN, PID_OUT_MAX);
    g_pid.setpoint = 0.0f;  /* 初始目标转速 0 — 等上位机命令 */

    printf("\r\n=== 直流电机 PID 调速系统 ===\r\n");
    printf("Kp=%.3f  Ki=%.3f  Kd=%.3f\r\n",
           g_pid.Kp, g_pid.Ki, g_pid.Kd);
    printf("输入 'help' 查看命令\r\n");
}

/* ── 主循环 ── */
int main(void) {
    Hardware_Init();

    uint32_t last_control_tick = 0;
    uint32_t last_encoder_tick = 0;
    uint32_t last_print_tick   = 0;
    float    current_rpm = 0.0f;

    while (1) {
        uint32_t now = HAL_GetTick();

        /* ─ 编码器测速（每 50ms 更新一次） ─ */
        if (now - last_encoder_tick >= ENCODER_SAMPLE_MS) {
            last_encoder_tick = now;
            current_rpm = Encoder_GetRPM();
        }

        /* ─ PID 控制计算（每 10ms） ─ */
        if (now - last_control_tick >= CONTROL_PERIOD_MS) {
            last_control_tick = now;

            float output = PID_UpdateInc(&g_pid, current_rpm);

            /* 输出到电机 */
            if (g_pid.setpoint > 0.5f) {
                Motor_SetDirection(1);  /* 正转 */
                Motor_SetSpeed(output);
            } else if (g_pid.setpoint < -0.5f) {
                Motor_SetDirection(0);  /* 反转 */
                Motor_SetSpeed(-output);
            } else {
                Motor_Stop();
            }
        }

        /* ─ 数据流输出（每 100ms 打印一行，供 Python 上位机解析） ─ */
        if (now - last_print_tick >= 100) {
            last_print_tick = now;
            printf("DATA,%lu,%.1f,%.1f,%.3f\r\n",
                   now, g_pid.setpoint, current_rpm, g_pid.output);
        }

        /* ─ 串口命令处理 ─ */
        /* 在 UART RX 中断中调用 SerialCmd_ProcessChar() */
    }
}

/* ── USART1 RX 中断回调（CubeMX 会生成这个钩子） ── */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        uint8_t ch;
        HAL_UART_Receive_IT(&huart, &ch, 1);
        SerialCmd_ProcessChar((char)ch);
    }
}
