# 基于多链路通信的弱网设备巡检与离线补传系统

本项目面向地下室、仓库、机房、实验室角落等弱网场景。系统优先使用 WiFi 实时上传设备状态；WiFi 不可用时切换 NB-IoT；两条链路都失败时，MCU 缓存关键事件，并在巡检人员刷 RFID 巡检卡时将离线记录写入卡片。巡检卡带回有网网关后，网关读取卡内记录并补传到服务器。

## 目录

- `docs/方案.md`：图文并茂的项目方案、流程图、协议设计、演示脚本。
- `firmware/inc`、`firmware/src`：MCU 侧参考代码，适合移植到 GD32F103/STM32F103 工程。
- `server/app.py`：PC/服务器端 Flask 接收程序。
- `tools/qr_manifest.py`：生成巡检任务二维码文本。
- `tests/test_protocol.py`：协议帧 CRC 的 Python 自测。

## 快速运行服务器

```bash
cd server
pip install -r requirements.txt
python app.py
```

浏览器打开：`http://127.0.0.1:5000`

MCU 或调试工具向下面接口 POST JSON：

```bash
curl -X POST http://127.0.0.1:5000/api/records \
  -H "Content-Type: application/json" \
  -d '{"dev_id":3,"rec_id":1024,"event":2,"value":275,"ts":1830,"source":"wifi","crc_ok":true}'
```

## MCU 移植说明

代码采用“业务逻辑 + 硬件适配层”分离方式：

- `protocol.c`：协议帧编码/解码，基本无需改。
- `ringbuf.c`：离线缓存，基本无需改。
- `main.c`：系统状态机和上传策略，可按需求改。
- `uart_port.c`：串口发送/接收适配，需要根据 Keil/GD32/STM32 工程填入具体 UART 驱动。
- `rfid_port.c`：RFID 块读写适配，需要按实验箱 RFID 模块的串口命令手册改命令帧。
- `link_wifi_esp8266.c`：ESP8266 AT 指令上传示例。
- `link_nbiot_quectel.c`：移远 NB-IoT MQTT 上传示例骨架。

先调通 `protocol` 和 `ringbuf`，再接 WiFi，最后接 RFID 写卡。
