
#include <stdint.h>

typedef struct
{
    uint32_t    chip_address;
    uint8_t     register_address;
    uint8_t     flat_data[500];
    uint16_t    data_length;
} i2c_info_t;


void i2c_init(void);
void i2c_deinit(void);
void i2c_write(unsigned char addr, uint8_t reg_addr, uint8_t *tx_data, uint16_t length);
void i2c_read(unsigned char addr, unsigned char reg_addr, unsigned char *rx_data, uint16_t length);