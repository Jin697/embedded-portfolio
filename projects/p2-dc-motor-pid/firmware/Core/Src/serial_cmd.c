#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "config.h"

extern PID_Controller g_pid;

/* ── 简易串口命令行（通过 USART1 交互调试） ── */

static char g_cmd_buf[64];
static uint8_t g_cmd_idx = 0;

static void Cmd_Setpoint(const char *arg) {
    g_pid.setpoint = atof(arg);
    printf("[SET] 目标转速 = %.1f RPM\r\n", g_pid.setpoint);
}

static void Cmd_Tune(const char *kp_str, const char *ki_str, const char *kd_str) {
    float Kp = atof(kp_str);
    float Ki = atof(ki_str);
    float Kd = atof(kd_str);
    PID_SetTunings(&g_pid, Kp, Ki, Kd);
    printf("[TUNE] Kp=%.3f Ki=%.3f Kd=%.3f\r\n", g_pid.Kp, g_pid.Ki, g_pid.Kd);
}

static void Cmd_Status(void) {
    printf("[STATUS] Target=%.1f RPM  Output=%.3f  Kp=%.3f Ki=%.3f Kd=%.3f\r\n",
           g_pid.setpoint, g_pid.output, g_pid.Kp, g_pid.Ki, g_pid.Kd);
}

void SerialCmd_ProcessChar(char ch) {
    if (ch == '\r' || ch == '\n') {
        g_cmd_buf[g_cmd_idx] = '\0';
        g_cmd_idx = 0;

        if (strlen(g_cmd_buf) == 0) return;
        printf("> %s\r\n", g_cmd_buf);

        char *cmd = strtok(g_cmd_buf, " ");
        if (cmd == NULL) return;

        if (strcmp(cmd, "set") == 0) {
            Cmd_Setpoint(strtok(NULL, " "));
        } else if (strcmp(cmd, "tune") == 0) {
            Cmd_Tune(strtok(NULL, " "), strtok(NULL, " "), strtok(NULL, " "));
        } else if (strcmp(cmd, "status") == 0) {
            Cmd_Status();
        } else if (strcmp(cmd, "stop") == 0) {
            g_pid.setpoint = 0;
            printf("[CMD] 电机停止\r\n");
        } else if (strcmp(cmd, "help") == 0) {
            printf("  set <RPM>     设置目标转速\r\n");
            printf("  tune <Kp Ki Kd> 调整 PID 参数\r\n");
            printf("  status        查看状态\r\n");
            printf("  stop          停止电机\r\n");
        } else {
            printf("[ERR] 未知命令: %s\r\n", cmd);
        }
    } else {
        if (g_cmd_idx < sizeof(g_cmd_buf) - 1) {
            g_cmd_buf[g_cmd_idx++] = ch;
        }
    }
}
