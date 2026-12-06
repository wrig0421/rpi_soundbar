
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>
#include <stdbool.h>
#include "projdefs.h"
#include "pcal6416a.h"
#include "gpio.h"

#include "adafruit_soundboard.h"


adafruit_soundboard_info_t g_adafruit_soundboard_info = 
{
    .in_use = false,
    .in_use_by = RPI5_SPORT_INVALID_PIN,
    .mode = ADAFRUIT_SOUNDBOARD_MODE_INVALID
};



void adafruit_soundboard_reset_sequence(void)
{
    pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_RESET_N);
    pcal6416a_set_output_low(PCAL6416A_RPI5_SPORT_SOUND_RESET_N);
    vTaskDelay(pdMS_TO_TICKS(500));
    pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_RESET_N);
    vTaskDelay(pdMS_TO_TICKS(500));
    pcal6416a_set_input(PCAL6416A_RPI5_SPORT_SOUND_RESET_N);
}


void adafruit_soundboard_volume_decrease_sequence(void)
{
    pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
    for (uint8_t iii = 0; iii < 40; iii++)
    {
        pcal6416a_set_output_low(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
        vTaskDelay(pdMS_TO_TICKS(10));
        pcal6416a_set_input(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    pcal6416a_set_input(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
}

#define PCAL6416A_SOUNDBOARD_AMOUNT_TO_ADJUST_VOLUME_BY     120
void adafruit_soundboard_volume_increase_adjustment(void)
{
    for (uint8_t iii = 0; iii < PCAL6416A_SOUNDBOARD_AMOUNT_TO_ADJUST_VOLUME_BY; iii++)
    {
        pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_VOL_UP);
        pcal6416a_set_output_low(PCAL6416A_RPI5_SPORT_SOUND_VOL_UP);
        vTaskDelay(pdMS_TO_TICKS(10));
        pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_VOL_UP);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}


void adafruit_soundboard_volume_decrease_adjustment(void)
{
    pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
    for (uint8_t iii = 0; iii < PCAL6416A_SOUNDBOARD_AMOUNT_TO_ADJUST_VOLUME_BY; iii++)
    {
        pcal6416a_set_output_low(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
        vTaskDelay(pdMS_TO_TICKS(10));
        pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}



bool adafruit_soundboard_in_use(void)
{
    // ACT pin low when soundboard is in use. 
    return gpio_input_is_low(RPI5_SPORT_ADAFRUIT_ACT);
}


void adafruit_soundboard_clear_tracking(void)
{
    g_adafruit_soundboard_info.in_use = false;
    g_adafruit_soundboard_info.in_use_by = RPI5_SPORT_INVALID_PIN;
    g_adafruit_soundboard_info.mode = ADAFRUIT_SOUNDBOARD_MODE_INVALID;
}
//  PCAL6416A_RPI5_SPORT_SOUND_TRIG_0   = PCAL6416A_PORT_0_PIN_0,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_1   = PCAL6416A_PORT_0_PIN_1,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_2   = PCAL6416A_PORT_0_PIN_2,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_3   = PCAL6416A_PORT_0_PIN_3,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_4   = PCAL6416A_PORT_0_PIN_4,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_5   = PCAL6416A_PORT_0_PIN_5,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_6   = PCAL6416A_PORT_0_PIN_6,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_7   = PCAL6416A_PORT_0_PIN_7,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_8   = PCAL6416A_PORT_1_PIN_0,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_9   = PCAL6416A_PORT_1_PIN_1,
//     PCAL6416A_RPI5_SPORT_SOUND_TRIG_10

bool adafruit_sound_play_sound(pcal6416a_rpi5_sport_e pin, adafruit_soundboard_mode_e mode,
                               uint32_t active_time_ms)
{
    bool return_val = true;
    if (adafruit_soundboard_in_use())
    {
        // sound is active... return!
        return_val = false;
    }
    else
    {
        switch (pin)
        {
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_0:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_1:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_2:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_3:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_4:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_5:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_6:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_7:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_8:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_9:
            case PCAL6416A_RPI5_SPORT_SOUND_TRIG_10:
                break;
            default:
                // invalid pin
                return_val = false;
            break;
        }
        if (return_val)
        {
            switch (mode)
            {
                case ADAFRUIT_SOUNDBOARD_MODE_PULSE_TRIGGER:
                    // check if already active
                    //   both pin and chip!
                    pcal6416a_set_output_low(pin);
                    vTaskDelay(pdMS_TO_TICKS(200));
                    pcal6416a_set_output_high(pin);

                    g_adafruit_soundboard_info.in_use = true;
                    g_adafruit_soundboard_info.in_use_by = pin;
                    g_adafruit_soundboard_info.mode = ADAFRUIT_SOUNDBOARD_MODE_PULSE_TRIGGER;
                break;
                case ADAFRUIT_SOUNDBOARD_MODE_HOLD_TRIGGER:
                    // check if already active
                    //   both pin and chip!
                    pcal6416a_set_output_low(pin);
                    vTaskDelay(pdMS_TO_TICKS(active_time_ms));
                    pcal6416a_set_output_high(pin);

                    g_adafruit_soundboard_info.in_use = true;
                    g_adafruit_soundboard_info.in_use_by = pin;
                    g_adafruit_soundboard_info.mode = ADAFRUIT_SOUNDBOARD_MODE_HOLD_TRIGGER;
                break;
                default:
                    return_val = false;
                break;
            }
        }
    }
    return return_val;
}


void adafruit_sound_hold_trigger(pcal6416a_rpi5_sport_e pin)
{
    switch (pin)
    {
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_0:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_1:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_2:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_3:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_4:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_5:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_6:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_7:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_8:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_9:
        case PCAL6416A_RPI5_SPORT_SOUND_TRIG_10:
            // check if already active
            //   both pin and chip!
            pcal6416a_set_output_low(pin);
            vTaskDelay(pdMS_TO_TICKS(200));
            pcal6416a_set_output_high(pin);

            g_adafruit_soundboard_info.in_use = true;
            g_adafruit_soundboard_info.in_use_by = pin;
            g_adafruit_soundboard_info.mode = ADAFRUIT_SOUNDBOARD_MODE_PULSE_TRIGGER;
        break;
        default:
        break;
    }
}