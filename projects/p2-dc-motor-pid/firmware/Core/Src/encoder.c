#include "encoder.h"
#include "config.h"

static TIM_HandleTypeDef htim2;

void Encoder_Init(void) {
    __HAL_RCC_TIM2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* PA0 = TIM2_CH1, PA1 = TIM2_CH2 (正交编码器输入) */
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin       = GPIO_PIN_0 | GPIO_PIN_1;
    gpio.Mode      = GPIO_MODE_AF_PP;
    gpio.Pull      = GPIO_PULLUP;
    gpio.Speed     = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* TIM2 编码器模式: 4 倍频 (TI1 + TI2 双沿) */
    htim2.Instance               = TIM2;
    htim2.Init.Prescaler         = 0;
    htim2.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim2.Init.Period            = 0xFFFF;       /* 16-bit 自增 */
    htim2.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;

    TIM_EncoderInterfaceConfig(&htim2,
        TIM_ENCODERMODE_TI12,     /* 4 倍频 */
        TIM_ICPOLARITY_RISING,
        TIM_ICPOLARITY_RISING);

    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
}

int32_t Encoder_GetCount(void) {
    return (int32_t)__HAL_TIM_GET_COUNTER(&htim2);
}

float Encoder_GetRPM(void) {
    static int32_t prev_count  = 0;
    static uint32_t prev_tick  = 0;

    int32_t curr_count = Encoder_GetCount();
    uint32_t curr_tick = HAL_GetTick();

    float dt = (curr_tick - prev_tick) / 1000.0f; /* 秒 */
    if (dt < 0.01f) return 0.0f;                  /* 时间太短跳过 */

    int32_t delta = curr_count - prev_count;
    /* 处理 16-bit 计数器溢回 */
    if (delta > 32768)  delta -= 65536;
    if (delta < -32768) delta += 65536;

    prev_count = curr_count;
    prev_tick  = curr_tick;

    /* RPM = (脉冲差/时间) * 60 / (编码器线数 * 4倍频 * 减速比) */
    float pulses_per_sec = delta / dt;
    float rpm = pulses_per_sec * 60.0f / (ENCODER_PPR * 4.0f * GEAR_RATIO);
    return rpm;
}
