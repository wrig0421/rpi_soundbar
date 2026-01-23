
#include "FreeRTOS.h"
#include "task.h"
#include "gpio.h"
#include "task_notify.h"
#include "task_create.h"
#include "task_siren_light.h"
#include "pcal6416a.h"
#include "i2c.h"
#include "adafruit_soundboard.h"
#include "task_adafruit_soundboard.h"


uint16_t g_task_adafruit_soundboard_count = 0;
extern TaskHandle_t g_siren_light_task_handle;
uint8_t g_pcal6416a_register_contents[24] = {0};
bool g_adafruit_soundboard_in_use = false;
void task_adafruit_soundboard(void *argument)
{
    // this task handles both soundboad and the speaker [soundbar]
    BaseType_t b_task_notify_ret_val = pdFALSE;
    uint32_t notification_value = 0;
    uint32_t entry_notification_value = 0;
    pcal6416a_rpi5_sport_e pcal6416a_pin = PCAL6416a_INVALID_PIN;
    bool first_pass = true;
    // kill speaker and adafruit soundboard power!
    gpio_output_low(RPI5_SPORT_SPEAKER_CTRL);
    // vTaskDelay(pdMS_TO_TICKS(200));
    gpio_output_low(RPI5_SPORT_ADAFRUIT_PWR_EN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    // enable adafruit soundboard power and then speaker
    gpio_output_high(RPI5_SPORT_ADAFRUIT_PWR_EN);
    vTaskDelay(pdMS_TO_TICKS(500));
    gpio_output_low(RPI5_SPORT_LIGHT_CTRL);
    gpio_output_high(RPI5_SPORT_SPEAKER_CTRL);
    vTaskDelay(pdMS_TO_TICKS(200));
    pcal6416a_reset_config();
    pcal6416a_read_all_registers(g_pcal6416a_register_contents);
    // pcal6416a_init();
    // pcal6416a_read_all_registers(g_pcal6416a_register_contents);
    adafruit_soundboard_reset_sequence();
    pcal6416a_read_all_registers(g_pcal6416a_register_contents);
    // the function below will set a volume low for the "white noise background"
    adafruit_soundboard_volume_decrease_sequence();
    pcal6416a_read_all_registers(g_pcal6416a_register_contents);
    // all sound adjustment will be from this base value.. 
    // Need to have "low volume" for the noise 
    // high volume for the horn 

    // start playing the white noise sound

    while (1)
    {
        pcal6416a_set_output_low(PCAL6416A_RPI5_SPORT_SOUND_TRIG_3);
        pcal6416a_read_all_registers(g_pcal6416a_register_contents);
        do 
        {
            xTaskNotifyWait(0, UINT32_MAX, &notification_value, portMAX_DELAY);
        } while (!(notification_value & TASK_NOTIFY_SOUNDBOARD_ON));
        pcal6416a_set_input(PCAL6416A_RPI5_SPORT_SOUND_TRIG_3);
        // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_3);
        while (adafruit_soundboard_in_use());
        g_adafruit_soundboard_in_use = adafruit_soundboard_in_use();
        pcal6416a_read_all_registers(g_pcal6416a_register_contents);
        vTaskDelay(pdMS_TO_TICKS(250));
        adafruit_soundboard_volume_increase_adjustment();
        if (notification_value & TASK_NOTIFY_SOUNDBOARD_ON)
        {
            switch (notification_value & 0b1111111111)
            {
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_0:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_0;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_1:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_1;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_2:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_2;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_3:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_3;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_4:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_4;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_5:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_5;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_6:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_6;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_7:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_7;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_8:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_8;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_9:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_9;
                break;
                case TASK_NOTIFY_SOUNDBOARD_TRIGGER_10:
                    pcal6416a_pin = PCAL6416A_RPI5_SPORT_SOUND_TRIG_10;
                break;
                default:
                break;
            }
            // pcal6416a_set_output(pcal6416a_pin);
            // pcal6416a_read_all_registers(g_pcal6416a_register_contents);
            // pcal6416a_set_output_high(pcal6416a_pin);
            // pcal6416a_read_all_registers(g_pcal6416a_register_contents);
            vTaskDelay(pdMS_TO_TICKS(250));

            pcal6416a_set_output_low(pcal6416a_pin);
            vTaskDelay(pdMS_TO_TICKS(1000));
            while (!adafruit_soundboard_in_use());

            pcal6416a_read_all_registers(g_pcal6416a_register_contents);
            g_task_adafruit_soundboard_count++;
            xTaskNotify(g_siren_light_task_handle, TASK_NOTIFY_SIREN_ON, eSetBits);
            // wait until the button is pressed again
            do 
            {
                 xTaskNotifyWait(0, UINT32_MAX, &notification_value, portMAX_DELAY);
            } while (!(notification_value & TASK_NOTIFY_SOUNDBOARD_OFF));
            pcal6416a_set_input(pcal6416a_pin); // stop the sound. 
            while (adafruit_soundboard_in_use());
            pcal6416a_read_all_registers(g_pcal6416a_register_contents);
            adafruit_soundboard_volume_decrease_adjustment();
            // decrease volume
            // next iteration plays white noise sound
        }
        // else if (notification_value & TASK_NOTIFY_SOUNDBOARD_OFF)
        // {
            // gpio_output_low(RPI5_SPORT_ADAFRUIT_PWR_EN);
            
            // // kill all pcal chips
            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_0);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_0);
            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_1);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_1);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_2);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_2);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_3);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_3);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_4);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_4);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_5);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_5);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_6);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_6);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_7);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_7);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_8);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_8);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_9);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_9);

            // pcal6416a_set_output_high(PCAL6416A_RPI5_SPORT_SOUND_TRIG_10);
            // pcal6416a_set_output(PCAL6416A_RPI5_SPORT_SOUND_TRIG_10);

        // }
    }
}
