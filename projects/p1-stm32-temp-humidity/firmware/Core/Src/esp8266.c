#include "esp8266.h"
#include "uart.h"
#include "delay.h"
#include <string.h>
#include <stdio.h>

static char g_at_buf[512];

/* ── 发送 AT 指令并等待响应 ────────────────────────── */
static int ESP8266_SendCmd(const char *cmd, const char *expect,
                           uint32_t timeout_ms) {
    UART2_Send((const uint8_t *)cmd, strlen(cmd));
    UART2_Send((const uint8_t *)"\r\n", 2);

    memset(g_at_buf, 0, sizeof(g_at_buf));
    UART2_Recv((uint8_t *)g_at_buf, sizeof(g_at_buf) - 1, timeout_ms);

    return (strstr(g_at_buf, expect) != NULL) ? 0 : -1;
}

/* ── 公开 API ──────────────────────────────────────── */
void ESP8266_Init(uint32_t baudrate) {
    UART2_Init(baudrate);
    Delay_ms(2000); /* 等待模块启动 */
}

int ESP8266_Test(void) {
    return ESP8266_SendCmd("AT", "OK", 2000);
}

int ESP8266_Reset(void) {
    return ESP8266_SendCmd("AT+RST", "ready", 5000);
}

int ESP8266_ConnectWiFi(const char *ssid, const char *password) {
    /* 设置 Station 模式 */
    if (ESP8266_SendCmd("AT+CWMODE=1", "OK", 2000) != 0) return -1;

    /* 连接 WiFi */
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "AT+CWJAP=\"%s\",\"%s\"", ssid, password);
    return ESP8266_SendCmd(cmd, "OK", 15000);
}

int ESP8266_ConnectTCP(const char *host, uint16_t port) {
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "AT+CIPSTART=\"TCP\",\"%s\",%u", host, port);
    return ESP8266_SendCmd(cmd, "CONNECT", 10000);
}

int ESP8266_SendData(const uint8_t *data, uint16_t len) {
    char cmd[32];
    snprintf(cmd, sizeof(cmd), "AT+CIPSEND=%u", len);
    if (ESP8266_SendCmd(cmd, ">", 2000) != 0) return -1;

    UART2_Send(data, len);
    return ESP8266_SendCmd("", "SEND OK", 5000);
}

int ESP8266_ReceiveData(uint8_t *buf, uint16_t max_len, uint32_t timeout_ms) {
    return UART2_Recv(buf, max_len, timeout_ms);
}

/* ── MQTT AT 指令（乐鑫 ESP-AT ≥ 1.6 固件）─────────── */
int ESP8266_MQTTSetConfig(const char *client_id,
                          const char *username,
                          const char *password) {
    char cmd[256];
    snprintf(cmd, sizeof(cmd),
             "AT+MQTTUSERCFG=0,1,\"%s\",\"%s\",\"%s\",0,0,\"\"",
             client_id, username, password);
    return ESP8266_SendCmd(cmd, "OK", 3000);
}

int ESP8266_MQTTConnect(const char *broker, uint16_t port) {
    char cmd[128];
    snprintf(cmd, sizeof(cmd),
             "AT+MQTTCONN=0,\"%s\",%u,0", broker, port);
    return ESP8266_SendCmd(cmd, "OK", 10000);
}

int ESP8266_MQTTPublish(const char *topic, const char *payload,
                        uint8_t qos, uint8_t retain) {
    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "AT+MQTTPUB=0,\"%s\",\"%s\",%u,%u",
             topic, payload, qos, retain);
    return ESP8266_SendCmd(cmd, "OK", 5000);
}

int ESP8266_MQTTSubscribe(const char *topic, uint8_t qos) {
    char cmd[256];
    snprintf(cmd, sizeof(cmd),
             "AT+MQTTSUB=0,\"%s\",%u", topic, qos);
    return ESP8266_SendCmd(cmd, "OK", 5000);
}
