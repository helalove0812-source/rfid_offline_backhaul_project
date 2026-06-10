#include "link_nbiot_quectel.h"
#include "uart_port.h"
#include <stdio.h>
#include <string.h>

/*
 * 移远 NB-IoT 模块常见 MQTT AT 指令示例骨架。
 * 具体型号不同，命令可能是 QMTOPEN/QMTCONN/QMTPUB 或 HTTP 系列命令。
 * 以你的模块手册为准。
 */

static bool nb_at(const char *cmd, const char *expect, uint32_t timeout_ms) {
    char buf[256];
    uart_write_str(UART_NBIOT, cmd);
    uart_write_str(UART_NBIOT, "\r\n");

    int n = uart_read(UART_NBIOT, (uint8_t *)buf, sizeof(buf) - 1, timeout_ms);
    if (n <= 0) return false;
    buf[n] = '\0';
    return strstr(buf, expect) != NULL;
}

bool nbiot_init(void) {
    if (!nb_at("AT", "OK", 1000)) return false;
    nb_at("ATE0", "OK", 1000);
    if (!nb_at("AT+CSQ", "OK", 1000)) return false;
    if (!nb_at("AT+CGATT?", "OK", 2000)) return false;
    return true;
}

bool nbiot_upload_record_mqtt(const char *broker, uint16_t port, const char *topic, const record_t *rec) {
    char cmd[256];
    char payload[192];

    snprintf(payload, sizeof(payload),
             "{\"dev_id\":%u,\"rec_id\":%u,\"event\":%u,\"value\":%d,\"ts\":%lu,\"source\":\"nbiot\"}",
             rec->dev_id, rec->rec_id, rec->event, rec->value, (unsigned long)rec->ts);

    snprintf(cmd, sizeof(cmd), "AT+QMTOPEN=0,\"%s\",%u", broker, port);
    if (!nb_at(cmd, "OK", 10000)) return false;

    if (!nb_at("AT+QMTCONN=0,\"nb_client_001\"", "OK", 10000)) return false;

    snprintf(cmd, sizeof(cmd), "AT+QMTPUB=0,0,0,0,\"%s\"", topic);
    if (!nb_at(cmd, ">", 3000)) return false;

    uart_write_str(UART_NBIOT, payload);
    uint8_t ctrl_z = 0x1A;
    uart_write(UART_NBIOT, &ctrl_z, 1);

    return nb_at("", "OK", 10000);
}
