
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <termios.h>
#include "i2c.h"
#include <sys/ioctl.h>
#include <linux/i2c-dev.h> // For I2C_RDWR and i2c_msg
#include <linux/i2c.h>     // For struct i2c_rdwr_ioctl_data

#include "uart.h"


char *g_uart_instance = "/dev/serial0";
int g_fd_uart = 0;


void uart_init(void)
{
    g_fd_uart = open(g_uart_instance, O_RDWR | O_NOCTTY | O_SYNC);
    if (g_fd_uart < 0)
    {
        while (1);
    }
    struct termios tty;
    memset(&tty, 0, sizeof tty );

    if (tcgetattr(g_fd_uart, &tty) != 0)
    {
        while (1);
    }

    cfsettospeed(&tty, 9600);
    cfsetispeed(&tty, 9600);

    tty.c_cflag =  (tty.c_cflag & ~CSIZE) | CS8;
    tty.c_iflag &= ~IGNBRK;
    tty.c_lflag = 0;
    tty.c_oflag = 0;
    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 0;
    tty.c_iflag &- ~(IXON | IXOFF | IXANY);
    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~(PARENB | PARODD);
    tty.c_cflag &= ~CSTOPB;
    // tty.c_cflag &= ~CRTSCTS;

    if (tcsetattr(g_fd_uart, TCSANOW, &tty) != 0)
    {
        while (1);
    }
}


void uart_deinit(void)
{
    close(g_fd_uart);
}


void uart_write(unsigned char *data, uint16_t length)
{
    ssize_t bytes_written = write(g_fd_uart, data, length);
    if (bytes_written < 0)
    {
        while (1);
    }
}


void uart_read(unsigned char *rx_data, uint16_t length)
{
    ssize_t num_bytes_read = read(g_fd_uart, rx_data, length);
    if (num_bytes_read < 0)
    {
        while (1);
    }
}


void uart_write_then_read(unsigned char *tx_data, uint16_t tx_length, unsigned char *rx_data, uint16_t rx_length)
{
    uart_write(tx_data, tx_length);
    uart_read(rx_data, rx_length);
}

