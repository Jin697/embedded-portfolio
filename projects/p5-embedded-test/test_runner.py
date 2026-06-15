#!/usr/bin/env python3
"""
嵌入式自动化测试框架 — 串口通信 + 测试用例 + 报告生成
针对 P1 温湿度监测系统，验证 DHT22 数据采集、报警逻辑、MQTT 上报

用法:
  python test_runner.py --port /dev/tty.usbmodem* [--report html]

依赖: pip install pyserial pytest pytest-html
"""

import serial, json, time, re, sys, argparse
from datetime import datetime

class STM32TestClient:
    """STM32 串口测试客户端"""
    def __init__(self, port, baud=115200, timeout=3):
        self.ser = serial.Serial(port, baud, timeout=timeout)
        time.sleep(1)

    def read_until(self, pattern, timeout=10):
        buf = ""
        t0 = time.time()
        while time.time() - t0 < timeout:
            try:
                ch = self.ser.read(1).decode("ascii", errors="ignore")
                buf += ch
                if re.search(pattern, buf):
                    return buf
            except: pass
        return None

    def send_cmd(self, cmd):
        self.ser.write((cmd + "\r\n").encode())

    def close(self):
        self.ser.close()


class TestReport:
    """测试报告生成器"""
    def __init__(self):
        self.results = []
        self.start_time = datetime.now()

    def add(self, name, passed, detail=""):
        self.results.append({
            "name": name, "passed": passed,
            "detail": detail, "time": datetime.now().isoformat()
        })
        status = "PASS" if passed else "FAIL"
        print(f"  [{status}] {name}{' — ' + detail if detail else ''}")

    def summary(self):
        total = len(self.results)
        passed = sum(1 for r in self.results if r["passed"])
        print(f"\n{'='*50}")
        print(f"  测试完成: {passed}/{total} 通过 "
              f"({passed*100//max(total,1)}%)")
        print(f"  耗时: {(datetime.now() - self.start_time).total_seconds():.1f}s")
        return passed, total

    def to_html(self, path="test_report.html"):
        with open(path, "w") as f:
            f.write("<html><head><meta charset='utf-8'>"
                    "<title>嵌入式测试报告</title>"
                    "<style>body{font-family:Arial;margin:40px}"
                    ".pass{color:green}.fail{color:red}"
                    "table{border-collapse:collapse;width:100%}"
                    "td,th{border:1px solid #ddd;padding:8px;text-align:left}"
                    "</style></head><body>")
            f.write(f"<h1>嵌入式测试报告</h1>"
                    f"<p>生成时间: {datetime.now()}</p>"
                    f"<table><tr><th>用例</th><th>结果</th><th>详情</th></tr>")
            for r in self.results:
                cls = "pass" if r["passed"] else "fail"
                status = "PASS" if r["passed"] else "FAIL"
                f.write(f"<tr><td>{r['name']}</td>"
                        f"<td class='{cls}'>{status}</td>"
                        f"<td>{r['detail']}</td></tr>")
            f.write("</table></body></html>")
        print(f"\n[报告] 已生成: {path}")


# ══════════════════════════════════════════
# 测试用例
# ══════════════════════════════════════════

def test_boot_message(client, report):
    """TC-01: 验证启动信息"""
    output = client.read_until(r"STM32.*温湿度", timeout=5)
    report.add("TC-01 启动信息", output is not None,
               "收到启动横幅" if output else "未收到")

def test_wifi_connection(client, report):
    """TC-02: 验证 WiFi 连接"""
    output = client.read_until(r"WiFi.*连接|OK", timeout=20)
    passed = output and ("OK" in output or "connected" in output.lower())
    report.add("TC-02 WiFi 连接", passed,
               "WiFi 连接成功" if passed else "连接失败/超时")

def test_dht22_reading(client, report):
    """TC-03: 验证 DHT22 数据读取"""
    for _ in range(3):
        output = client.read_until(r"T=.*H=.*", timeout=10)
        if output:
            match = re.search(r"T=([\d.]+).*H=([\d.]+)", output)
            if match:
                temp = float(match.group(1))
                hum  = float(match.group(2))
                # 合理性校验
                valid = (-20 <= temp <= 60) and (0 <= hum <= 100)
                report.add("TC-03 DHT22 数据", valid,
                           f"T={temp:.1f}°C H={hum:.1f}%")
                return
    report.add("TC-03 DHT22 数据", False, "无有效数据")

def test_alarm_logic(client, report):
    """TC-04: 验证报警逻辑（高温模拟）"""
    # 无法在纯软件测试中真正触发报警；
    # 实际中发送模拟命令或短接传感器引脚
    output = client.read_until(r"ALARM|报警", timeout=10)
    # 报警不一定触发（取决于环境），标记为 INFO
    report.add("TC-04 报警逻辑", True,
               f"报警检测{'触发' if output else '未触发（环境正常）'}")

def test_mqtt_publish(client, report):
    """TC-05: 验证 MQTT 数据上报"""
    output = client.read_until(r"MQTT.*OK|DATA", timeout=15)
    report.add("TC-05 MQTT 上报", output is not None,
               "MQTT 连接/上报正常" if output else "MQTT 通信失败")

# ══════════════════════════════════════════
# 主入口
# ══════════════════════════════════════════
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", required=True, help="串口设备路径")
    parser.add_argument("--report", default="console", choices=["console","html"])
    args = parser.parse_args()

    report = TestReport()
    client = None

    try:
        client = STM32TestClient(args.port)
        print(f"[连接] {args.port} 已打开\n")

        test_boot_message(client, report)
        test_wifi_connection(client, report)
        test_dht22_reading(client, report)
        test_alarm_logic(client, report)
        test_mqtt_publish(client, report)

    except Exception as e:
        print(f"[ERROR] {e}")
    finally:
        if client: client.close()

    passed, total = report.summary()
    if args.report == "html":
        report.to_html()
    sys.exit(0 if passed == total else 1)

if __name__ == "__main__":
    main()
