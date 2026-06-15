#ifndef __CONFIG_H
#define __CONFIG_H

/* ── WiFi 配置 ──────────────────── */
#define WIFI_SSID       "你的WiFi名"
#define WIFI_PASSWORD   "你的WiFi密码"

/* ── MQTT 云平台配置 ───────────── */
#define MQTT_BROKER     "broker.emqx.io"
#define MQTT_PORT       1883
#define MQTT_CLIENT_ID  "stm32_dht22_001"
#define MQTT_TOPIC_TEMP "sensor/temperature"
#define MQTT_TOPIC_HUM  "sensor/humidity"
#define MQTT_USERNAME   ""
#define MQTT_PASSWORD   ""

/* ── 采样周期 (ms) ─────────────── */
#define SAMPLE_INTERVAL_MS  5000

/* ── 报警阈值 ──────────────────── */
#define TEMP_HIGH_THRESHOLD  35.0f
#define HUM_LOW_THRESHOLD    30.0f

/* ── 引脚定义 ──────────────────── */
#define DHT22_PIN_PORT  GPIOA
#define DHT22_PIN_NUM   0        /* PA0 → DHT22 DATA */
#define BUZZER_PORT     GPIOC
#define BUZZER_PIN      13       /* PC13 → 蜂鸣器 */

#endif /* __CONFIG_H */
