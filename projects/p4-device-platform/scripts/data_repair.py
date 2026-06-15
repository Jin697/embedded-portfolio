#!/usr/bin/env python3
"""
数据修复脚本 — 修复设备状态不一致、孤儿数据清理
用法: python data_repair.py [--dry-run]
"""
import sys, pymysql, os
from datetime import datetime, timedelta

DB_HOST = os.getenv("DB_HOST", "localhost")
DB_USER = os.getenv("DB_USER", "root")
DB_PASS = os.getenv("DB_PASSWORD", "root")
DB_NAME = "iot_device"
DRY_RUN = "--dry-run" in sys.argv

conn = pymysql.connect(host=DB_HOST, user=DB_USER, password=DB_PASS,
                        database=DB_NAME, charset="utf8mb4")
cur = conn.cursor()

def fix_orphan_data():
    """删除无对应设备的孤立数据"""
    cur.execute("""
        DELETE dd FROM t_device_data dd
        LEFT JOIN t_device d ON dd.device_id = d.id
        WHERE d.id IS NULL
    """)
    affected = cur.rowcount
    if DRY_RUN:
        print(f"[DRY-RUN] Would delete {affected} orphan data records")
    else:
        conn.commit()
        print(f"[OK] Deleted {affected} orphan data records")

def fix_offline_timeout():
    """将超时离线设备标记为 FAULT"""
    cur.execute("""
        UPDATE t_device SET status = 'FAULT'
        WHERE status = 'OFFLINE'
        AND update_time < %s
    """, (datetime.now() - timedelta(days=7),))
    affected = cur.rowcount
    if DRY_RUN:
        print(f"[DRY-RUN] Would mark {affected} devices as FAULT")
    else:
        conn.commit()
        print(f"[OK] Marked {affected} devices as FAULT")

def fix_duplicate_device_ids():
    """检查重复的设备编号"""
    cur.execute("""
        SELECT device_id, COUNT(*) as cnt FROM t_device
        WHERE deleted = 0 GROUP BY device_id HAVING cnt > 1
    """)
    dups = cur.fetchall()
    if dups:
        print(f"[WARN] Found {len(dups)} duplicate device_id(s):")
        for row in dups:
            print(f"  {row[0]}: {row[1]} occurrences")
    else:
        print("[OK] No duplicate device_id found")

print("=== 数据修复脚本 ===")
if DRY_RUN:
    print("⚠️  DRY RUN 模式 — 不会实际修改数据")
fix_orphan_data()
fix_offline_timeout()
fix_duplicate_device_ids()
conn.close()
print("=== 修复完成 ===")
