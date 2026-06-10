#include "rfid_port.h"
#include "uart_port.h"
#include <string.h>

/*
 * RFID 适配层说明：
 * 实验箱 RFID 模块支持串口通信和读写数据，但不同厂商的串口命令帧不一样。
 * 你需要根据实验箱配套手册，把 rfid_write_block/rfid_read_block 中的 TODO 命令替换为真实命令。
 *
 * 本文件保留完整业务接口：
 * - rfid_write_records：把 N 条 16B 记录写到 RFID 卡连续块
 * - rfid_read_records：从 RFID 卡连续块读出并做 CRC 校验
 */

static bool rfid_write_block(uint8_t block, const uint8_t data[16]) {
    (void)block;
    (void)data;

    /*
     * TODO 示例：
     * uint8_t cmd[] = {0xAA, 0x55, 0x10, block, 16, ...data..., checksum};
     * uart_write(UART_RFID, cmd, sizeof(cmd));
     * 等待 ACK。
     */
    return true;
}

static bool rfid_read_block(uint8_t block, uint8_t data[16]) {
    (void)block;
    memset(data, 0, 16);

    /*
     * TODO 示例：
     * uint8_t cmd[] = {0xAA, 0x55, 0x11, block, checksum};
     * uart_write(UART_RFID, cmd, sizeof(cmd));
     * uart_read(UART_RFID, resp, sizeof(resp), 200);
     * 从响应中拷贝 16B 到 data。
     */
    return false;
}

bool rfid_init(void) {
    // TODO: 如果 RFID 模块需要串口初始化命令，在这里发送。
    return true;
}

bool rfid_card_present(void) {
    /*
     * TODO: 调用寻卡命令。
     * 调试阶段可以通过按钮或串口命令模拟 true。
     */
    return false;
}

bool rfid_write_records(const record_t *records, uint8_t count) {
    if (count > RFID_MAX_RECORDS_PER_CARD) return false;

    uint8_t meta[16] = {0};
    meta[0] = 0xA5;
    meta[1] = 0x5A;
    meta[2] = count;
    if (!rfid_write_block(4, meta)) return false;  // 假设从块 4 开始写，避开控制块

    for (uint8_t i = 0; i < count; i++) {
        uint8_t frame[FRAME_SIZE];
        protocol_encode_record(&records[i], frame);
        if (!rfid_write_block((uint8_t)(5 + i), frame)) {
            return false;
        }
    }
    return true;
}

bool rfid_read_records(record_t *records, uint8_t max_count, uint8_t *out_count) {
    uint8_t meta[16];
    if (!rfid_read_block(4, meta)) return false;
    if (meta[0] != 0xA5 || meta[1] != 0x5A) return false;

    uint8_t count = meta[2];
    if (count > max_count) count = max_count;
    if (count > RFID_MAX_RECORDS_PER_CARD) count = RFID_MAX_RECORDS_PER_CARD;

    for (uint8_t i = 0; i < count; i++) {
        uint8_t frame[FRAME_SIZE];
        if (!rfid_read_block((uint8_t)(5 + i), frame)) return false;
        if (!protocol_decode_record(frame, &records[i])) return false;
    }

    *out_count = count;
    return true;
}
