#include "delay.h"

/* 微秒级延时实现：利用 Cortex-M3 DWT 周期计数器
   前提：SystemCoreClock 已正确配置（通常 72MHz for STM32F103） */
static uint32_t g_fac_us = 0;  /* 1 us 对应的 DWT 计数值 */

void Delay_Init(void) {
    /* 使能 DWT（Data Watchpoint and Trace） */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
    g_fac_us = SystemCoreClock / 1000000;
}

void Delay_us(uint32_t us) {
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * g_fac_us;
    while ((DWT->CYCCNT - start) < ticks);
}

void Delay_ms(uint32_t ms) {
    Delay_us(ms * 1000);
}
