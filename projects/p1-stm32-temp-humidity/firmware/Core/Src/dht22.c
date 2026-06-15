#include "dht22.h"
#include "delay.h"
#include "config.h"

/* ── 私有宏 ──────────────────────────────────────── */
#define DHT22_OUT()  do {                                    \
    GPIO_InitTypeDef g = {0};                                \
    g.Pin   = (1U << DHT22_PIN_NUM);                         \
    g.Mode  = GPIO_MODE_OUTPUT_OD;                           \
    g.Pull  = GPIO_NOPULL;                                   \
    g.Speed = GPIO_SPEED_FREQ_MEDIUM;                        \
    HAL_GPIO_Init(DHT22_PIN_PORT, &g);                       \
} while(0)

#define DHT22_IN()   do {                                    \
    GPIO_InitTypeDef g = {0};                                \
    g.Pin   = (1U << DHT22_PIN_NUM);                         \
    g.Mode  = GPIO_MODE_INPUT;                               \
    g.Pull  = GPIO_PULLUP;                                   \
    HAL_GPIO_Init(DHT22_PIN_PORT, &g);                       \
} while(0)

#define DHT22_HIGH()  HAL_GPIO_WritePin(DHT22_PIN_PORT, (1U << DHT22_PIN_NUM), GPIO_PIN_SET)
#define DHT22_LOW()   HAL_GPIO_WritePin(DHT22_PIN_PORT, (1U << DHT22_PIN_NUM), GPIO_PIN_RESET)
#define DHT22_READ()  HAL_GPIO_ReadPin(DHT22_PIN_PORT, (1U << DHT22_PIN_NUM))

/* ── DHT22 Init ──────────────────────────────────── */
void DHT22_Init(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    DHT22_OUT();
    DHT22_HIGH();  /* 空闲状态：高电平 */
}

/* ── 内部辅助 ────────────────────────────────────── */
static int DHT22_WaitLevel(uint8_t expect, uint32_t timeout_us) {
    uint32_t t = 0;
    while (DHT22_READ() != expect) {
        if (++t > timeout_us) return DHT22_TIMEOUT;
        Delay_us(1);
    }
    return DHT22_OK;
}

/* ── 公开 API: DHT22_Read ────────────────────────── */
int DHT22_Read(float *temperature, float *humidity) {
    uint8_t data[5] = {0};
    uint32_t t_start;

    /* 1) 主机发送起始信号：拉低 ≥ 1ms → 释放，等待响应 */
    DHT22_OUT();
    DHT22_LOW();
    Delay_ms(5);                 /* 拉低 5ms（≥ 1ms 即可） */
    DHT22_HIGH();
    Delay_us(30);                /* 释放后等 30us */

    DHT22_IN();

    /* 2) DHT22 响应：拉低 ~80us → 拉高 ~80us */
    if (DHT22_WaitLevel(0, 100) != DHT22_OK) return DHT22_TIMEOUT;
    if (DHT22_WaitLevel(1, 100) != DHT22_OK) return DHT22_TIMEOUT;

    /* 3) 读取 40 bit 数据 */
    for (int byte = 0; byte < 5; byte++) {
        for (int bit = 0; bit < 8; bit++) {
            /* 每个 bit 以 ~50us 低电平开始 */
            if (DHT22_WaitLevel(0, 100) != DHT22_OK) return DHT22_TIMEOUT;
            t_start = 0;
            /* 等待高电平结束 →  测量高电平持续时长 */
            while (DHT22_READ() == 1) {
                if (++t_start > 150) return DHT22_TIMEOUT;
                Delay_us(1);
            }
            data[byte] <<= 1;
            if (t_start > 30) data[byte] |= 1;    /* 高电平 > 30us → bit = 1 */
        }
    }

    DHT22_OUT();
    DHT22_HIGH();

    /* 4) 校验 */
    uint8_t chk = data[0] + data[1] + data[2] + data[3];
    if (chk != data[4]) return DHT22_CHKSUM;

    /* 5) 计算温湿度 (DHT22: 分辨率 0.1) */
    uint16_t hum_raw  = (uint16_t)(data[0] << 8) | data[1];
    uint16_t temp_raw = (uint16_t)(data[2] << 8) | data[3];

    /* 温度最高位为 1 → 负温度 (实际极少出现) */
    float temp = (temp_raw & 0x8000) ? -(float)(temp_raw & 0x7FFF) / 10.0f
                                     :  (float)temp_raw / 10.0f;
    *humidity    = (float)hum_raw / 10.0f;
    *temperature = temp;

    return DHT22_OK;
}
