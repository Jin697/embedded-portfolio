#include "can.h"
#include <string.h>

/* 模拟 STM32 CAN 寄存器操作（真实环境替换为 HAL 调用） */
#define CAN_TX_MAILBOX_COUNT 3

static uint8_t g_tec = 0, g_rec = 0, g_bus_off = 0, g_last_err = 0;
static uint32_t g_filter_id = 0, g_filter_mask = 0x7FF;

/* ── CAN 初始化 ──────────────────── */
void can_init(uint16_t prescaler, uint8_t bs1, uint8_t bs2, uint8_t sjw) {
    /* 实际代码: HAL_CAN_Start(&hcan1) + 配置时序 */
    g_tec = 0; g_rec = 0; g_bus_off = 0;
}

/* ── 硬件滤波器配置 ──────────────── */
void can_set_filter(uint32_t filter_id, uint32_t mask) {
    /* 实际代码: CAN_FilterTypeDef + HAL_CAN_ConfigFilter() */
    g_filter_id   = filter_id;
    g_filter_mask = mask;
}

/* ── 发送帧 ──────────────────────── */
int can_send(const can_frame_t *frame) {
    if (g_bus_off) return -1;           /* 总线关闭，不允许发送 */
    if (frame->dlc > 8)   return -2;    /* DLC 不合法 */

    /* 实际代码: HAL_CAN_AddTxMessage(&hcan1, &tx_header, frame->data, &tx_mailbox)
     * 如果 3 个邮箱都满 → 发送失败 → g_tec++ */
    if (g_tec > 200) {                  /* 模拟错误状态 */
        g_tec++;
        if (g_tec >= 250) g_bus_off = 1;
        return -3;
    }
    return 0;                           /* 发送成功 */
}

/* ── 接收帧（带超时） ─────────────── */
int can_recv(can_frame_t *frame, uint32_t timeout_ms) {
    /* 实际代码: HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rx_header, frame->data)
     * 超时则返回 -1 */
    memset(frame, 0, sizeof(can_frame_t));
    return 0;
}

/* ── 获取总线状态 ────────────────── */
void can_get_status(can_status_t *status) {
    status->tec        = g_tec;
    status->rec        = g_rec;
    status->bus_off    = g_bus_off;
    status->last_error = g_last_err;
}

/* ── CAN 中断处理 ────────────────── */
void can_irq_handler(void) {
    /* 实际代码: HAL_CAN_IRQHandler(&hcan1)
     * 处理 TX/RX/Error/Status 中断 */
}
