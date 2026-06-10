from __future__ import annotations

import sqlite3
from datetime import datetime
from pathlib import Path
from flask import Flask, request, jsonify, render_template_string

APP_DIR = Path(__file__).resolve().parent
DB_PATH = APP_DIR / "records.db"

app = Flask(__name__)

HTML = """
<!doctype html>
<html lang="zh-CN">
<head>
  <meta charset="utf-8">
  <title>弱网设备巡检与离线补传系统</title>
  <meta http-equiv="refresh" content="5">
  <style>
    body { font-family: Arial, "Microsoft YaHei", sans-serif; margin: 24px; background: #f6f7f9; }
    h1 { margin-bottom: 4px; }
    .card { background: white; padding: 16px 20px; border-radius: 12px; box-shadow: 0 2px 10px #0001; margin-bottom: 16px; }
    .metric { display: inline-block; margin-right: 24px; font-size: 18px; }
    table { width: 100%; border-collapse: collapse; background: white; }
    th, td { border-bottom: 1px solid #ddd; padding: 10px 8px; text-align: left; }
    th { background: #eef1f5; }
    .wifi { color: #11883a; font-weight: bold; }
    .nbiot { color: #0b62c4; font-weight: bold; }
    .rfid_backhaul { color: #c46b00; font-weight: bold; }
    .bad { color: #b00020; font-weight: bold; }
  </style>
</head>
<body>
  <h1>弱网设备巡检与离线补传系统</h1>
  <p>刷新周期：5 秒。source=wifi 表示实时上传，source=nbiot 表示备用链路，source=rfid_backhaul 表示巡检卡补传。</p>

  <div class="card">
    <span class="metric">总记录：{{ total }}</span>
    <span class="metric">WiFi：{{ wifi }}</span>
    <span class="metric">NB-IoT：{{ nbiot }}</span>
    <span class="metric">RFID补传：{{ rfid }}</span>
  </div>

  <table>
    <thead>
      <tr>
        <th>接收时间</th>
        <th>设备ID</th>
        <th>记录ID</th>
        <th>事件</th>
        <th>数值</th>
        <th>设备时间</th>
        <th>来源</th>
        <th>CRC</th>
      </tr>
    </thead>
    <tbody>
      {% for r in rows %}
      <tr>
        <td>{{ r["received_at"] }}</td>
        <td>{{ r["dev_id"] }}</td>
        <td>{{ r["rec_id"] }}</td>
        <td>{{ r["event"] }}</td>
        <td>{{ r["value"] }}</td>
        <td>{{ r["ts"] }}</td>
        <td class="{{ r["source"] }}">{{ r["source"] }}</td>
        <td class="{{ '' if r["crc_ok"] else 'bad' }}">{{ "OK" if r["crc_ok"] else "BAD" }}</td>
      </tr>
      {% endfor %}
    </tbody>
  </table>
</body>
</html>
"""

def db() -> sqlite3.Connection:
    con = sqlite3.connect(DB_PATH)
    con.row_factory = sqlite3.Row
    return con

def init_db() -> None:
    with db() as con:
        con.execute(
            """
            CREATE TABLE IF NOT EXISTS records (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                received_at TEXT NOT NULL,
                dev_id INTEGER NOT NULL,
                rec_id INTEGER NOT NULL,
                event INTEGER NOT NULL,
                value INTEGER NOT NULL,
                ts INTEGER NOT NULL,
                source TEXT NOT NULL,
                crc_ok INTEGER NOT NULL,
                UNIQUE(dev_id, rec_id, source)
            )
            """
        )

@app.post("/api/records")
def api_records():
    data = request.get_json(force=True, silent=False)

    required = ["dev_id", "rec_id", "event", "value", "ts", "source"]
    missing = [k for k in required if k not in data]
    if missing:
        return jsonify({"ok": False, "error": f"missing fields: {missing}"}), 400

    row = {
        "received_at": datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
        "dev_id": int(data["dev_id"]),
        "rec_id": int(data["rec_id"]),
        "event": int(data["event"]),
        "value": int(data["value"]),
        "ts": int(data["ts"]),
        "source": str(data["source"]),
        "crc_ok": 1 if bool(data.get("crc_ok", True)) else 0,
    }

    with db() as con:
        con.execute(
            """
            INSERT OR IGNORE INTO records
            (received_at, dev_id, rec_id, event, value, ts, source, crc_ok)
            VALUES (:received_at, :dev_id, :rec_id, :event, :value, :ts, :source, :crc_ok)
            """,
            row,
        )

    return jsonify({"ok": True})

@app.get("/")
def index():
    with db() as con:
        rows = con.execute(
            "SELECT * FROM records ORDER BY id DESC LIMIT 100"
        ).fetchall()
        total = con.execute("SELECT COUNT(*) FROM records").fetchone()[0]
        wifi = con.execute("SELECT COUNT(*) FROM records WHERE source='wifi'").fetchone()[0]
        nbiot = con.execute("SELECT COUNT(*) FROM records WHERE source='nbiot'").fetchone()[0]
        rfid = con.execute("SELECT COUNT(*) FROM records WHERE source='rfid_backhaul'").fetchone()[0]

    return render_template_string(
        HTML,
        rows=rows,
        total=total,
        wifi=wifi,
        nbiot=nbiot,
        rfid=rfid,
    )

if __name__ == "__main__":
    init_db()
    app.run(host="0.0.0.0", port=5000, debug=True)
