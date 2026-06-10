#include <stdio.h>
#include "app_config.h"
#include "protocol.h"
#include "ringbuf.h"
#include "uart_port.h"
#include "display_port.h"
#include "rfid_port.h"
#include "link_wifi_esp8266.h"
#include "link_nbiot_quectel.h"

static record_cache_t g_cache;
static uint16_t g_next_rec_id = 1;
static bool g_wifi_ready = false;
static bool g_nb_ready = false;

static record_t make_fake_record(void) {
    record_t r;
    r.dev_id = DEVICE_ID;
    r.rec_id = g_next_rec_id++;
    r.event = EVENT_TEMP_ALARM;
    r.value = 275;                  // 27.5℃
    r.ts = millis() / 1000;
    r.flags = 0x00;
    return r;
}

static bool upload_realtime(const record_t *rec) {
    if (g_wifi_ready) {
        if (wifi_upload_record_http(SERVER_HOST, SERVER_PORT, rec, "wifi")) {
            display_show_status(UI_WIFI_OK, cache_count(&g_cache));
            fpga_show_code(UI_WIFI_OK);
            return true;
        }
        display_show_status(UI_WIFI_FAIL, cache_count(&g_cache));
        fpga_show_code(UI_WIFI_FAIL);
    }

    if (g_nb_ready) {
        if (nbiot_upload_record_mqtt(NB_BROKER, NB_BROKER_PORT, NB_TOPIC, rec)) {
            display_show_status(UI_NBIOT_OK, cache_count(&g_cache));
            fpga_show_code(UI_NBIOT_OK);
            return true;
        }
        display_show_status(UI_NBIOT_FAIL, cache_count(&g_cache));
        fpga_show_code(UI_NBIOT_FAIL);
    }

    return false;
}

static void cache_record(const record_t *rec) {
    record_t offline = *rec;
    offline.flags |= 0x01; // bit0 = offline cached

    if (cache_push(&g_cache, &offline)) {
        display_show_status(UI_CACHED, cache_count(&g_cache));
        fpga_show_count(cache_count(&g_cache));
    } else {
        display_show_text("CACHE FULL", "drop newest record");
        fpga_show_code(999);
    }
}

static void try_write_cache_to_rfid_card(void) {
    if (cache_count(&g_cache) == 0) return;
    if (!rfid_card_present()) return;

    record_t batch[RFID_MAX_RECORDS_PER_CARD];
    uint8_t n = cache_count(&g_cache);
    if (n > RFID_MAX_RECORDS_PER_CARD) n = RFID_MAX_RECORDS_PER_CARD;

    for (uint8_t i = 0; i < n; i++) {
        cache_peek(&g_cache, i, &batch[i]);
    }

    if (rfid_write_records(batch, n)) {
        record_t dummy;
        for (uint8_t i = 0; i < n; i++) {
            cache_pop(&g_cache, &dummy);
        }
        display_show_status(UI_RFID_WRITTEN, cache_count(&g_cache));
        fpga_show_code(UI_RFID_WRITTEN);
        fpga_show_count(cache_count(&g_cache));
    } else {
        display_show_status(UI_RFID_FAIL, cache_count(&g_cache));
        fpga_show_code(UI_RFID_FAIL);
    }
}

static void gateway_read_card_and_backhaul(void) {
    /*
     * 如果本工程烧在网关端，开启此函数。
     * 设备端与网关端可以使用同一套协议，区别在 main loop 调用不同逻辑。
     */
    record_t records[RFID_MAX_RECORDS_PER_CARD];
    uint8_t count = 0;

    if (!rfid_card_present()) return;
    if (!rfid_read_records(records, RFID_MAX_RECORDS_PER_CARD, &count)) {
        display_show_status(UI_CRC_FAIL, 0);
        fpga_show_code(UI_CRC_FAIL);
        return;
    }

    uint8_t ok = 0;
    for (uint8_t i = 0; i < count; i++) {
        if (wifi_upload_record_http(SERVER_HOST, SERVER_PORT, &records[i], "rfid_backhaul")) {
            ok++;
        }
    }

    if (ok == count) {
        display_show_status(UI_BACKHAUL_OK, 0);
        fpga_show_code(UI_BACKHAUL_OK);
    } else {
        display_show_text("BACKHAUL PARTIAL", "some records failed");
        fpga_show_code(150);
    }
}

int main(void) {
    uart_port_init();
    display_init();
    rfid_init();
    cache_init(&g_cache);

    display_show_text("Weak Network IoT", "booting...");

    g_wifi_ready = wifi_init_join_ap(WIFI_SSID, WIFI_PASSWORD);
    g_nb_ready = nbiot_init();

    uint32_t last_sample = 0;

    while (1) {
        uint32_t now = millis();

        // 设备端逻辑：定时产生记录并上传；失败则缓存。
        if (now - last_sample >= SAMPLE_PERIOD_MS) {
            last_sample = now;

            record_t rec = make_fake_record();
            if (!upload_realtime(&rec)) {
                cache_record(&rec);
            }
        }

        // 设备端逻辑：巡检卡靠近时，把缓存记录写入 RFID 卡。
        try_write_cache_to_rfid_card();

        // 网关端逻辑：若本设备作为网关，取消下面注释。
        // gateway_read_card_and_backhaul();

        delay_ms(50);
    }
}
