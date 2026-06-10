#ifndef RFID_PORT_H
#define RFID_PORT_H

#include <stdint.h>
#include <stdbool.h>
#include "protocol.h"

#define RFID_MAX_RECORDS_PER_CARD 8

bool rfid_init(void);
bool rfid_card_present(void);
bool rfid_write_records(const record_t *records, uint8_t count);
bool rfid_read_records(record_t *records, uint8_t max_count, uint8_t *out_count);

#endif
