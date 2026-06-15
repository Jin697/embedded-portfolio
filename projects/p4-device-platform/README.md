# 🔧 物联网设备管理平台（后端 API）

> **Spring Boot 3.2 · MyBatis-Plus · MySQL · Docker · EasyExcel**

![Swagger截图](docs/swagger_screenshot.png)
*（↑ 请替换为 Swagger UI 截图：展示 /api/devices 接口列表）*

## 📋 项目概述

IoT 设备管理后端 API：设备 CRUD、动态分页筛选、批量状态更新、Excel 流式导出。Docker Compose 一键启动 MySQL + 应用。配套 Python 数据对账与修复脚本。

## ⚡ 快速开始

```bash
docker-compose up -d
mvn spring-boot:run
open http://localhost:8080/doc.html  # Knife4j API 文档
```

## 🛠️ 技术栈

| 层级 | 技术 |
|------|------|
| 框架 | Spring Boot 3.2 |
| ORM | MyBatis-Plus 3.5 + 动态 SQL |
| 数据库 | MySQL 8.0 |
| 导出 | EasyExcel (SAX 流式) |
| 部署 | Docker Compose |
| 运维 | Python 对账/修复脚本 |

## 🎯 面试话术

> "EasyExcel 流式导出是我觉得最值得讲的技术点。传统 POI 把整个 Excel 放内存，百万级直接 OOM。EasyExcel 用 SAX 逐行解析+逐行 flush，内存里永远只有当前行。这个思路在后端面试中到处通——处理大文件用流不用全量加载。"

## 📁 项目结构

```
├── pom.xml
├── Dockerfile
├── docker-compose.yml
└── src/main/java/com/reson/device/
    ├── Application.java
    ├── entity/      (Device, DeviceData, ApproveFlow, DictItem)
    ├── mapper/      (动态 SQL 分页 + 聚合查询)
    ├── service/     (业务逻辑)
    └── controller/  (REST API + Excel 导出)
```
