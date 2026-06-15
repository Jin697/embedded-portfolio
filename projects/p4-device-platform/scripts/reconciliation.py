#!/usr/bin/env python3
"""
对账辅助脚本 — 检查设备注册数据与上报数据的一致性
用法: python reconciliation.py [YYYY-MM-DD]
"""
import sys, pymysql, os
from datetime import datetime

DATE = sys.argv[1] if len(sys.argv) > 1 else datetime.now().strftime("%Y-%m-%d")
DB_HOST = os.getenv("DB_HOST", "localhost")
DB_USER = os.getenv("DB_USER", "root")
DB_PASS = os.getenv("DB_PASSWORD", "root")
DB_NAME = "iot_device"

conn = pymysql.connect(host=DB_HOST, user=DB_USER, password=DB_PASS,
                        database=DB_NAME, charset="utf8mb4")
cur = conn.cursor()

print(f"=== 对账报告 — {DATE} ===")

# 1. 设备总数
cur.execute("SELECT COUNT(*) FROM t_device WHERE deleted = 0")
total_devices = cur.fetchone()[0]
print(f"设备总数: {total_devices}")

# 2. 按状态分布
cur.execute("""SELECT status, COUNT(*) FROM t_device
               WHERE deleted = 0 GROUP BY status""")
for row in cur.fetchall():
    print(f"  {row[0]}: {row[1]}")

# 3. 今日数据上报量
cur.execute("""SELECT COUNT(*) FROM t_device_data
               WHERE DATE(create_time) = %s""", (DATE,))
today_data = cur.fetchone()[0]
print(f"今日数据上报: {today_data} 条")

# 4. 今日活跃设备数
cur.execute("""SELECT COUNT(DISTINCT device_id) FROM t_device_data
               WHERE DATE(create_time) = %s""", (DATE,))
active_today = cur.fetchone()[0]
print(f"今日活跃设备: {active_today}/{total_devices} "
      f"({active_today*100//max(total_devices,1)}%)")

# 5. 异常：注册但从未上报数据的设备
cur.execute("""SELECT d.device_id, d.device_name FROM t_device d
               LEFT JOIN t_device_data dd ON d.id = dd.device_id
               WHERE d.deleted = 0 AND dd.id IS NULL
               AND d.create_time < %s""", (DATE + " 00:00:00",))
never_report = cur.fetchall()
if never_report:
    print(f"\n⚠️  注册但从未上报的设备 ({len(never_report)}台):")
    for row in never_report:
        print(f"  {row[0]} — {row[1]}")
else:
    print("\n[OK] 所有设备均有上报记录")

conn.close()
print("=== 对账完成 ===")
