#ifndef __CONFIG_H
#define __CONFIG_H

/* ── 节点角色：'A'=发送者 'B'=接收者 ──── */
#define NODE_ROLE 'A'

/* ── CAN 波特率 1Mbps @APB1=42MHz ──── */
#define CAN_PRESCALER  7
#define CAN_BS1        3   /* tBS1 = 4 TQ */
#define CAN_BS2        2   /* tBS2 = 3 TQ */
#define CAN_SJW        1

/* ── CAN 帧 ID 分配 ───────────────── */
#define CAN_ID_TEMP    0x201  /* 温度数据帧 */
#define CAN_ID_HUM     0x202  /* 湿度数据帧 */
#define CAN_ID_STATUS  0x203  /* 状态心跳帧 */

/* ── 发送周期(ms) ────────────────── */
#define SEND_INTERVAL_MS 1000

/* ── 错误阈值 ────────────────────── */
#define TEC_OFF_THRESHOLD 250  /* 发送错误计数≥250则自动关断 */

/* ── 引脚 ───────────────────────── */
#define CAN_RX_PORT  GPIOB
#define CAN_RX_PIN   8    /* PB8 → CAN1_RX */
#define CAN_TX_PORT  GPIOB
#define CAN_TX_PIN   9    /* PB9 → CAN1_TX */

#endif
