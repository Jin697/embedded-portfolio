#!/usr/bin/env python3
"""
STM32 温湿度监测 — Python 上位机
功能：
  1. 监听 MQTT Broker，实时接收传感器数据
  2. 生成 CSV 数据记录文件
  3. 温度/湿度趋势折线图可视化
  4. 阈值超限告警（音频+终端）

依赖安装：
  pip install paho-mqtt matplotlib

Author: Reson Jin
Date:   2025-10
"""

import os
import csv
import json
import time
import threading
import queue
from datetime import datetime

import paho.mqtt.client as mqtt
import matplotlib.pyplot as plt
import matplotlib.dates as mdates

# ═══════════════════════════════════════════════════════
# 配置
# ═══════════════════════════════════════════════════════
BROKER       = "broker.emqx.io"
PORT         = 1883
TOPIC_TEMP   = "sensor/temperature"
TOPIC_HUM    = "sensor/humidity"
SAMPLE_WINDOW = 100  # 图表窗口内的数据点数

ALARM_TEMP_HIGH = 35.0
ALARM_HUM_LOW   = 30.0

CSV_FILENAME = f"dht22_data_{datetime.now():%Y%m%d_%H%M%S}.csv"
OUTPUT_DIR   = os.path.join(os.path.dirname(__file__), "output")
os.makedirs(OUTPUT_DIR, exist_ok=True)
CSV_PATH = os.path.join(OUTPUT_DIR, CSV_FILENAME)

# ═══════════════════════════════════════════════════════
# 数据结构
# ═══════════════════════════════════════════════════════
data_q = queue.Queue()  # 线程安全队列，主线程消费

class SensorRecord:
    __slots__ = ('timestamp', 'temperature', 'humidity')
    def __init__(self, t: float, h: float):
        self.timestamp   = datetime.now()
        self.temperature = t
        self.humidity    = h

# ═══════════════════════════════════════════════════════
# MQTT 回调
# ═══════════════════════════════════════════════════════
def on_connect(client, userdata, flags, rc):
    print(f"[MQTT] 已连接 (rc={rc})")
    client.subscribe(TOPIC_TEMP, qos=0)
    client.subscribe(TOPIC_HUM, qos=0)
    print(f"[MQTT] 订阅: {TOPIC_TEMP}, {TOPIC_HUM}")

def on_message(client, userdata, msg):
    try:
        payload = json.loads(msg.payload.decode())
        temp = float(payload.get("temp", 0))
        hum  = float(payload.get("hum", 0))
        record = SensorRecord(temp, hum)
        data_q.put(record)
    except (json.JSONDecodeError, ValueError, KeyError) as e:
        print(f"[WARN] 解析失败: {e}")

# ═══════════════════════════════════════════════════════
# CSV 写入
# ═══════════════════════════════════════════════════════
class CsvWriter:
    def __init__(self, path):
        self.file = open(path, "w", newline="", encoding="utf-8")
        self.writer = csv.writer(self.file)
        self.writer.writerow(["timestamp", "temperature_C", "humidity_pct"])
        self.file.flush()

    def write(self, record: SensorRecord):
        self.writer.writerow([
            record.timestamp.isoformat(timespec="seconds"),
            f"{record.temperature:.1f}",
            f"{record.humidity:.1f}"
        ])
        self.file.flush()

    def close(self):
        self.file.close()

# ═══════════════════════════════════════════════════════
# 实时图表 (使用 interactive mode)
# ═══════════════════════════════════════════════════════
class LiveChart:
    def __init__(self):
        plt.ion()
        self.fig, (self.ax1, self.ax2) = plt.subplots(
            2, 1, figsize=(10, 7), sharex=True
        )
        self.fig.suptitle("STM32 DHT22 温湿度实时监测", fontsize=14)

        self.ax1.set_ylabel("温度 (°C)", color="tab:red")
        self.ax1.tick_params(axis="y", labelcolor="tab:red")
        self.ax1.grid(True, alpha=0.3)
        self.ax1.axhline(y=ALARM_TEMP_HIGH, color="red",
                          linestyle="--", alpha=0.5, label="高温阈值")
        self.ax1.legend(loc="upper left")

        self.ax2.set_ylabel("湿度 (%RH)", color="tab:blue")
        self.ax2.set_xlabel("时间")
        self.ax2.tick_params(axis="y", labelcolor="tab:blue")
        self.ax2.grid(True, alpha=0.3)
        self.ax2.axhline(y=ALARM_HUM_LOW, color="blue",
                          linestyle="--", alpha=0.5, label="低湿阈值")
        self.ax2.legend(loc="upper left")

        self.ax2.xaxis.set_major_formatter(mdates.DateFormatter("%H:%M"))

        self.times, self.temps, self.hums = [], [], []

    def update(self, record: SensorRecord):
        self.times.append(record.timestamp)
        self.temps.append(record.temperature)
        self.hums.append(record.humidity)

        # 滑动窗口
        if len(self.times) > SAMPLE_WINDOW:
            self.times = self.times[-SAMPLE_WINDOW:]
            self.temps = self.temps[-SAMPLE_WINDOW:]
            self.hums = self.hums[-SAMPLE_WINDOW:]

        self.ax1.clear()
        self.ax2.clear()

        self.ax1.plot(self.times, self.temps, "o-", color="tab:red",
                       markersize=3, linewidth=1.2)
        self.ax1.set_ylabel("温度 (°C)", color="tab:red")
        self.ax1.tick_params(axis="y", labelcolor="tab:red")
        self.ax1.grid(True, alpha=0.3)
        self.ax1.axhline(y=ALARM_TEMP_HIGH, color="red",
                          linestyle="--", alpha=0.5)

        self.ax2.plot(self.times, self.hums, "o-", color="tab:blue",
                       markersize=3, linewidth=1.2)
        self.ax2.set_ylabel("湿度 (%RH)", color="tab:blue")
        self.ax2.set_xlabel("时间")
        self.ax2.tick_params(axis="y", labelcolor="tab:blue")
        self.ax2.grid(True, alpha=0.3)
        self.ax2.axhline(y=ALARM_HUM_LOW, color="blue",
                          linestyle="--", alpha=0.5)

        self.ax2.xaxis.set_major_formatter(mdates.DateFormatter("%H:%M"))
        self.fig.autofmt_xdate()
        self.fig.canvas.draw()
        self.fig.canvas.flush_events()

    def close(self):
        plt.ioff()
        plt.close(self.fig)

# ═══════════════════════════════════════════════════════
# 终端告警
# ═══════════════════════════════════════════════════════
def check_alarm(record: SensorRecord):
    """终端打印告警 + 系统蜂鸣（macOS）"""
    if record.temperature > ALARM_TEMP_HIGH:
        print(f"\a[ALARM] 高温! {record.temperature:.1f}°C > {ALARM_TEMP_HIGH}°C")
        os.system("afplay /System/Library/Sounds/Ping.aiff 2>/dev/null &")

    if record.humidity < ALARM_HUM_LOW:
        print(f"\a[ALARM] 低湿! {record.humidity:.1f}% < {ALARM_HUM_LOW}%")
        os.system("afplay /System/Library/Sounds/Ping.aiff 2>/dev/null &")

# ═══════════════════════════════════════════════════════
# 主程序
# ═══════════════════════════════════════════════════════
def main():
    print("=" * 50)
    print("  STM32 温湿度监测 — Python 上位机")
    print(f"  MQTT Broker: {BROKER}:{PORT}")
    print(f"  CSV 输出:   {CSV_PATH}")
    print("=" * 50)

    # MQTT 客户端
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(BROKER, PORT, keepalive=60)

    # 启动后台线程
    client.loop_start()

    # CSV 写入器
    csv_writer = CsvWriter(CSV_PATH)

    # 实时图表
    chart = LiveChart()

    print("\n[运行中] 等待传感器数据... (Ctrl+C 退出)\n")
    record_count = 0

    try:
        while True:
            try:
                record = data_q.get(timeout=1)
                ts = record.timestamp.strftime("%H:%M:%S")
                print(f"[{ts}] T={record.temperature:.1f}°C  "
                      f"H={record.humidity:.1f}%")
                csv_writer.write(record)
                chart.update(record)
                check_alarm(record)
                record_count += 1
            except queue.Empty:
                continue
    except KeyboardInterrupt:
        print(f"\n[停止] 共记录 {record_count} 条数据")
    finally:
        client.loop_stop()
        client.disconnect()
        csv_writer.close()
        chart.close()
        print(f"[CSV] 已保存至: {CSV_PATH}")

if __name__ == "__main__":
    main()
