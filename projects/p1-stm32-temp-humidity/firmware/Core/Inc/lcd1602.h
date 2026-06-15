/**
 * @file    lcd1602.h
 * @brief   LCD1602 字符液晶驱动（4-bit 模式）
 * @author  Reson Jin
 * @date    2025-10
 *
 * 硬件连接 (STM32F103C8T6 GPIO)：
 *   RS  → PB0     RW  → GND (只写模式)
 *   EN  → PB1     D4  → PB4
 *   D5  → PB5     D6  → PB6
 *   D7  → PB7
 *   V0  → 10kΩ 电位器(对比度调节)
 */

#ifndef __LCD1602_H
#define __LCD1602_H

#include <stdint.h>

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(const char *str);
void LCD_Printf(uint8_t row, uint8_t col, const char *fmt, ...);

#endif /* __LCD1602_H */
