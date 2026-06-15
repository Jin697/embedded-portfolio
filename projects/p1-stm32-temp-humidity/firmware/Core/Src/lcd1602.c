#include "lcd1602.h"
#include "delay.h"
#include <stdarg.h>
#include <stdio.h>

#define RS_PORT  GPIOB
#define EN_PORT  GPIOB
#define D4_PORT  GPIOB
#define RS_PIN   GPIO_PIN_0
#define EN_PIN   GPIO_PIN_1
#define D4_PIN   GPIO_PIN_4
#define D5_PIN   GPIO_PIN_5
#define D6_PIN   GPIO_PIN_6
#define D7_PIN   GPIO_PIN_7

static void LCD_WriteNibble(uint8_t nibble) {
    HAL_GPIO_WritePin(D4_PORT, D4_PIN, (nibble & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D5_PORT, D5_PIN, (nibble & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D6_PORT, D6_PIN, (nibble & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D7_PORT, D7_PIN, (nibble & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    /* EN 脉冲: 高 → 低 */
    HAL_GPIO_WritePin(EN_PORT, EN_PIN, GPIO_PIN_SET);
    Delay_us(1);
    HAL_GPIO_WritePin(EN_PORT, EN_PIN, GPIO_PIN_RESET);
    Delay_us(50);
}

static void LCD_WriteCmd(uint8_t cmd) {
    HAL_GPIO_WritePin(RS_PORT, RS_PIN, GPIO_PIN_RESET);
    LCD_WriteNibble(cmd >> 4);
    LCD_WriteNibble(cmd & 0x0F);
    if (cmd < 4) Delay_ms(2);
    else         Delay_us(50);
}

static void LCD_WriteData(uint8_t data) {
    HAL_GPIO_WritePin(RS_PORT, RS_PIN, GPIO_PIN_SET);
    LCD_WriteNibble(data >> 4);
    LCD_WriteNibble(data & 0x0F);
    Delay_us(50);
}

void LCD_Init(void) {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin   = RS_PIN | EN_PIN | D4_PIN | D5_PIN | D6_PIN | D7_PIN;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &gpio);

    Delay_ms(50);
    /* 4-bit 模式初始化序列 */
    LCD_WriteNibble(0x03); Delay_ms(5);
    LCD_WriteNibble(0x03); Delay_us(150);
    LCD_WriteNibble(0x03);
    LCD_WriteNibble(0x02);           /* 切换到 4-bit 模式 */
    LCD_WriteCmd(0x28);              /* 2 行, 5x8 点阵 */
    LCD_WriteCmd(0x0C);              /* 显示开, 光标关 */
    LCD_WriteCmd(0x06);              /* 地址自增, 不移屏 */
    LCD_WriteCmd(0x01);              /* 清屏 */
    Delay_ms(2);
}

void LCD_Clear(void) {
    LCD_WriteCmd(0x01);
    Delay_ms(2);
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    const uint8_t addr[2] = {0x00, 0x40};
    LCD_WriteCmd(0x80 | (addr[row] + col));
}

void LCD_Print(const char *str) {
    while (*str) LCD_WriteData((uint8_t)*str++);
}

void LCD_Printf(uint8_t row, uint8_t col, const char *fmt, ...) {
    char buf[17];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    LCD_SetCursor(row, col);
    LCD_Print(buf);
}
