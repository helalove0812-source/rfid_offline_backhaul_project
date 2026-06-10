#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>
#include <stdbool.h>

#define FRAME_MAGIC_H 0xD7
#define FRAME_MAGIC_L 0x4E
#define FRAME_VER     0x01
#define FRAME_SIZE    16

typedef enum {
    EVENT_NORMAL       = 0x01,
    EVENT_TEMP_ALARM   = 0x02,
    EVENT_HUMI_ALARM   = 0x03,
    EVENT_DOOR_ALARM   = 0x04,
    EVENT_PATROL       = 0x05,
    EVENT_LINK_FAILURE = 0x06
} event_type_t;

typedef struct {
    uint8_t  dev_id;
    uint16_t rec_id;
    uint8_t  event;
    int16_t  value;
    uint32_t ts;
    uint8_t  flags;
} record_t;

uint16_t crc16_ccitt(const uint8_t *data, uint16_t len);
void protocol_encode_record(const record_t *rec, uint8_t out[FRAME_SIZE]);
bool protocol_decode_record(const uint8_t in[FRAME_SIZE], record_t *rec);

#endif
