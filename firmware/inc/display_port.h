#ifndef DISPLAY_PORT_H
#define DISPLAY_PORT_H

#include <stdint.h>

typedef enum {
    UI_IDLE = 0,
    UI_WIFI_OK = 1,
    UI_NBIOT_OK = 2,
    UI_CACHED = 3,
    UI_RFID_WRITTEN = 4,
    UI_BACKHAUL_OK = 5,
    UI_WIFI_FAIL = 101,
    UI_NBIOT_FAIL = 102,
    UI_RFID_FAIL = 201,
    UI_CRC_FAIL = 202
} ui_status_t;

void display_init(void);
void display_show_status(ui_status_t status, uint8_t cache_count);
void display_show_text(const char *line1, const char *line2);

void fpga_show_code(uint16_t code);
void fpga_show_count(uint8_t count);

#endif
