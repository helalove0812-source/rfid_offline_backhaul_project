#ifndef LINK_NBIOT_QUECTEL_H
#define LINK_NBIOT_QUECTEL_H

#include <stdint.h>
#include <stdbool.h>
#include "protocol.h"

bool nbiot_init(void);
bool nbiot_upload_record_mqtt(const char *broker, uint16_t port, const char *topic, const record_t *rec);

#endif
