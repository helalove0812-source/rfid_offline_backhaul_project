#ifndef LINK_WIFI_ESP8266_H
#define LINK_WIFI_ESP8266_H

#include <stdint.h>
#include <stdbool.h>
#include "protocol.h"

bool wifi_init_join_ap(const char *ssid, const char *password);
bool wifi_upload_record_http(const char *host, uint16_t port, const record_t *rec, const char *source);

#endif
