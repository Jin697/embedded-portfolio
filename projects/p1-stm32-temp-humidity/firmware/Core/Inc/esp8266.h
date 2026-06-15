/**
 * @file    esp8266.h
 * @brief   ESP8266 WiFi 模块 AT 指令驱动
 * @author  Reson Jin
 * @date    2025-10
 *
 * 接口说明：
 *   通过 USART2 与 ESP8266 通信，波特率 115200。
 *   支持 Station 模式连接 WiFi、TCP 透传、MQTT AT 指令。
 *
 * 硬件连接 (STM32F103C8T6)：
 *   PA2 (USART2_TX) → ESP8266 RX
 *   PA3 (USART2_RX) → ESP8266 TX
 *   模块独立供电 3.3V，峰值电流 ≥ 300mA
 */

#ifndef __ESP8266_H
#define __ESP8266_H

#include <stdint.h>

/* ── 公开 API ──────────────────────────────────── */

void    ESP8266_Init(uint32_t baudrate);
int     ESP8266_Test(void);
int     ESP8266_ConnectWiFi(const char *ssid, const char *password);
int     ESP8266_ConnectTCP(const char *host, uint16_t port);
int     ESP8266_SendData(const uint8_t *data, uint16_t len);
int     ESP8266_ReceiveData(uint8_t *buf, uint16_t max_len, uint32_t timeout_ms);
int     ESP8266_Reset(void);

/* ── MQTT AT (乐鑫官方固件 ≥1.6) ──────────────── */
int     ESP8266_MQTTSetConfig(const char *client_id,
                              const char *username,
                              const char *password);
int     ESP8266_MQTTConnect(const char *broker, uint16_t port);
int     ESP8266_MQTTPublish(const char *topic, const char *payload, uint8_t qos, uint8_t retain);
int     ESP8266_MQTTSubscribe(const char *topic, uint8_t qos);

#endif /* __ESP8266_H */
