#include "display_port.h"
#include "uart_port.h"
#include <stdio.h>

void display_init(void) {
    // TODO: 按显示屏协议初始化。若显示屏走串口，可在这里发送初始化命令。
}

void display_show_status(ui_status_t status, uint8_t cache_count) {
    char line[64];
    snprintf(line, sizeof(line), "STATUS=%u CACHE=%u\r\n", (unsigned)status, cache_count);
    uart_write_str(UART_DEBUG, line);

    /*
     * TODO: 替换成实验箱显示屏命令：
     * 例如发送文本到指定区域、更新按钮状态等。
     */
}

void display_show_text(const char *line1, const char *line2) {
    uart_write_str(UART_DEBUG, line1);
    uart_write_str(UART_DEBUG, "\r\n");
    uart_write_str(UART_DEBUG, line2);
    uart_write_str(UART_DEBUG, "\r\n");
}

void fpga_show_code(uint16_t code) {
    /*
     * 如果 FPGA 通过 GPIO 接收状态码，可在这里输出并行/串行数据。
     * 简化方案：MCU 通过若干 IO 输出低 8 位状态码，FPGA 数码管显示。
     */
    char line[32];
    snprintf(line, sizeof(line), "FPGA_CODE=%u\r\n", (unsigned)code);
    uart_write_str(UART_DEBUG, line);
}

void fpga_show_count(uint8_t count) {
    char line[32];
    snprintf(line, sizeof(line), "FPGA_COUNT=%u\r\n", (unsigned)count);
    uart_write_str(UART_DEBUG, line);
}
