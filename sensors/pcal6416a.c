

#include "i2c.h"
#include "pcal6416a.h"

pcal6416a_pin_config_t g_pcal6416a_pin_config[NUM_PCAL6416A_RPI5_SPORT_PINS] = 
{
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_0] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_1] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_2] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_3] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_4] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_5] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_6] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_7] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_8] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_9] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_10] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_VOL_UP] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    },
    [PCAL6416A_RPI5_SPORT_SOUND_RESET_N] = 
    {
        .io_cfg = PCAL6416a_PIN_INPUT,
        .lvl = PCAL6416A_PIN_LVL_NO_SETTING
    }, 
    [PCAL6416A_RPI5_SPORT_NC1] = 
    {
        .io_cfg = PCAL6416a_PIN_INPUT,
        .lvl = PCAL6416A_PIN_LVL_NO_SETTING
    },
    [PCAL6416A_RPI5_SPORT_LED_OUT_1] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_LOW
    }
};


void pcal6416a_read_register_pair(pcal6416a_register_e reg, unsigned char *data)
{
    i2c_read(0x20, (unsigned char)reg, data, 2);
}


void pcal6416a_write_register_pair(pcal6416a_register_e reg, unsigned char *data)
{
    i2c_write(0x20, (unsigned char)reg, data, 2);
}



void pcal6416a_set_output_low(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;
    // read the 2x registers... 
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_SENSED_OUTPUT_PIN_LEVEL, port_data);
    port_data[pin / 8] &= ~((unsigned char)1 << (pin % 8));
    pcal6416a_write_register_pair(PCAL6416A_REGISTER_SENSED_OUTPUT_PIN_LEVEL, port_data);
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_SENSED_OUTPUT_PIN_LEVEL, port_data);
}


void pcal6416a_set_output_high(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;
    // read the 2x registers... 
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_SENSED_OUTPUT_PIN_LEVEL, port_data);
    port_data[pin / 8] |= ((unsigned char)1 << (pin % 8));
    pcal6416a_write_register_pair(PCAL6416A_REGISTER_SENSED_OUTPUT_PIN_LEVEL, port_data);
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_SENSED_OUTPUT_PIN_LEVEL, port_data);
}


void pcal6416a_set_output(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;
    uint8_t index = (pin < 8) ? 0 : 1;
    // read the 2x registers... 
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
    port_data[index] &= ~((unsigned char)1 << (pin % 8));
    pcal6416a_write_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);

}


void pcal6416a_set_input(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;
    // read the 2x registers... 
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
    port_data[pin / 8] |= ((unsigned char)1 << (pin % 8));
    pcal6416a_write_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
}



