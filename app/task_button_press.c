
#define _POSIX_C_SOURCE 200809L
#include <signal.h>

#include <stdio.h>
#include <linux/i2c-dev.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#include "FreeRTOS.h"
#include "task.h"
#include <gpiod.h>
#include <unistd.h>
#include <stdint.h>
#include "gpio.h"
#include "i2c.h"
#include "pcal6416a.h"
// #include "signal-defs.h"
#include <pthread.h>

#include "task_button_press.h"

uint8_t g_successful_button_detect_count = 0;
uint16_t g_loop_iteration = 0;
void task_button_press(void *argument)
{
    // sigset_t set;
    // sigemptyset(&set);
    // sigfillset(&set);
    // pthread_sigmask(SIG_BLOCK, &set, NULL);
    gpio_chip_access();
    gpio_chip_access_close();
    gpio_chip_access();
    gpio_line_init();

    gpio_input_set_falling_edge_event(RPI5_SPORT_WKUP2);
    // gpio_clear_all_latched_events(RPI5_SPORT_WKUP2);
    while (1)
    {
        if (gpio_falling_edge_event_detected(RPI5_SPORT_WKUP2))
        {
            g_successful_button_detect_count++;
            printf("Falling edge detected! Iteration count = %d\n" , g_successful_button_detect_count);
        }
        vTaskDelay(pdMS_TO_TICKS(100)); // blocking not actually working so poll.  Event still latched.    
        g_loop_iteration++;
    }
}
