
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include "i2c.h"
#include <sys/ioctl.h>
#include <linux/i2c-dev.h> // For I2C_RDWR and i2c_msg
#include <linux/i2c.h>     // For struct i2c_rdwr_ioctl_data


char *g_i2c_instance = "/dev/i2c-1";
int g_fd_i2c = 0;


i2c_info_t g_i2c_info;

void i2c_init(void)
{
    g_fd_i2c = open(g_i2c_instance, O_RDWR);
    if (g_fd_i2c < 0)
    {
        while (1);
    }
}


void i2c_deinit(void)
{
    close(g_fd_i2c);
}

// --- Writing to an I2C device ---
unsigned char write_buffer[100] = {0x01, 0x0F}; // Register address, data to write


void i2c_write(unsigned char addr, unsigned char reg_addr, unsigned char *tx_data, uint16_t length)
{

    if (ioctl(g_fd_i2c, I2C_SLAVE, addr) < 0) 
    {
        i2c_init();
    }
    write_buffer[0] = reg_addr;

    memcpy(write_buffer+1, tx_data, length);

    struct i2c_msg write_msg = {
        .addr = addr,
        .flags = 0, // Write operation
        .len = length + 1,
        .buf = write_buffer,
    };

    struct i2c_rdwr_ioctl_data write_packets = {
        .msgs = &write_msg,
        .nmsgs = 1,
    };

    if (ioctl(g_fd_i2c, I2C_RDWR, &write_packets) < 0) 
    {
        close(g_fd_i2c);
    }
}



// --- Reading from an I2C device ---
unsigned char read_reg_address = 0x01; // Register to read from
unsigned char read_value;
unsigned char read_reg_addr;

void i2c_read(unsigned char addr, unsigned char reg_addr, unsigned char *rx_data, uint16_t length)
{
    struct i2c_msg msgs[2];

    read_reg_addr = reg_addr;
    // Message 1: Write the register address to read from
    msgs[0].addr = addr;
    msgs[0].flags = 0; // Write
    msgs[0].len = 1;
    msgs[0].buf = &read_reg_addr;

    // Message 2: Read data from the device
    msgs[1].addr = addr;
    msgs[1].flags = I2C_M_RD; // Read operation
    msgs[1].len = length;
    msgs[1].buf = rx_data;

    struct i2c_rdwr_ioctl_data read_packets = 
    {
        .msgs = msgs,
        .nmsgs = 2,
    };

    if (ioctl(g_fd_i2c, I2C_RDWR, &read_packets) < 0)
    {
        // perror("Failed to read from the i2c device");
        close(g_fd_i2c);
        // exit(1);
    }

    // printf("Successfully read 0x%02X 0x%02X from register\n", rx_data[0], rx_data[1]);
}
