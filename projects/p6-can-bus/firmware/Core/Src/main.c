#include "can.h"
#include "config.h"
#include <stdio.h>

static void node_a_run(void);  /* 发送者 */
static void node_b_run(void);  /* 接收者 */
static void delay_ms(uint32_t ms);

int main(void) {
    can_init(CAN_PRESCALER, CAN_BS1, CAN_BS2, CAN_SJW);
    can_set_filter(CAN_ID_TEMP, 0x7FF);  /* 默认收 ID=0x201 */

    printf("[CAN] Node %c started, 1Mbps\r\n", NODE_ROLE);

    while (1) {
        if (NODE_ROLE == 'A') node_a_run();
        else                  node_b_run();
    }
    return 0;
}

/* ── Node A: 传感器周期发送 ──────── */
static void node_a_run(void) {
    static uint32_t seq = 0;
    can_frame_t frame;
    can_status_t st;

    /* 温湿度模拟值 */
    int16_t temp = 250 + (seq % 50);   /* 25.0 ~ 29.9°C */
    uint16_t hum = 550 + (seq % 30);   /* 55.0 ~ 57.9% */

    /* 发送温度帧 */
    frame.id  = CAN_ID_TEMP;
    frame.ide = 0; frame.rtr = 0; frame.dlc = 2;
    frame.data[0] = (temp >> 8) & 0xFF;
    frame.data[1] = temp & 0xFF;
    can_send(&frame);

    /* 发送湿度帧 */
    frame.id  = CAN_ID_HUM;
    frame.data[0] = (hum >> 8) & 0xFF;
    frame.data[1] = hum & 0xFF;
    can_send(&frame);

    /* 心跳帧 */
    frame.id  = CAN_ID_STATUS;
    frame.dlc = 1; frame.data[0] = seq & 0xFF;
    can_send(&frame);

    /* TEC 监控 */
    can_get_status(&st);
    if (st.bus_off) {
        printf("[CAN] BUS OFF! TEC=%d\r\n", st.tec);
        /* 实际应进入 Bus-Off 恢复流程 */
    }

    seq++;
    delay_ms(SEND_INTERVAL_MS);
}

/* ── Node B: 网关接收 → UART ─────── */
static void node_b_run(void) {
    can_frame_t frame;

    if (can_recv(&frame, 100) == 0) {
        switch (frame.id) {
        case CAN_ID_TEMP:
            printf("{\"type\":\"temp\",\"val\":%d.%d}\r\n",
                   (frame.data[0]<<8|frame.data[1])/10,
                   (frame.data[0]<<8|frame.data[1])%10);
            break;
        case CAN_ID_HUM:
            printf("{\"type\":\"hum\",\"val\":%d.%d}\r\n",
                   frame.data[0]<<8|frame.data[1]/10,
                   frame.data[0]<<8|frame.data[1]%10);
            break;
        case CAN_ID_STATUS:
            printf("{\"type\":\"heartbeat\",\"seq\":%d}\r\n", frame.data[0]);
            break;
        default:
            printf("{\"type\":\"unknown\",\"id\":\"0x%03X\"}\r\n", (unsigned)frame.id);
        }
    }
}

static void delay_ms(uint32_t ms) {
    /* 实际用 HAL_Delay(ms) 或 DWT 延时 */
    (void)ms;
}
