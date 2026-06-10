#include "link_wifi_esp8266.h"
#include "uart_port.h"
#include <stdio.h>
#include <string.h>

static bool at_cmd(const char *cmd, const char *expect, uint32_t timeout_ms) {
    char buf[256];
    uart_write_str(UART_WIFI, cmd);
    uart_write_str(UART_WIFI, "\r\n");

    int n = uart_read(UART_WIFI, (uint8_t *)buf, sizeof(buf) - 1, timeout_ms);
    if (n <= 0) return false;
    buf[n] = '\0';
    return strstr(buf, expect) != NULL;
}

bool wifi_init_join_ap(const char *ssid, const char *password) {
    char cmd[128];

    if (!at_cmd("AT", "OK", 1000)) return false;
    if (!at_cmd("AT+CWMODE=1", "OK", 1000)) return false;

    snprintf(cmd, sizeof(cmd), "AT+CWJAP=\"%s\",\"%s\"", ssid, password);
    if (!at_cmd(cmd, "OK", 8000)) return false;

    return true;
}

bool wifi_upload_record_http(const char *host, uint16_t port, const record_t *rec, const char *source) {
    char cmd[128];
    char body[192];
    char req[384];
    char resp[128];

    snprintf(body, sizeof(body),
             "{\"dev_id\":%u,\"rec_id\":%u,\"event\":%u,\"value\":%d,\"ts\":%lu,\"source\":\"%s\",\"crc_ok\":true}",
             rec->dev_id, rec->rec_id, rec->event, rec->value,
             (unsigned long)rec->ts, source);

    snprintf(cmd, sizeof(cmd), "AT+CIPSTART=\"TCP\",\"%s\",%u", host, port);
    if (!at_cmd(cmd, "OK", 5000) && !at_cmd(cmd, "CONNECT", 5000)) {
        return false;
    }

    snprintf(req, sizeof(req),
             "POST /api/records HTTP/1.1\r\n"
             "Host: %s:%u\r\n"
             "Content-Type: application/json\r\n"
             "Connection: close\r\n"
             "Content-Length: %u\r\n"
             "\r\n"
             "%s",
             host, port, (unsigned)strlen(body), body);

    snprintf(cmd, sizeof(cmd), "AT+CIPSEND=%u", (unsigned)strlen(req));
    if (!at_cmd(cmd, ">", 2000)) return false;

    uart_write(UART_WIFI, (const uint8_t *)req, (uint16_t)strlen(req));

    int n = uart_read(UART_WIFI, (uint8_t *)resp, sizeof(resp) - 1, 5000);
    if (n <= 0) return false;
    resp[n] = '\0';

    at_cmd("AT+CIPCLOSE", "OK", 1000);
    return strstr(resp, "200 OK") != NULL || strstr(resp, "\"ok\"") != NULL;
}
