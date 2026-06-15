/**
 * @file    dht22.h
 * @brief   DHT22 / AM2302 温湿度传感器驱动（单总线 bit-bang）
 * @author  Reson Jin
 * @date    2025-10
 *
 * 协议说明：
 *   MCU 发送起始信号 → DHT22 响应 → 40 bit 数据（湿度高8 + 湿度低8
 *   + 温度高8 + 温度低8 + 校验8）
 *
 * 硬件要求：
 *   - GPIO 开漏输出 + 外部 4.7kΩ 上拉电阻
 *   - 定时器微秒级延时（SysTick 或 DWT）
 *
 * 使用示例：
 *   DHT22_Init();
 *   float temp, hum;
 *   if (DHT22_Read(&temp, &hum) == DHT22_OK) {
 *       printf("Temp: %.1f C, Hum: %.1f %%\n", temp, hum);
 *   }
 */

#ifndef __DHT22_H
#define __DHT22_H

#include <stdint.h>

#define DHT22_OK       0
#define DHT22_TIMEOUT -1
#define DHT22_CHKSUM  -2

/**
 * @brief 初始化 DHT22 引脚，配置为开漏输出
 */
void DHT22_Init(void);

/**
 * @brief 读取温湿度数据
 * @param temperature 温度指针（输出，单位：°C）
 * @param humidity    湿度指针（输出，单位：%RH）
 * @return DHT22_OK 成功，负值为错误码
 */
int DHT22_Read(float *temperature, float *humidity);

#endif /* __DHT22_H */
