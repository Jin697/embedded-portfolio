# STM32 CAN 总线多节点通信实验

> **简历项目 P6（硬件方向）** — 车规级通信协议实战

## 📋 项目概述

基于 STM32F407 双板 + MCP2551 CAN 收发器，实现 CAN 2.0B 总线多节点通信。一板作为传感器节点（发送温湿度数据），另一板作为网关节点（接收→解析→UART 转发上位机）。演示 CAN 帧结构、滤波器配置、中断接收、总线错误处理等工业通信核心技能。

## 🧱 系统架构

```
┌──────────────┐  CAN_H/CAN_L 差分  ┌──────────────┐
│ Node A       │◄═════════════════►│ Node B       │
│ (传感器节点)  │  1Mbps 总线       │ (网关节点)    │
│ STM32F407    │                   │ STM32F407    │
│ + DHT22      │                   │ + UART→PC    │
└──────────────┘                   └──────────────┘
```

## 💡 核心技术

| 技术点 | 实现要点 |
|--------|---------|
| CAN 2.0B | 标准帧 (11-bit ID) + 扩展帧 (29-bit ID) 双模式 |
| 波特率 | 1Mbps, APB1=42MHz → Prescaler=7, BS1=3, BS2=2 |
| 硬件滤波器 | 16 个筛选器组, ID 掩码模式, 仅收目标 ID |
| FIFO 中断接收 | FIFO0 满中断 → 解析 → 回环确认 |
| 总线错误处理 | 发送失败自动重发 + 错误计数监控 |
| TEC/REC 监控 | 发送/接收错误计数器实时上报 |
| UART 网关 | CAN → 解析 → JSON → PC 上位机 |

## 📁 文件

```
p6-can-bus/
├── README.md
├── firmware/Core/
│   ├── Inc/
│   │   ├── config.h       # CAN 波特率/ID/引脚配置
│   │   └── can.h          # CAN 驱动接口（发/收/滤波/状态）
│   └── Src/
│       ├── main.c         # 双模式主程序 (NODE_ROLE=A/B)
│       └── can.c          # CAN 驱动实现
```

## ⚡ 使用

```bash
# Node A (传感器发送者)
# 修改 config.h: #define NODE_ROLE 'A'
make clean && make && make flash

# Node B (网关接收者)
# 修改 config.h: #define NODE_ROLE 'B'
make clean && make && make flash

# PC 端观察网关输出
screen /dev/tty.usbmodem* 115200
```

## 🎯 面试话术

> "我用两块 STM32F407 通过 CAN 总线通信，一块模拟传感器节点周期发送数据帧，另一块做网关接收并转发到上位机。CAN 波特率配到 1Mbps，用硬件过滤器只接收目标 ID，减少 CPU 中断负担。还加了发送错误计数器 TEC 监控，超过阈值自动关断节点，这是车规级 CAN 的基本容错要求。"

---

*Reson Jin · 2026-06*
