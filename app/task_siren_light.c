
#include "projdefs.h"
#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "task.h"
#include "gpio.h"
#include "task_notify.h"
#include "task_siren_light.h"

void task_siren_light(void *argument)
{
    uint32_t notification_value = 0;
    while (1)
    {
        do
        {
            xTaskNotifyWait(0, UINT32_MAX, &notification_value, portMAX_DELAY);
        } while (!(notification_value));
        
        if (notification_value & TASK_NOTIFY_SIREN_ON)
        {
            // gpio_output_high(RPI5_SPORT_ADAFRUIT_PWR_EN);
            gpio_output_high(RPI5_SPORT_LIGHT_CTRL);
        }
        else if (notification_value & TASK_NOTIFY_SIREN_OFF)
        {
            // gpio_output_low(RPI5_SPORT_ADAFRUIT_PWR_EN);
            gpio_output_low(RPI5_SPORT_LIGHT_CTRL);
        }
    }
}


