# 🧵 FreeRTOS 多任务传感器采集实验

> **Keil 软件仿真 · STM32F407 · FreeRTOS Kernel**

![Keil仿真截图](docs/keil_screenshot.png)
*（↑ 请替换为你的 Keil 仿真截图：逻辑分析仪窗口显示任务切换时序）*

## 📋 项目概述

在 Keil μVision 5 软件仿真环境（无需硬件）中移植 FreeRTOS，创建 4 个并发任务组成传感器采集流水线。演示任务调度、消息队列、互斥信号量、软件定时器等 RTOS 核心机制。

## 🧵 任务架构

```
Timer(2s) → 唤醒 Sensor(Prio3) → Queue → Process(Prio2) → Queue → Display(Prio2)
                                                                    ↓ Mutex
                                                                  I2C OLED
Log(Prio1): 5s 周期监控栈水位/堆剩余
```

## ⚡ 快速开始

```bash
# Keil μVision 5 打开 firmware/ 工程
# 选择 Software Simulation 模式
# 编译 → Debug → 打开 Logic Analyzer 观察任务切换
# View → Serial Windows → UART#1 查看系统日志
```

## 🛠️ 技术验证

| 知识点 | 验证方式 |
|--------|---------|
| 抢占式调度 | Sensor(3) 抢占 Process(2), Keil 逻辑分析仪观察 |
| 消息队列 | xQueueSend / xQueueReceive 解耦三级流水线 |
| 互斥信号量 | 保护 I2C 总线，防止 OLED 花屏 |
| 软件定时器 | 2s 周期触发采样，精度 > vTaskDelay |
| 任务通知 | 定时器 ISR → Sensor 零拷贝唤醒 |

## 🎯 面试话术

> "我在 Keil 纯仿真环境移植了 FreeRTOS，创建了 4 个任务构成传感器采集流水线。用消息队列解耦采集→处理→显示三个环节，互斥信号量保护共享的 I2C 总线——这个是关键，否则高优先级的 Sensor 任务会打断 Display 任务导致 OLED 花屏。Keil 的逻辑分析仪窗口可以直观看到任务切换的时序图。"

## 📁 项目结构

```
├── firmware/Core/
│   ├── Inc/  (FreeRTOSConfig.h, freertos_tasks.h)
│   └── Src/  (main.c, freertos_tasks.c)
└── README.md
```
