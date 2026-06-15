#ifndef __CAN_H
#define __CAN_H

#include <stdint.h>

/* ── CAN 帧结构 ─────────────────── */
typedef struct {
    uint32_t id;          /* 标准帧 11-bit 或扩展帧 29-bit */
    uint8_t  ide;         /* 0=标准帧, 1=扩展帧 */
    uint8_t  rtr;         /* 0=数据帧, 1=远程帧 */
    uint8_t  dlc;         /* 数据长度 0-8 */
    uint8_t  data[8];
} can_frame_t;

/* ── CAN 状态 ───────────────────── */
typedef struct {
    uint8_t  tec;         /* Transmit Error Counter */
    uint8_t  rec;         /* Receive Error Counter */
    uint8_t  bus_off;     /* 1=总线关闭 */
    uint8_t  last_error;  /* 最后错误码 */
} can_status_t;

/* ── API ────────────────────────── */
void  can_init(uint16_t prescaler, uint8_t bs1, uint8_t bs2, uint8_t sjw);
void  can_set_filter(uint32_t filter_id, uint32_t mask);
int   can_send(const can_frame_t *frame);
int   can_recv(can_frame_t *frame, uint32_t timeout_ms);
void  can_get_status(can_status_t *status);
void  can_irq_handler(void);

#endif
