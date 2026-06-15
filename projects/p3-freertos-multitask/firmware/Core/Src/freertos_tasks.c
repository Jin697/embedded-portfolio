/**
 * @file    freertos_tasks.c
 * @brief   FreeRTOS 多任务实现 — 4 并发任务 + 队列 + 信号量 + 软件定时器
 */

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "timers.h"
#include "freertos_tasks.h"
#include <stdio.h>

/* ── 数据结构 ─────────────────────────────── */
typedef struct {
    float temperature;
    float humidity;
    uint32_t sample_id;
} SensorData_t;

/* ── 全局内核对象 ─────────────────────────── */
static QueueHandle_t xSensorQueue    = NULL;   /* 传感器采集 → 数据处理 */
static QueueHandle_t xDisplayQueue   = NULL;   /* 数据处理   → 显示刷新   */
static SemaphoreHandle_t xI2CMutex  = NULL;   /* 保护 I2C 总线（OLED 共享） */
static TimerHandle_t  xSampleTimer  = NULL;   /* 周期性采样触发 */

/* ── 任务句柄 ──────────────────────────────── */
static TaskHandle_t hSensorTask  = NULL;
static TaskHandle_t hProcessTask = NULL;
static TaskHandle_t hDisplayTask = NULL;
static TaskHandle_t hLogTask     = NULL;

/* ── 软件定时器回调：周期性触发采样 ────────── */
static void vSampleTimerCallback(TimerHandle_t pxTimer) {
    /* 给传感器采集任务发通知 */
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(hSensorTask, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/* ═══════════════════════════════════════════════
 * Task 1: 传感器采集（优先级 3 — 最高）
 *   响应定时器通知，读取 DHT22，通过队列发送
 * ═══════════════════════════════════════════════ */
static void vSensorTask(void *pvParameters) {
    static uint32_t sample_id = 0;

    for (;;) {
        /* 等待定时器通知 */
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        SensorData_t data;
        /* DHT22_Read() 为简化的占位调用 — 实际项目使用 P1 的驱动 */
        data.temperature = 25.0f + (sample_id % 10) * 0.5f;  /* 模拟数据 */
        data.humidity    = 55.0f + (sample_id % 5)  * 1.0f;
        data.sample_id   = ++sample_id;

        /* 发送到处理任务队列（非阻塞，队列满则丢弃旧数据） */
        if (xQueueSend(xSensorQueue, &data, 0) != pdPASS) {
            /* 队列满 — 丢弃最旧数据，重新发送 */
            SensorData_t discard;
            xQueueReceive(xSensorQueue, &discard, 0);
            xQueueSend(xSensorQueue, &data, 0);
        }
    }
}

/* ═══════════════════════════════════════════════
 * Task 2: 数据处理（优先级 2）
 *   从传感器队列取数据 → 滑动均值滤波 → 报警判断 → 发送到显示队列
 * ═══════════════════════════════════════════════ */
#define FILTER_WINDOW 5
static float g_temp_history[FILTER_WINDOW] = {0};
static float g_hum_history[FILTER_WINDOW]  = {0};
static uint8_t g_filter_idx = 0;

static void vProcessTask(void *pvParameters) {
    SensorData_t raw;

    for (;;) {
        /* 阻塞等待数据（最多等 1 秒，防止死等） */
        if (xQueueReceive(xSensorQueue, &raw, pdMS_TO_TICKS(1000)) == pdPASS) {

            /* ─ 滑动均值滤波 ─ */
            g_temp_history[g_filter_idx] = raw.temperature;
            g_hum_history[g_filter_idx]  = raw.humidity;
            g_filter_idx = (g_filter_idx + 1) % FILTER_WINDOW;

            float temp_sum = 0, hum_sum = 0;
            for (int i = 0; i < FILTER_WINDOW; i++) {
                temp_sum += g_temp_history[i];
                hum_sum  += g_hum_history[i];
            }
            SensorData_t filtered = raw;
            filtered.temperature = temp_sum / FILTER_WINDOW;
            filtered.humidity    = hum_sum  / FILTER_WINDOW;

            /* ─ 报警判断 ─ */
            if (filtered.temperature > 35.0f || filtered.humidity < 30.0f) {
                /* 高优先级日志：直接串口输出，不等待日志任务 */
                printf("[ALARM] T=%.1f H=%.1f\n",
                       filtered.temperature, filtered.humidity);
            }

            /* 发送到显示队列 */
            xQueueSend(xDisplayQueue, &filtered, pdMS_TO_TICKS(100));
        }
    }
}

/* ═══════════════════════════════════════════════
 * Task 3: OLED 显示（优先级 2）
 *   从显示队列取数据 → 获取 I2C 信号量 → 更新 OLED → 释放信号量
 * ═══════════════════════════════════════════════ */
static void vDisplayTask(void *pvParameters) {
    SensorData_t display;

    for (;;) {
        if (xQueueReceive(xDisplayQueue, &display, pdMS_TO_TICKS(500)) == pdPASS) {

            /* 获取 I2C 总线互斥锁（最多等 50ms） */
            if (xSemaphoreTake(xI2CMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
                /* OLED_Show() 为简化的占位调用 — 实际项目使用 I2C OLED 驱动 */
                printf("[OLED] T=%.1fC H=%.1f%% | Sample #%lu\n",
                       display.temperature, display.humidity, display.sample_id);

                xSemaphoreGive(xI2CMutex);
            }
        }

        /* 喂看门狗（如果启用独立看门狗 IWDG） */
        // HAL_IWDG_Refresh(&hiwdg);
    }
}

/* ═══════════════════════════════════════════════
 * Task 4: 日志输出（优先级 1 — 最低）
 *   汇总系统状态，通过串口定时输出
 * ═══════════════════════════════════════════════ */
static void vLogTask(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        /* 精确周期性延迟（5 秒） */
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(5000));

        /* 获取任务统计信息 */
        char buf[256];
        vTaskGetRunTimeStats(buf);  /* 需要 configGENERATE_RUN_TIME_STATS=1 */

        UBaseType_t uxFreeHeap = xPortGetFreeHeapSize();
        UBaseType_t uxQueueMsgs = uxQueueMessagesWaiting(xSensorQueue);

        printf("[SYS] FreeHeap=%lu  SensorQueue=%lu/%u\n",
               uxFreeHeap, uxQueueMsgs, (unsigned)10);
        printf("[SYS] Stack HWM: S=%u P=%u D=%u L=%u\n",
               (unsigned)uxTaskGetStackHighWaterMark(hSensorTask),
               (unsigned)uxTaskGetStackHighWaterMark(hProcessTask),
               (unsigned)uxTaskGetStackHighWaterMark(hDisplayTask),
               (unsigned)uxTaskGetStackHighWaterMark(hLogTask));
    }
}

/* ═══════════════════════════════════════════════
 * 初始化 FreeRTOS 内核对象 + 创建任务
 * ═══════════════════════════════════════════════ */
void FreeRTOS_Init(void) {
    /* ─ 创建队列 (深度 10) ─ */
    xSensorQueue  = xQueueCreate(10, sizeof(SensorData_t));
    xDisplayQueue = xQueueCreate(5,  sizeof(SensorData_t));

    /* ─ 创建互斥信号量 ─ */
    xI2CMutex = xSemaphoreCreateMutex();

    /* ─ 创建任务 ─
       栈大小根据实际需求调整，以下为参考值 */
    xTaskCreate(vSensorTask,  "Sensor",  256, NULL, 3, &hSensorTask);
    xTaskCreate(vProcessTask, "Process", 512, NULL, 2, &hProcessTask);
    xTaskCreate(vDisplayTask, "Display", 384, NULL, 2, &hDisplayTask);
    xTaskCreate(vLogTask,     "Log",     512, NULL, 1, &hLogTask);

    /* ─ 创建软件定时器: 每 2 秒触发一次采样 ─ */
    xSampleTimer = xTimerCreate("SampleTimer",
                                pdMS_TO_TICKS(2000),
                                pdTRUE,          /* 自动重载 */
                                NULL,
                                vSampleTimerCallback);
    xTimerStart(xSampleTimer, 0);

    printf("[FreeRTOS] 4 tasks + 2 queues + 1 mutex + 1 timer initialized\n");
}

void FreeRTOS_StartScheduler(void) {
    vTaskStartScheduler();
    /* 正常情况不会执行到这里 */
    for (;;);
}
