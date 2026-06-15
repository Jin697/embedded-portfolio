/**
 * @file    freertos_tasks.h
 * @brief   FreeRTOS 多任务传感器采集实验 — 任务定义
 * @author  Reson Jin
 *
 * 任务架构：
 *   ┌─────────────────┐
 *   │ vSensorTask       │ 优先级 3  │ DHT22 采样 → msgQueue
 *   └────────┬────────┘
 *   ┌────────▼────────┐
 *   │ vProcessTask      │ 优先级 2  │ 数据滤波 + 报警判断 → displayQueue
 *   └────────┬────────┘
 *   ┌────────▼────────┐
 *   │ vDisplayTask      │ 优先级 2  │ OLED 显示 (I2C 信号量保护)
 *   └────────┬────────┘
 *   ┌────────▼────────┐
 *   │ vLogTask          │ 优先级 1  │ 串口日志输出
 *   └─────────────────┘
 *
 * 同步机制：
 *   - xQueue 消息队列：任务间数据传输
 *   - xSemaphore (mutex)：保护 I2C 总线共享资源
 *   - xTimer 软件定时器：周期性采样触发
 */

#ifndef __FREERTOS_TASKS_H
#define __FREERTOS_TASKS_H

void FreeRTOS_Init(void);
void FreeRTOS_StartScheduler(void);

#endif /* __FREERTOS_TASKS_H */
