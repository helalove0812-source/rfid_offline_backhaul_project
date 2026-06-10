#ifndef UART_PORT_H
#define UART_PORT_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    UART_WIFI = 0,
    UART_NBIOT,
    UART_RFID,
    UART_SCAN,
    UART_DEBUG
} uart_id_t;

void uart_port_init(void);
bool uart_write(uart_id_t id, const uint8_t *data, uint16_t len);
int  uart_read(uart_id_t id, uint8_t *buf, uint16_t max_len, uint32_t timeout_ms);
bool uart_write_str(uart_id_t id, const char *s);

void delay_ms(uint32_t ms);
uint32_t millis(void);

#endif
