#ifndef __UART_H
#define __UART_H
#include <stdint.h>
void UART1_Init(uint32_t baudrate);  /* 调试串口 PA9/PA10 */
void UART2_Init(uint32_t baudrate);  /* ESP8266 通信串口 PA2/PA3 */
int  UART1_Printf(const char *fmt, ...);
int  UART2_Send(const uint8_t *data, uint16_t len);
int  UART2_Recv(uint8_t *buf, uint16_t max_len, uint32_t timeout_ms);
#endif
