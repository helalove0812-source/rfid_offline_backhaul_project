#include "uart_port.h"
#include <string.h>

/*
 * 这里是硬件适配层。
 * 移植到 GD32F103/STM32F103 时，把下面函数替换为你的 UART 驱动：
 * - GD32 标准库：usart_data_transmit/usart_data_receive
 * - STM32 HAL：HAL_UART_Transmit/HAL_UART_Receive
 */

void uart_port_init(void) {
    // TODO: 初始化 UART_WIFI / UART_NBIOT / UART_RFID / UART_SCAN / UART_DEBUG
}

bool uart_write(uart_id_t id, const uint8_t *data, uint16_t len) {
    (void)id;
    (void)data;
    (void)len;
    // TODO: 调用具体串口发送函数
    return true;
}

int uart_read(uart_id_t id, uint8_t *buf, uint16_t max_len, uint32_t timeout_ms) {
    (void)id;
    (void)buf;
    (void)max_len;
    (void)timeout_ms;
    // TODO: 阻塞或非阻塞读取串口数据，返回实际读取长度
    return 0;
}

bool uart_write_str(uart_id_t id, const char *s) {
    return uart_write(id, (const uint8_t *)s, (uint16_t)strlen(s));
}

void delay_ms(uint32_t ms) {
    (void)ms;
    // TODO: 替换为 SysTick 或 RTOS delay
}

uint32_t millis(void) {
    // TODO: 返回系统运行毫秒数
    static uint32_t fake = 0;
    fake += 10;
    return fake;
}
