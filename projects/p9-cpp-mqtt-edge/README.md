# 📡 C++ MQTT 边缘数据采集服务

> **C++17 · libmosquitto · SQLite3 · CMake**

![运行截图](docs/console_screenshot.png)
*（↑ 请替换为终端运行截图：三线程输出 Collector → Reporter → Store）*

## 📋 项目概述

C++17 实现的边缘网关：Collector 线程读串口传感器 → Reporter 线程 MQTT 上报 → LocalStore 线程 SQLite 持久化。断网离线缓存 + 网络恢复后 FIFO 顺序补传。在树莓派 512MB 内存下运行，内存占用 <15MB。

## ⚡ 编译运行

```bash
brew install mosquitto sqlite3 nlohmann-json
mkdir build && cd build && cmake .. && make
./mqtt_edge /dev/ttyUSB0 tcp://broker.emqx.io:1883
```

## 🎯 面试话术

> "边缘计算的价值：山区气象站 4G 信号差，数据如果直发云端会频繁丢包。本地网关先汇总、去重、压缩，每 10 秒发一次，省流量 90%。断网时数据存 SQLite (synced=0)，恢复后按时间戳顺序补传——FIFO 保证数据不乱序。C++ 编译成机器码直接跑，整个服务不到 15MB，Java 的 JVM 启动就吃 200MB+。"

## 📁 项目结构

```
├── CMakeLists.txt
└── src/
    ├── main.cpp        (入口 + 三线程)
    ├── collector.cpp   (串口读取)
    ├── reporter.cpp    (MQTT + 离线补传)
    └── local_store.cpp (SQLite)
```
