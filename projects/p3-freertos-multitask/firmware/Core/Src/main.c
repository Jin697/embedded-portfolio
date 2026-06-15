/**
 * @file    main.c
 * @brief   FreeRTOS 多任务传感器采集实验
 * @author  Reson Jin
 *
 * 实验目的：
 *   1. 掌握 FreeRTOS 任务创建与优先级调度
 *   2. 理解消息队列在任务间通信中的应用
 *   3. 使用互斥信号量保护共享资源
 *   4. 使用软件定时器实现周期性触发
 *   5. 监控任务栈水位 + 堆内存使用
 *
 * 硬件平台：STM32F407 (ARM Cortex-M4)
 * FreeRTOS 版本：10.4.3+
 * 编译工具链：ARM GCC (arm-none-eabi-gcc)
 *
 * 系统时间线：
 *   ┌────── 2s ──────┐┌────── 2s ──────┐
 *   │ Timer → Sensor  ││ Timer → Sensor  │
 *   │ → Process → LCD ││ → Process → LCD │
 *   └────────────────┘└────────────────┘  ...
 *           ↑                ↑
 *       ┌─── 5s ─────────────── 5s ───┐
 *       │      Log Task 输出状态       │
 *       └─────────────────────────────┘
 */

#include "FreeRTOS.h"
#include "task.h"
#include "freertos_tasks.h"

/* ── 硬件初始化（HAL 层） ── */
static void Hardware_Init(void) {
    HAL_Init();
    SystemClock_Config();   /* 168 MHz */

    /* 初始化串口用于 printf */
    /* UART1_Init(115200);  — 使用 P1 项目的 uart 驱动 */

    printf("\r\n=== FreeRTOS Multitask Experiment ===\r\n");
    printf("Platform: STM32F407 @ 168MHz\r\n");
    printf("FreeRTOS: " tskKERNEL_VERSION_NUMBER "\r\n");
}

/* ── 系统入口 ── */
int main(void) {
    Hardware_Init();
    FreeRTOS_Init();
    FreeRTOS_StartScheduler();

    /* 不应该执行到这里 */
    while (1);
}
