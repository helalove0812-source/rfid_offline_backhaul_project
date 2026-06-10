from __future__ import annotations

import json
import sys
from datetime import datetime

def make_manifest(task_id: str, dev_id: int, card_id: str) -> str:
    payload = {
        "type": "patrol_task",
        "task_id": task_id,
        "dev_id": dev_id,
        "card_id": card_id,
        "created_at": datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
    }
    return json.dumps(payload, ensure_ascii=False, separators=(",", ":"))

if __name__ == "__main__":
    task_id = sys.argv[1] if len(sys.argv) > 1 else "TASK-001"
    dev_id = int(sys.argv[2]) if len(sys.argv) > 2 else 3
    card_id = sys.argv[3] if len(sys.argv) > 3 else "CARD-A"
    print(make_manifest(task_id, dev_id, card_id))
