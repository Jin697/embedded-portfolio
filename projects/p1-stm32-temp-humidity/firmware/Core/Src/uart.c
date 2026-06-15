#include "uart.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* 简化的 HAL 风格 UART 封装 — 实际使用时替换为 STM32CubeMX 生成的 HAL 代码 */
/* 此处展示驱动设计，具体寄存器操作取决于 HAL 库版本 */

static UART_HandleTypeDef huart1;
static UART_HandleTypeDef huart2;
static char g_print_buf[256];

void UART1_Init(uint32_t baudrate) {
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* PA9 = TX, PA10 = RX, Alternate Function Push-Pull */
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin   = GPIO_PIN_9 | GPIO_PIN_10;
    gpio.Mode  = GPIO_MODE_AF_PP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);

    huart1.Instance          = USART1;
    huart1.Init.BaudRate     = baudrate;
    huart1.Init.WordLength   = UART_WORDLENGTH_8B;
    huart1.Init.StopBits     = UART_STOPBITS_1;
    huart1.Init.Parity       = UART_PARITY_NONE;
    huart1.Init.Mode         = UART_MODE_TX_RX;
    HAL_UART_Init(&huart1);
}

void UART2_Init(uint32_t baudrate) {
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin   = GPIO_PIN_2 | GPIO_PIN_3;
    gpio.Mode  = GPIO_MODE_AF_PP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);

    huart2.Instance          = USART2;
    huart2.Init.BaudRate     = baudrate;
    huart2.Init.WordLength   = UART_WORDLENGTH_8B;
    huart2.Init.StopBits     = UART_STOPBITS_1;
    huart2.Init.Parity       = UART_PARITY_NONE;
    huart2.Init.Mode         = UART_MODE_TX_RX;
    HAL_UART_Init(&huart2);
}

int UART1_Printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(g_print_buf, sizeof(g_print_buf), fmt, args);
    va_end(args);
    HAL_UART_Transmit(&huart1, (uint8_t*)g_print_buf, len, 100);
    return len;
}

int UART2_Send(const uint8_t *data, uint16_t len) {
    return (HAL_UART_Transmit(&huart2, (uint8_t*)data, len, 1000) == HAL_OK) ? 0 : -1;
}

int UART2_Recv(uint8_t *buf, uint16_t max_len, uint32_t timeout_ms) {
    uint16_t idx = 0;
    uint32_t t_start = HAL_GetTick();
    while (idx < max_len) {
        if (HAL_UART_Receive(&huart2, &buf[idx], 1, 1) == HAL_OK) {
            idx++;
        }
        if (HAL_GetTick() - t_start > timeout_ms) break;
    }
    return idx;
}
