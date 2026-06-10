#include "ringbuf.h"

void cache_init(record_cache_t *c) {
    c->head = 0;
    c->tail = 0;
    c->count = 0;
}

bool cache_push(record_cache_t *c, const record_t *rec) {
    if (c->count >= CACHE_CAPACITY) return false;
    c->items[c->tail] = *rec;
    c->tail = (uint8_t)((c->tail + 1) % CACHE_CAPACITY);
    c->count++;
    return true;
}

bool cache_pop(record_cache_t *c, record_t *rec) {
    if (c->count == 0) return false;
    *rec = c->items[c->head];
    c->head = (uint8_t)((c->head + 1) % CACHE_CAPACITY);
    c->count--;
    return true;
}

bool cache_peek(const record_cache_t *c, uint8_t index, record_t *rec) {
    if (index >= c->count) return false;
    uint8_t pos = (uint8_t)((c->head + index) % CACHE_CAPACITY);
    *rec = c->items[pos];
    return true;
}

uint8_t cache_count(const record_cache_t *c) {
    return c->count;
}

void cache_clear(record_cache_t *c) {
    c->head = 0;
    c->tail = 0;
    c->count = 0;
}
