#include <gpiod.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#include "FreeRTOS.h"
#include "task.h"
#include "gpio.h"
#include <fcntl.h>



const char *gp_rpi5_chip_inst = "gpiochip0";
struct gpiod_chip *gp_rpi5_chip;

struct gpiod_line *gp_rpi5_gpio[NUM_RPI5_GPIO];

gpio_config_t g_gpio_config_rpi5_sport[NUM_RPI5_GPIO] = 
{
    [RPI5_SPORT_BUZZER_OUT] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },
    [RPI5_SPORT_LED_OUT_2] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_SDA] = 
    {   
        .in_out = GPIO_SETTING_PERIPHERAL,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },
    [RPI5_SPORT_SCL] = 
    {   
        .in_out = GPIO_SETTING_PERIPHERAL,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },
    [RPI5_SPORT_PI_MATRIX_OE] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_R1] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_B1] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_WKUP1] = 
    {   
        .in_out = GPIO_SETTING_INPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_EDGE_LOW,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },    
    [RPI5_SPORT_ADAFRUIT_PWR_EN] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_RTC_INTERRUPT] = 
    {   
        .in_out = GPIO_SETTING_INPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_EDGE_LOW,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },   
    [RPI5_SPORT_WKUP2] = 
    {   
        .in_out = GPIO_SETTING_INPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_EDGE_LOW,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },    
    [RPI5_SPORT_LIGHT_CTRL] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_R2] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_G1] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_UART_TX] = 
    {   
        .in_out = GPIO_SETTING_PERIPHERAL,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },
    [RPI5_SPORT_PI_UART_RX] = 
    {   
        .in_out = GPIO_SETTING_PERIPHERAL,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },
    [RPI5_SPORT_PI_MATRIX_G2] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_CLK] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PWM0] = 
    {   
        .in_out = GPIO_SETTING_PERIPHERAL,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },
    [RPI5_SPORT_SPEAKER_CTRL] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_D] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_LAT] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_A] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_B2] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_E] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_ADAFRUIT_ACT] = 
    {   
        .in_out = GPIO_SETTING_INPUT,
        .pull = GPIO_PULL_SETTING_PULLUP,
        .interrupt = GPIO_INTERRUPT_EDGE_LOW,
        .lvl = GPIO_OUTPUT_LEVEL_NO_SETTING,
    },    
    [RPI5_SPORT_PI_MATRIX_B] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    },
    [RPI5_SPORT_PI_MATRIX_C] = 
    {   
        .in_out = GPIO_SETTING_OUTPUT,
        .pull = GPIO_PULL_SETTING_NO_PULL,
        .interrupt = GPIO_INTERRUPT_NO_SETTING,
        .lvl = GPIO_OUTPUT_LEVEL_LOW,
    }
};


gpio_output_level_setting_e g_gpio_current_output_state[NUM_RPI5_GPIO];

bool g_gpio_chip_initialized = false;
void gpio_chip_access(void)
{
    // first try to close to ensre it's not been left open!
    // gpiod_chip_close(gp_rpi5_chip);
    if (!g_gpio_chip_initialized)
    {
        gp_rpi5_chip = gpiod_chip_open_by_name(gp_rpi5_chip_inst);
        if (!gp_rpi5_chip)
        {
            g_gpio_chip_initialized = false;
        }
        else
        {
            g_gpio_chip_initialized = true;
        }
    }
}


void gpio_chip_access_close(void)
{
    if (g_gpio_chip_initialized)
    {
        gpiod_chip_close(gp_rpi5_chip);
        g_gpio_chip_initialized = false;
    }
}


void gpio_input_set_falling_edge_event(rpi5_gpio_e gpio)
{
    int flags = GPIOD_LINE_REQUEST_FLAG_BIAS_PULL_UP;
    int ret = gpiod_line_request_falling_edge_events_flags(g_gpio_config_rpi5_sport[gpio].p_line,"consumer", flags);
    if (ret < 0)
    {
        while (1);
    }

}


void gpio_clear_all_latched_events(rpi5_gpio_e gpio)
{
    while (1)
    {
        struct timespec zero = {0,0};
        int r = gpiod_line_event_wait(g_gpio_config_rpi5_sport[gpio].p_line, &zero);
        if(r < 0) 
        {
            perror("event_wait(drain)");
            break;
        }
        if(r == 0)
        {
            break;
        }
        struct gpiod_line_event ev;
        if (gpiod_line_event_read(g_gpio_config_rpi5_sport[gpio].p_line, &ev) < 0)
        {
            if (errno == EAGAIN)
            {
                break;
            }
            perror("event_read(drain)");
            break;
        }
    }
}


bool gpio_falling_edge_event_detected(rpi5_gpio_e gpio)
{
    bool return_value = false;    
    struct gpiod_line_event ev;
    int rr = 0;
    // do 
    // {
        rr = gpiod_line_event_read(g_gpio_config_rpi5_sport[gpio].p_line, &ev);
        
    // } while ((rr < 0) && errno == EINTR);
    
    if (rr == 0)
    {
        if (ev.event_type == GPIOD_LINE_EVENT_FALLING_EDGE)
        {
            return_value = true;
        }
    }
    // else
    // {
    //     printf("ERROR !!!!!!!!");
    //     return_value = false;;
    // }
    return return_value;
    // struct gpiod_line_event event;
    // int ret = gpiod_line_event_wait(g_gpio_config_rpi5_sport[gpio].p_line, NULL);
    // if (ret > 0)
    // {
    //     gpiod_line_event_read(g_gpio_config_rpi5_sport[gpio].p_line, &event);
    //     if (event.event_type == GPIOD_LINE_EVENT_FALLING_EDGE)
    //     {
    //         return_value = true;
    //     }
    // }
    // return return_value;
}


gpio_input_level_setting_e gpio_input_read_lvl(rpi5_gpio_e gpio)
{
    gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);

    if (gpiod_line_request_input(g_gpio_config_rpi5_sport[gpio].p_line, "GPIO" + gpio) < 0)
    {
        perror("Failed to request GPIO line");
        gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
        gpiod_chip_close(gp_rpi5_chip);
    }
    int ret_val = gpiod_line_get_value(g_gpio_config_rpi5_sport[gpio].p_line);
    return ret_val;
}


bool gpio_input_is_low(rpi5_gpio_e gpio)
{
    return (gpio_input_read_lvl(gpio) == GPIO_INTPUT_LEVEL_LOW) ? true : false;
}


bool gpio_input_is_high(rpi5_gpio_e gpio)
{
    return !gpio_input_is_low(gpio);
}


void gpio_output_set_lvl(rpi5_gpio_e gpio, gpio_output_level_setting_e lvl)
{
    gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
    // delay?
    if (gpiod_line_request_output(g_gpio_config_rpi5_sport[gpio].p_line, "GPIO" + gpio, 0) < 0)
    {
        perror("Failed to request GPIO line");
        gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
        gpiod_chip_close(gp_rpi5_chip);
    }
    uint8_t lvl_val = (lvl == GPIO_OUTPUT_LEVEL_LOW) ? 0:1;
    if (gpiod_line_set_value(g_gpio_config_rpi5_sport[gpio].p_line, lvl_val) < 0)
    {
        perror("Failed to set GPIO line value");
        gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
        gpiod_chip_close(gp_rpi5_chip);
    }
}


void gpio_output_high(rpi5_gpio_e gpio)
{
    gpio_output_set_lvl(gpio, GPIO_OUTPUT_LEVEL_HIGH);
}


void gpio_output_low(rpi5_gpio_e gpio)
{
    gpio_output_set_lvl(gpio, GPIO_OUTPUT_LEVEL_LOW);
}


bool g_gpio_line_initialized = false;
void gpio_line_deinit(void)
{
    if (g_gpio_line_initialized)
    {
        for (rpi5_gpio_e gpio = RPI5_GPIO_FIRST; gpio < NUM_RPI5_GPIO; gpio = gpio + 1)
        {
            switch (g_gpio_config_rpi5_sport[gpio].in_out)
            {
                case GPIO_SETTING_OUTPUT:
                    gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
                break;
            }
        }
        g_gpio_line_initialized = false;
    }
}


void gpio_line_init(void)
{
    if (!g_gpio_line_initialized)
    {
    
        // NEED TO CALL gpio_chip_access first!
        // open up all gpio lines
        for (rpi5_gpio_e gpio = RPI5_GPIO_FIRST; gpio < NUM_RPI5_GPIO; gpio = gpio + 1)
        {
            switch (g_gpio_config_rpi5_sport[gpio].in_out)
            {
                case GPIO_SETTING_INPUT:
                case GPIO_SETTING_OUTPUT:

                    // gpiod_chip_get_line(gp_rpi5_chip, gpio);

                    g_gpio_config_rpi5_sport[gpio].p_line = gpiod_chip_get_line(gp_rpi5_chip, gpio);
                    if (!g_gpio_config_rpi5_sport[gpio].p_line)
                    {
                        printf("Failed to get GPIO line");
                        gpiod_chip_close(gp_rpi5_chip);
                    }
                break;
                case GPIO_SETTING_PERIPHERAL:
                case GPIO_SETTING_NO_SETTING:
                break;
            }
            switch (g_gpio_config_rpi5_sport[gpio].in_out)
            {
                case GPIO_SETTING_INPUT:
                    // if (gpiod_line_request_input(g_gpio_config_rpi5_sport[gpio].p_line, "GPIO" + gpio) < 0)
                    // {
                    //     perror("Failed to request GPIO line");
                    //     gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
                    //     gpiod_chip_close(gp_rpi5_chip);
                    // }                
                break;
                case GPIO_SETTING_OUTPUT:
                    // if (gpiod_line_request_output(g_gpio_config_rpi5_sport[gpio].p_line, "GPIO" + gpio, 0) < 0)
                    // {
                    //     perror("Failed to request GPIO line");
                    //     gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
                    //     gpiod_chip_close(gp_rpi5_chip);
                    // }
                    // uint8_t lvl = (g_gpio_config_rpi5_sport[gpio].lvl == GPIO_OUTPUT_LEVEL_LOW) ? 0:1;
                    // if (gpiod_line_set_value(g_gpio_config_rpi5_sport[gpio].p_line, lvl) < 0)
                    // {
                    //     perror("Failed to set GPIO line value");
                    //     gpiod_line_release(g_gpio_config_rpi5_sport[gpio].p_line);
                    //     gpiod_chip_close(gp_rpi5_chip);
                    // }
                break;
                case GPIO_SETTING_PERIPHERAL:
                break;
                case GPIO_SETTING_NO_SETTING:
                break;
            }  
        }
        g_gpio_line_initialized = true;                         
    }
}


