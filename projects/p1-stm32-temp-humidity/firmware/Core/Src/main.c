/**
 * @file    main.c
 * @brief   基于 STM32 的温湿度远程监测系统
 * @author  Reson Jin
 * @date    2025-10
 *
 * 系统功能：
 *   1. DHT22 周期性采集温湿度
 *   2. LCD1602 本地实时显示
 *   3. ESP8266 WiFi 连接 + MQTT 云端上报
 *   4. 阈值超限蜂鸣器报警（温度 > 35°C 或 湿度 < 30%）
 *   5. 调试串口输出日志
 */

#include "dht22.h"
#include "esp8266.h"
#include "lcd1602.h"
#include "delay.h"
#include "uart.h"
#include "config.h"
#include <stdio.h>

/* ── 全局状态 ─────────────────────────────────────── */
typedef enum {
    SYS_INIT,
    SYS_WIFI_CONNECTING,
    SYS_MQTT_CONNECTING,
    SYS_RUNNING,
    SYS_ERROR
} SystemState;

static SystemState g_state = SYS_INIT;
static uint32_t    g_last_sample_tick = 0;
static float       g_temperature = 0.0f;
static float       g_humidity    = 0.0f;

/* ── 蜂鸣器控制 ───────────────────────────────────── */
static void Buzzer_Init(void) {
    __HAL_RCC_GPIOC_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin   = BUZZER_PIN;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(BUZZER_PORT, &gpio);
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET); /* 低电平触发蜂鸣器 → 初始拉高（关闭） */
}

static void Buzzer_Beep(uint32_t ms) {
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
    Delay_ms(ms);
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);
}

/* ── 检查报警 ─────────────────────────────────────── */
static void CheckAlarm(void) {
    if (g_temperature > TEMP_HIGH_THRESHOLD) {
        UART1_Printf("[ALARM] 温度过高: %.1f C\n", g_temperature);
        Buzzer_Beep(200);
    }
    if (g_humidity < HUM_LOW_THRESHOLD) {
        UART1_Printf("[ALARM] 湿度过低: %.1f %%\n", g_humidity);
        Buzzer_Beep(200);
    }
}

/* ── 初始化所有外设 ──────────────────────────────── */
static void Hardware_Init(void) {
    HAL_Init();
    SystemClock_Config();  /* 系统时钟 72 MHz — 由 CubeMX 生成 */
    Delay_Init();

    UART1_Init(115200);
    DHT22_Init();
    LCD_Init();
    Buzzer_Init();

    UART1_Printf("\r\n=== STM32 温湿度监测系统 ===\r\n");
    UART1_Printf("硬件初始化完毕\r\n");

    /* ─ 初始化 WiFi 模块 ─ */
    ESP8266_Init(115200);
    if (ESP8266_Test() != 0) {
        UART1_Printf("[FAIL] ESP8266 无响应\r\n");
        g_state = SYS_ERROR;
        return;
    }
    UART1_Printf("[OK] ESP8266 就绪\r\n");
}

/* ── WiFi + MQTT 连接 ─────────────────────────────── */
static int Network_Connect(void) {
    UART1_Printf("连接 WiFi: %s ...\r\n", WIFI_SSID);
    if (ESP8266_ConnectWiFi(WIFI_SSID, WIFI_PASSWORD) != 0) {
        UART1_Printf("[FAIL] WiFi 连接失败\r\n");
        return -1;
    }
    UART1_Printf("[OK] WiFi 已连接\r\n");

    ESP8266_MQTTSetConfig(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD);

    UART1_Printf("连接 MQTT: %s:%u ...\r\n", MQTT_BROKER, MQTT_PORT);
    if (ESP8266_MQTTConnect(MQTT_BROKER, MQTT_PORT) != 0) {
        UART1_Printf("[FAIL] MQTT 连接失败\r\n");
        return -1;
    }
    UART1_Printf("[OK] MQTT 已连接\r\n");
    return 0;
}

/* ── 上报数据 ─────────────────────────────────────── */
static void PublishData(void) {
    char payload[64];
    snprintf(payload, sizeof(payload), "{\"temp\":%.1f,\"hum\":%.1f}",
             g_temperature, g_humidity);
    ESP8266_MQTTPublish(MQTT_TOPIC_TEMP, payload, 0, 0);
}

/* ── 主循环 ──────────────────────────────────────── */
int main(void) {
    Hardware_Init();

    if (g_state != SYS_ERROR) {
        LCD_Clear();
        LCD_Printf(0, 0, "STM32 IoT Monitor");
        LCD_Printf(1, 0, "Connecting WiFi...");
        g_state = SYS_WIFI_CONNECTING;
    }

    while (1) {
        switch (g_state) {
        case SYS_WIFI_CONNECTING:
            if (Network_Connect() == 0) {
                g_state = SYS_RUNNING;
                LCD_Clear();
            } else {
                g_state = SYS_ERROR;
                LCD_Printf(1, 0, "WiFi FAIL!");
            }
            break;

        case SYS_RUNNING: {
            uint32_t now = HAL_GetTick();
            if (now - g_last_sample_tick >= SAMPLE_INTERVAL_MS) {
                g_last_sample_tick = now;

                /* ─ 读取 DHT22 ─ */
                int ret = DHT22_Read(&g_temperature, &g_humidity);
                if (ret != DHT22_OK) {
                    UART1_Printf("[WARN] DHT22 读取失败 (code=%d)\r\n", ret);
                    LCD_Printf(1, 0, "Sensor ERR!    ");
                    break;
                }

                /* ─ 本地显示 ─ */
                LCD_Printf(0, 0, "T:%.1fC H:%.1f%% ",
                           g_temperature, g_humidity);

                /* ─ 串口日志 ─ */
                UART1_Printf("[DATA] T=%.1f C  H=%.1f %%\r\n",
                             g_temperature, g_humidity);

                /* ─ 云端上报 ─ */
                PublishData();

                /* ─ 阈值报警 ─ */
                CheckAlarm();

                /* ─ LCD 第二行显示状态 ─ */
                LCD_Printf(1, 0, "MQTT OK  %lu s",
                           now / 1000);
            }
            break;
        }

        case SYS_ERROR:
            LCD_Printf(0, 0, "SYSTEM ERROR   ");
            Buzzer_Beep(500);
            Delay_ms(2000);
            /* 尝试复位 ESP8266 */
            ESP8266_Reset();
            g_state = SYS_WIFI_CONNECTING;
            break;

        default:
            break;
        }
    }
}
