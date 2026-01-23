
#if !defined(UART_H)
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_deinit(void);
void uart_write(unsigned char *data, uint16_t length);
void uart_read(unsigned char *rx_data, uint16_t length);
void uart_write_then_read(unsigned char *tx_data, uint16_t tx_length, unsigned char *rx_data, uint16_t rx_length);

#endif
