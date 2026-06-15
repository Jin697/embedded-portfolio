# 硬件接线图

## STM32F103C8T6 ↔ DHT22

| STM32 | DHT22 |
|-------|-------|
| PA0   | DATA  |
| 3.3V  | VCC   |
| GND   | GND   |

> DATA 引脚外接 4.7kΩ 上拉电阻至 3.3V

## STM32F103C8T6 ↔ ESP8266-01S

| STM32     | ESP8266 |
|-----------|---------|
| PA2 (TX)  | RX      |
| PA3 (RX)  | TX      |
| 3.3V      | VCC     |
| 3.3V      | CH_PD   |
| GND       | GND     |

> ⚠️ ESP8266 需独立供电（峰值 300mA），不可从 STM32 3.3V 引脚取电

## STM32F103C8T6 ↔ LCD1602 (4-bit 并行)

| STM32 | LCD1602 |
|-------|---------|
| PB0   | RS      |
| PB1   | EN      |
| PB4   | D4      |
| PB5   | D5      |
| PB6   | D6      |
| PB7   | D7      |
| GND   | RW      |
| 5V    | VCC     |
| GND   | GND     |
| 电位器中心 | V0 (对比度) |

## STM32 ↔ 蜂鸣器

| STM32 | 蜂鸣器 |
|-------|--------|
| PC13  | I/O    |
| 3.3V  | VCC    |
| GND   | GND    |

> 有源蜂鸣器：低电平触发，PC13 输出低 → 蜂鸣
