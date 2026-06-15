# ⚙️ 直流电机 PID 速度闭环控制系统

> **Proteus 仿真 · Keil μVision 5 · STM32F407**

![Proteus仿真截图](docs/proteus_screenshot.png)
*（↑ 请替换为你的 Proteus 仿真截图：展示 L298N + DC Motor + 信号发生器 + 运行波形）*

## 📋 项目概述

在 Proteus 中搭建直流电机闭环调速系统。STM32F407 输出 20kHz PWM 驱动 L298N，信号发生器产生正交 A/B 相脉冲模拟编码器反馈，增量式 PID 算法实时调节占空比。Python 上位机在线调参并绘制阶跃响应曲线。

## 🧱 控制架构

```
目标转速 ──► [PID控制器] ──► PWM ──► L298N ──► DC Motor
                ▲                              │
                │     编码器反馈 (信号发生器)  ◄─┘
                └──────────────────────────────┘
```

## ⚡ 快速开始

```bash
# Keil 编译 → hex → 加载到 Proteus STM32F407
# 启动 Python 调参工具
cd python/ && pip install pyserial matplotlib
python pid_tuner.py
# 串口命令
> set 150       # 目标转速 150 RPM
> tune 3.0 1.0 0.15  # 在线修改 Kp Ki Kd
```

## 🛠️ 技术栈

| 技术 | 实现 |
|------|------|
| PID 算法 | 增量式 PID（积分分离 + 输出限幅 + 死区） |
| PWM | TIM3 CH1, 20kHz（避开人耳听觉范围） |
| 编码器测速 | TIM2 编码器模式, M/T 法, 4 倍频 |
| 控制频率 | 100 Hz |
| 上位机 | Python + PySerial + matplotlib |

## 🎯 面试话术

> "我用增量式 PID 实现了电机速度闭环。增量式的优势是不需要累加历史误差——内存友好，而且手动/自动切换时输出不会跳变。加了积分分离防止积分饱和（大误差时积分衰减），加了死区控制防止稳态抖动。PID 参数先用 Ziegler-Nichols 临界比例度法找初始值，再用 Python 上位机在线微调——看阶跃响应的超调量和调节时间直观地调。"

## 📁 项目结构

```
├── firmware/Core/
│   ├── Inc/  (pid.h, encoder.h, motor.h, config.h)
│   └── Src/  (main.c, pid.c, encoder.c, motor.c, serial_cmd.c)
├── python/   (pid_tuner.py)
└── README.md
```
