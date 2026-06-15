# C++ Modbus RTU 协议栈 & 设备模拟器

> **简历项目 P10（软件方向 C++）** — 工业协议栈实现 + 底层编程能力

## 📋 项目概述

C++17 实现 Modbus RTU 协议栈（主站 + 从站），支持 01/02/03/04/05/06/15/16 八种功能码的完整编解码。附带虚拟从站模拟器，可在一台 PC 上做主站↔从站闭环测试。展示 CRC-16 校验、串口帧边界检测（3.5 字符静默间隔）等底层细节处理能力。

## 🧱 技术栈

| 层级 | 技术 |
|------|------|
| 语言 | C++17 |
| 构建 | CMake 3.20 |
| 串口 | LibSerial |
| 测试 | GoogleTest |

## 📁 文件

```
p10-cpp-modbus/
├── README.md
├── CMakeLists.txt
└── src/
    ├── modbus_types.h      # PDU/ADU 结构体 + 功能码枚举
    ├── crc16.h             # 查表法 CRC-16-Modbus
    ├── modbus_master.cpp   # 主站：构建帧 → 发送 → 等待响应 → 解析
    ├── modbus_slave.cpp    # 从站：监听 → 解析 → 处理 → 响应
    ├── device_sim.cpp      # 虚拟从站模拟器
    └── main.cpp            # CLI 入口
```

## ⚡ 编译运行

```bash
# macOS
brew install libserial
mkdir build && cd build && cmake .. && make

# 启动模拟从站
./modbus_sim --mode slave --port /tmp/vmodbus0 --addr 1

# 主站读取保持寄存器
./modbus_sim --mode master --port /tmp/vmodbus0 --cmd "read_holding 1 0 10"
```

## 🎯 面试话术

> "我从零实现了 Modbus RTU 协议栈，支持 8 种功能码的完整编解码、CRC-16 查表校验、3.5 字符静默间隔帧边界检测。主站自动重发 + 超时重试，从站通过内存映射表响应。还写了一个虚拟从站模拟器，能做闭环测试。理解 Modbus 帧格式后，任何工业设备的通信调试我都能快速上手。"

---

*Reson Jin · 2026-06*
