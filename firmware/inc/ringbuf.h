#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdint.h>
#include <stdbool.h>
#include "protocol.h"

#define CACHE_CAPACITY 64

typedef struct {
    record_t items[CACHE_CAPACITY];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} record_cache_t;

void cache_init(record_cache_t *c);
bool cache_push(record_cache_t *c, const record_t *rec);
bool cache_pop(record_cache_t *c, record_t *rec);
bool cache_peek(const record_cache_t *c, uint8_t index, record_t *rec);
uint8_t cache_count(const record_cache_t *c);
void cache_clear(record_cache_t *c);

#endif
