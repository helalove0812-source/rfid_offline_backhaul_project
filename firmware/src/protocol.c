#include "protocol.h"

static void put_u16_be(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)(v & 0xFF);
}

static uint16_t get_u16_be(const uint8_t *p) {
    return ((uint16_t)p[0] << 8) | p[1];
}

static void put_u32_be(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)(v & 0xFF);
}

static uint32_t get_u32_be(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) |
           ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |
           p[3];
}

uint16_t crc16_ccitt(const uint8_t *data, uint16_t len) {
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < len; i++) {
        crc ^= ((uint16_t)data[i]) << 8;
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x8000) {
                crc = (uint16_t)((crc << 1) ^ 0x1021);
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

void protocol_encode_record(const record_t *rec, uint8_t out[FRAME_SIZE]) {
    out[0] = FRAME_MAGIC_H;
    out[1] = FRAME_MAGIC_L;
    out[2] = FRAME_VER;
    out[3] = rec->dev_id;
    put_u16_be(&out[4], rec->rec_id);
    out[6] = rec->event;
    put_u16_be(&out[7], (uint16_t)rec->value);
    put_u32_be(&out[9], rec->ts);
    out[13] = rec->flags;

    uint16_t crc = crc16_ccitt(out, 14);
    put_u16_be(&out[14], crc);
}

bool protocol_decode_record(const uint8_t in[FRAME_SIZE], record_t *rec) {
    if (in[0] != FRAME_MAGIC_H || in[1] != FRAME_MAGIC_L) return false;
    if (in[2] != FRAME_VER) return false;

    uint16_t got_crc = get_u16_be(&in[14]);
    uint16_t calc_crc = crc16_ccitt(in, 14);
    if (got_crc != calc_crc) return false;

    rec->dev_id = in[3];
    rec->rec_id = get_u16_be(&in[4]);
    rec->event  = in[6];
    rec->value  = (int16_t)get_u16_be(&in[7]);
    rec->ts     = get_u32_be(&in[9]);
    rec->flags  = in[13];
    return true;
}
