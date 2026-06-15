#!/usr/bin/env python3
"""
PID 实时调参 & 阶跃响应分析工具
功能：
  1. 通过串口实时接收 STM32 数据流 (DATA,timestamp,target,rpm,output)
  2. 实时绘制：目标转速 vs 实际转速 vs PID 输出
  3. 发送调参命令：set <RPM>, tune <Kp Ki Kd>
  4. 保存阶跃响应数据用于分析

依赖：pip install pyserial matplotlib

Author: Reson Jin
Date:   2026-02
"""

import sys
import time
import threading
import queue
from datetime import datetime

import serial
import matplotlib.pyplot as plt
import matplotlib.dates as mdates
from matplotlib.widgets import TextBox, Button

# ═══════════════════════════════════════════
# 配置
# ═══════════════════════════════════════════
SERIAL_PORT = "/dev/tty.usbmodem*"      # macOS: 替换为实际端口
BAUDRATE    = 115200

# ═══════════════════════════════════════════
# 串口线程
# ═══════════════════════════════════════════
class SerialReader(threading.Thread):
    def __init__(self, port, baud, data_q, cmd_q):
        super().__init__(daemon=True)
        self.port   = port
        self.baud   = baud
        self.data_q = data_q
        self.cmd_q  = cmd_q
        self.running = True

    def run(self):
        try:
            ser = serial.Serial(self.port, self.baud, timeout=0.5)
            print(f"[串口] 已打开 {self.port} @ {self.baud}")
        except Exception as e:
            print(f"[串口] 打开失败: {e}")
            return

        buf = ""
        while self.running:
            # 发送命令
            try:
                cmd = self.cmd_q.get_nowait()
                ser.write((cmd + "\r\n").encode())
                print(f"[发送] {cmd}")
            except queue.Empty:
                pass

            # 接收数据
            try:
                ch = ser.read(1).decode("ascii", errors="ignore")
                if ch == "\n":
                    line = buf.strip()
                    buf = ""
                    if line.startswith("DATA,"):
                        parts = line.split(",")
                        if len(parts) >= 4:
                            self.data_q.put({
                                "time":   int(parts[1]),
                                "target": float(parts[2]),
                                "rpm":    float(parts[3]),
                                "output": float(parts[4]) if len(parts) > 4 else 0
                            })
                    else:
                        print(f"[STM32] {line}")
                else:
                    buf += ch
            except Exception:
                pass

        ser.close()
        print("[串口] 已关闭")

# ═══════════════════════════════════════════
# 实时图表
# ═══════════════════════════════════════════
class LiveTuner:
    def __init__(self, cmd_q):
        self.cmd_q = cmd_q
        plt.ion()
        self.fig = plt.figure(figsize=(12, 8))
        self.fig.suptitle("直流电机 PID 调速 — 实时监控 & 在线调参", fontsize=13)

        # 转速图表
        self.ax_rpm = plt.subplot(3, 1, (1, 2))
        self.ax_rpm.set_ylabel("转速 (RPM)")
        self.ax_rpm.grid(True, alpha=0.3)
        self.line_target, = self.ax_rpm.plot([], [], "g--", linewidth=1.5, label="目标")
        self.line_rpm,    = self.ax_rpm.plot([], [], "b-",  linewidth=1.5, label="实际")
        self.ax_rpm.legend(loc="upper right")

        # PID 输出图表
        self.ax_out = plt.subplot(3, 1, 3)
        self.ax_out.set_ylabel("PID 输出 (占空比)")
        self.ax_out.set_xlabel("时间 (s)")
        self.ax_out.grid(True, alpha=0.3)
        self.line_out, = self.ax_out.plot([], [], "r-", linewidth=1.5)

        # 参数输入面板
        self._add_controls()

        self.times, self.targets, self.rpms, self.outputs = [], [], [], []
        self.t0 = time.time()

    def _add_controls(self):
        ax_setpoint = self.fig.add_axes([0.15, 0.01, 0.1, 0.04])
        self.tb_setpoint = TextBox(ax_setpoint, "目标 RPM: ", initial="100")
        self.tb_setpoint.on_submit(self._on_setpoint)

        ax_kp = self.fig.add_axes([0.30, 0.01, 0.08, 0.04])
        self.tb_kp = TextBox(ax_kp, "Kp: ", initial="2.5")
        ax_ki = self.fig.add_axes([0.42, 0.01, 0.08, 0.04])
        self.tb_ki = TextBox(ax_ki, "Ki: ", initial="0.8")
        ax_kd = self.fig.add_axes([0.54, 0.01, 0.08, 0.04])
        self.tb_kd = TextBox(ax_kd, "Kd: ", initial="0.1")

        ax_tune = self.fig.add_axes([0.66, 0.01, 0.06, 0.04])
        self.btn_tune = Button(ax_tune, "调参")
        self.btn_tune.on_clicked(self._on_tune)

        ax_stop = self.fig.add_axes([0.75, 0.01, 0.06, 0.04])
        self.btn_stop = Button(ax_stop, "停止")
        self.btn_stop.on_clicked(self._on_stop)

        ax_step = self.fig.add_axes([0.84, 0.01, 0.06, 0.04])
        self.btn_step = Button(ax_step, "阶跃")
        self.btn_step.on_clicked(self._on_step)

    def _on_setpoint(self, text):
        self.cmd_q.put(f"set {text}")
    def _on_tune(self, event):
        kp = self.tb_kp.text; ki = self.tb_ki.text; kd = self.tb_kd.text
        self.cmd_q.put(f"tune {kp} {ki} {kd}")
    def _on_stop(self, event):
        self.cmd_q.put("stop")
    def _on_step(self, event):
        """阶跃响应测试: 先设为 0，1 秒后跳到目标值"""
        target = self.tb_setpoint.text
        self.cmd_q.put("set 0")
        time.sleep(1.0)
        self.cmd_q.put(f"set {target}")

    def update(self, data):
        t = data["time"] / 1000.0  # ms → s
        self.times.append(t)
        self.targets.append(data["target"])
        self.rpms.append(data["rpm"])
        self.outputs.append(data["output"])

        N = 300  # 显示窗口
        if len(self.times) > N:
            self.times   = self.times[-N:]
            self.targets = self.targets[-N:]
            self.rpms    = self.rpms[-N:]
            self.outputs = self.outputs[-N:]

        self.line_target.set_data(self.times, self.targets)
        self.line_rpm.set_data(self.times, self.rpms)
        self.line_out.set_data(self.times, self.outputs)

        self.ax_rpm.relim(); self.ax_rpm.autoscale_view()
        self.ax_out.relim(); self.ax_out.autoscale_view()
        self.fig.canvas.draw_idle()

# ═══════════════════════════════════════════
# 主程序
# ═══════════════════════════════════════════
def main():
    if len(sys.argv) < 2:
        print("用法: python pid_tuner.py <串口设备>")
        print("示例: python pid_tuner.py /dev/tty.usbmodem12341")
        sys.exit(1)

    port = sys.argv[1]
    data_q = queue.Queue()
    cmd_q  = queue.Queue()

    reader = SerialReader(port, BAUDRATE, data_q, cmd_q)
    reader.start()

    tuner = LiveTuner(cmd_q)
    print("[PID Tuner] 运行中... 关闭图表窗口退出")

    while plt.fignum_exists(tuner.fig.number):
        try:
            data = data_q.get(timeout=0.2)
            tuner.update(data)
        except queue.Empty:
            plt.pause(0.05)

    reader.running = False
    reader.join(timeout=2)
    print("[PID Tuner] 退出")

if __name__ == "__main__":
    main()
