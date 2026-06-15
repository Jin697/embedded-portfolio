# 🌡️ STM32 温湿度远程监测系统

> **Proteus 仿真 · Keil μVision 5 · STM32F103C8T6**

![Proteus仿真截图](docs/proteus_screenshot.png)
*（↑ 请替换为你的 Proteus 仿真截图：全屏截图，展示 STM32 + DHT22 + LCD1602 电路和运行效果）*

## 📋 项目概述

基于 STM32F103C8T6 的温湿度监测系统，使用 DHT22 传感器采集环境数据，通过 LCD1602 实时显示，ESP8266 WiFi 模块经 MQTT 协议上报云端。项目全部在 Proteus + Keil 仿真环境中完成。

## 🧱 系统架构

```
DHT22 ──(OneWire)──► STM32F103 ──(UART)──► ESP8266(COMPIM) ──► MQTT Broker
                         │
                    LCD1602 + 蜂鸣器
```

## ⚡ 快速开始

```bash
# 1. 用 Keil μVision 5 打开 firmware/ 工程
# 2. 编译 → 生成 hex 文件
# 3. 在 Proteus 中加载 hex 到 STM32F103C8T6
# 4. 运行仿真，观察 LCD1602 显示温湿度
# 5. 启动 Python 上位机接收 MQTT 数据
cd python/
pip install paho-mqtt matplotlib
python data_logger.py
```

## 🛠️ 技术栈

| 层级 | 技术 |
|------|------|
| MCU | STM32F103C8T6 (ARM Cortex-M3) |
| 传感器 | DHT22 单总线协议 |
| 通信 | ESP8266 AT 指令 / MQTT v3.1.1 / COMPIM 虚拟串口 |
| 显示 | LCD1602 (4-bit 并行) |
| 仿真 | Proteus 8.x + Keil μVision 5 |
| 上位机 | Python (paho-mqtt + matplotlib) |

## 🎯 面试话术

> "DHT22 单总线驱动是我用寄存器延时写的，没用 HAL 库的 HAL_Delay（精度不够）。读数据的过程中关全局中断防止时序被打断——DHT22 对时序要求是微秒级的，系统中断插进来一次，后面 39 位全错。ESP8266 因为 Proteus 没有原生模型，我用 COMPIM 虚拟串口桥接到 PC 端的 mosquitto Broker，在纯仿真环境验证了完整的 AT 指令→WiFi→MQTT 数据上报链路。"

## 📁 项目结构

```
├── firmware/Core/
│   ├── Inc/  (config.h, dht22.h, esp8266.h, lcd1602.h)
│   └── Src/  (main.c, dht22.c, esp8266.c, lcd1602.c)
├── python/   (data_logger.py)
├── docs/     (schematic.md)
└── README.md
```

---

*Reson Jin · 浙江万里学院 物联网工程*
