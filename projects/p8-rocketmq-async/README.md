# 🚀 RocketMQ 异步任务调度引擎

> **Spring Boot 3 · Apache RocketMQ · MySQL · MyBatis-Plus**

![架构图](docs/architecture.png)
*（↑ 请替换为架构图：Producer → Topic → Consumer 流程）*

## 📋 项目概述

基于 RocketMQ 实现 IoT 设备指令的异步任务调度。大批量指令先入队列再后台消费，接口响应从 2s 降至 50ms。支持延时消息（OTA 预约升级）、顺序消息（固件分片）、事务消息（指令与 DB 状态一致）。

## ⚡ 快速开始

```bash
# 启动 RocketMQ + MySQL
docker-compose up -d
mvn spring-boot:run

# 发送异步指令
curl -X POST http://localhost:8082/api/command   -d '{"deviceId":"TH-001","cmd":"UPGRADE","delayLevel":3}'
```

## 🛠️ 技术栈

| 组件 | 技术 |
|------|------|
| 框架 | Spring Boot 3.2 |
| 消息队列 | Apache RocketMQ 5.x |
| 数据库 | MySQL 8.0 + MyBatis-Plus 3.5 |
| 构建 | Maven |

## 🎯 面试话术

> "我用 RocketMQ 解耦了 IoT 设备指令下发——同步接口 2 秒响应变成异步投递 50ms 返回。延时消息实现 OTA 预约升级，顺序消息保证固件包分片不乱序。事务消息最难：先发半消息→执行本地事务写数据库→成功提交/失败回滚，保证指令投递和数据库状态更新的原子性。"

## 📁 项目结构

```
├── pom.xml
├── docker-compose.yml
└── src/main/java/com/reson/rocketmq/
    ├── RocketMqApplication.java
    ├── producer/CommandProducer.java
    ├── consumer/InstructionConsumer.java
    ├── task/AsyncTaskRecord.java
    └── scheduler/RetryScheduler.java
```
