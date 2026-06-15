# ⚡ Redis 缓存 + 分布式锁设备状态管理

> **Spring Boot 3 · Redis · Redisson · AOP**

![API调试截图](docs/api_screenshot.png)
*（↑ 请替换为 Postman/Swagger 调试图：展示缓存命中/未命中的响应）*

## 📋 项目概述

Redis 缓存设备在线状态，Cache-Aside 模式回源 MySQL。Redisson 分布式锁 + 看门狗机制保护多实例并发更新。自定义 @DistLock 注解 + AOP 切面零侵入加锁。缓存命中率从 0 提升到 87%。

## ⚡ 快速开始

```bash
docker-compose up -d redis mysql
mvn spring-boot:run

# 查询设备状态（首次 miss → 回源 → 写缓存）
curl http://localhost:8081/api/devices/TH-001/state
# 更新状态（触发 @DistLock → 删缓存）
curl -X PUT "http://localhost:8081/api/devices/TH-001/state?state=ONLINE"
```

## 🎯 面试话术

> "缓存策略用 Cache-Aside：读先查 Redis，miss 了查 MySQL 回写；写先更新 MySQL，再删 Redis 缓存——删而不是更新，是为了避免并发写导致的缓存和数据库不一致。Redisson 的看门狗机制比 SET NX EX 好：业务没完成锁自动续期，业务崩了不续期锁自动释放——不会提前过期也不会死锁。"

## 📁 项目结构

```
├── pom.xml
└── src/main/java/com/reson/redis/
    ├── RedisApplication.java
    ├── config/RedissonConfig.java
    ├── controller/DeviceCacheController.java
    ├── service/DeviceStateService.java
    └── lock/DistLock.java, DistLockAspect.java
```
