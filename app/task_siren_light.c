#include <stdlib.h> // Required for system()
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include "projdefs.h"
#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "task.h"
#include "gpio.h"
#include "task_notify.h"
#include "task_siren_light.h"
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>

extern char **environ;
static pid_t matrix_pid = -1;
pid_t pid;

static void task_siren_light_start_disp_gif(void)
{
    // uint8_t max_retry_cnt = 0;  
    // int rc = -1;
    // char *argv[] = {
    //         "/home/spud/venvs/blinka_venv/bin/python3.11",
    //         // /home/spud/rpi5-sport//examples
    //         "/home/spud/rpi5-sport/adafruit_blinka_led_driver/examples/srw_scratch.py",
    //         NULL
    // };
    FILE *f = fopen("/home/spud/rpi5-sport/json/rpi_soundbar_json.tmp", "w");
    if (!f) while(1);
    fprintf(f, "{ \"goal_scored\": true, \"ts\":%ld }\n", time(NULL));
    fclose(f);
    rename("/home/spud/rpi5-sport/json/rpi_soundbar_json.tmp", "/home/spud/rpi5-sport/json/rpi_soundbar_json.json");
    // do
    // {
    //     rc = posix_spawn(&matrix_pid, argv[0], NULL, NULL, argv, environ);
    // } while ((rc != 0) && (max_retry_cnt++ < 5));
    
    // return (rc == 0) ? 0 : -1;
}


static void task_siren_light_stop_disp_gif(void)
{
    FILE *f = fopen("/home/spud/rpi5-sport/json/rpi_soundbar_json.tmp", "w");
    if (!f) while(1);
    fprintf(f, "{ \"goal_scored\": false, \"ts\":%ld }\n", time(NULL));
    fclose(f);
    rename("/home/spud/rpi5-sport/json/rpi_soundbar_json.tmp", "/home/spud/rpi5-sport/json/rpi_soundbar_json.json");
    // if (matrix_pid <= 0)
    // {
    //     return 0;
    // }

    // kill(matrix_pid, SIGTERM);

    // waitpid(matrix_pid, NULL, 0);
    // matrix_pid = -1;
    // return 0;
}


void task_siren_light(void *argument)
{
    // int return_status = system("python3 sample.py"); 
    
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
            task_siren_light_start_disp_gif();
        }
        else if (notification_value & TASK_NOTIFY_SIREN_OFF)
        {
            // gpio_output_low(RPI5_SPORT_ADAFRUIT_PWR_EN);
            gpio_output_low(RPI5_SPORT_LIGHT_CTRL);
            task_siren_light_stop_disp_gif();
        }
    }
}
