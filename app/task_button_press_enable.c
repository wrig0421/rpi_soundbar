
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
#include "task_notify.h"
#include <pthread.h>

#include "task_button_press_enable.h"

extern TaskHandle_t g_adafruit_soundboard_task_handle;

void task_button_press_enable(void *argument)
{
    bool b_button_press_enable_new_cycle = true;
    uint8_t button_press_enable_count_detected_in_period = 0;
    TickType_t  button_press_current_time_ticks = 0;
    TickType_t  button_press_previous_time_ticks = 0;

    gpio_input_set_falling_edge_event(RPI5_SPORT_WKUP2);
    while (1)
    {
        if (gpio_falling_edge_event_detected(RPI5_SPORT_WKUP2))
        {
            // button press detected, increment count
            button_press_enable_count_detected_in_period++;
            if (b_button_press_enable_new_cycle)
            {
                b_button_press_enable_new_cycle = false;
                // reset both current and previous times with 
                // current tick count
                button_press_current_time_ticks = xTaskGetTickCount();
                button_press_previous_time_ticks = button_press_current_time_ticks;
            }
            else
            {
                // not a new cycle... set previous to current and update the current time
                button_press_previous_time_ticks = button_press_current_time_ticks;
                button_press_current_time_ticks = xTaskGetTickCount();
            }
            printf("Enable button press! Button count in period = %d\n", button_press_enable_count_detected_in_period);
        }
        // only set the b_button_press_enable_new_cycle IFF first iteration or following a completed cycle.
        // The check below gates body to occur only if a button has been pressed.
        if ((!b_button_press_enable_new_cycle) && \
            (xTaskGetTickCount() > (button_press_current_time_ticks + pdMS_TO_TICKS(2000))))
        {
            // reset the new cycle flag below!
            b_button_press_enable_new_cycle = true;
            // notify the adafruit soundboard task.  This task will control sound and light!
            xTaskNotify(g_adafruit_soundboard_task_handle, TASK_NOTIFY_SOUNDBOARD_ON | ((task_notify_e)(1 << (button_press_enable_count_detected_in_period - 1))), eSetBits);
            // reset the button press.  This press will set the sound that will be played. 
            button_press_enable_count_detected_in_period = 0;
        }
        // iterate every 100 ms to keep this responsive!
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
