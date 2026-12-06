
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "i2c.h"
#include "pcal6416a.h"

pcal6416a_pin_config_t g_pcal6416a_pin_config[NUM_PCAL6416A_RPI5_SPORT_PINS] = 
{
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_0] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_1] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_2] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_3] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_4] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_5] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_6] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_7] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_8] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_9] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
    },
    [PCAL6416A_RPI5_SPORT_SOUND_TRIG_10] = 
    {
        .io_cfg = PCAL6416a_PIN_OUTPUT,
        .lvl = PCAL6416A_PIN_LVL_HIGH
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


void pcal6416a_reset_config(void)
{
    // setup with datasheet config... 
    // reg 0, 1 are READ ONLY!
    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, UINT16_MAX);

    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTOR_POLARITY_INVERSION, 0);

    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, UINT16_MAX); // all set to inputs!

    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_OUTPUT_DRIVE_STRENGTH_0, UINT16_MAX);
    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_OUTPUT_DRIVE_STRENGTH_1, UINT16_MAX);

    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_INPUT_LATCH, 0);
    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_PULL_ENABLE, 0);
    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_PULL_SELECT, UINT16_MAX);

    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_INTERRUPT_MASK, UINT16_MAX);
    // pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_INTERRUPT_STATUS, 0); // read-only

    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_OUTPUT_PORT_CONFIG, 0); // push-pull
}


void pcal6416a_init(void)
{
    // set up output push-pull port configuration FOR BOTH PORTS!
    pcal6416a_write_register(PCAL6416A_REGISTER_OUTPUT_PORT_CONFIG, 0x0);
    // set all pins on ports as outputs!
    pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, 0);
    // all pins high initially!
    // pcal6416a_write_register_pair_uint16(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, UINT16_MAX);
}


void pcal6416a_write_register(pcal6416a_register_e reg, unsigned char data)
{
    i2c_write(0x20, (unsigned char)reg, &data, 1);
}


void pcal6416a_write_register_pair(pcal6416a_register_e reg, unsigned char *data)
{
    i2c_write(0x20, (unsigned char)reg, data, 2);
}


void pcal6416a_write_register_pair_uint16(pcal6416a_register_e reg, uint16_t data)
{
    uint8_t data_uint8[2] = {((uint16_t)(data & 0xFF00)) >> 8, (data & 0x00FF)};
    i2c_write(0x20, (unsigned char)reg, data_uint8, 2);
}


void pcal6416a_read_register_pair(pcal6416a_register_e reg, unsigned char *data)
{
    i2c_read(0x20, (unsigned char)reg, data, 2);
}





bool pcal6416a_pin_is_input(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
    return (port_data[pin / 8] & (1 << (pin % 8))) ? true : false;
}


bool pcal6416a_pin_is_output(pcal6416a_pins_e pin)
{
    return (!pcal6416a_pin_is_input(pin));
}


bool pcal6416a_pin_sensed_level_is_high(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    // read the sensed pin value
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_SENSED_INPUT_PIN_LEVEL, port_data);
    return ((port_data[pin / 8]) & (1 << (pin % 8))) ? true: false;
}


bool pcal6416a_pin_sensed_level_is_low(pcal6416a_pins_e pin)
{
    return !pcal6416a_pin_sensed_level_is_high(pin);
}


bool pcal6416a_pin_output_setting_is_high(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    // read the sensed pin value
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, port_data);
    return ((port_data[pin / 8]) & (1 << (pin % 8))) ? true: false;
}


bool pcal6416a_pin_output_setting_is_low(pcal6416a_pins_e pin)
{
    return !pcal6416a_pin_output_setting_is_high(pin);
}


void pcal6416a_set_output_low(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;

    // check if the pin is actually an output first
    if (!pcal6416a_pin_is_output(pin))
    {
        pcal6416a_set_output(pin);
    }

    // check if the output setting or sensed level is high!
    if (pcal6416a_pin_output_setting_is_high(pin) || pcal6416a_pin_sensed_level_is_high(pin))
    {
        pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, port_data);
        port_data[pin / 8] &= ~((unsigned char)1 << (pin % 8));
        pcal6416a_write_register_pair(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, port_data);
    }
}


void pcal6416a_set_output_high(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;
    // check if the pin is actually an output first
    if (!pcal6416a_pin_is_output(pin))
    {
        pcal6416a_set_output(pin);
    }
    // check if the output setting or sensed level is low!
    if (pcal6416a_pin_output_setting_is_low(pin) || pcal6416a_pin_sensed_level_is_low(pin))
    {
        pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, port_data);
        port_data[pin / 8] |= ((unsigned char)1 << (pin % 8));
        pcal6416a_write_register_pair(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, port_data);
    }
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
}


void pcal6416a_set_all_inputs(void)
{
    unsigned char port_data[2] = {0, 0};
    port_data[0] = 0xff;
    port_data[1] = 0xff;

    pcal6416a_write_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data); 
}


void pcal6416a_set_input(pcal6416a_pins_e pin)
{
    unsigned char port_data[2] = {0, 0};
    unsigned char port_val_modified = 0;
    unsigned char mask = 1;
    uint8_t index = (pin < 8) ? 0 : 1;
    // read the 2x registers... 
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
    port_data[index] |= ((unsigned char)1 << (pin % 8));
    pcal6416a_write_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, port_data);
}

   
void pcal6416a_read_all_registers(uint8_t *data )
{
    uint8_t index = 0;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_SENSED_INPUT_PIN_LEVEL, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTOR_POLARITY_INVERSION, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_DRIVE_STRENGTH_0, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_DRIVE_STRENGTH_1, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_INPUT_LATCH, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_PULL_ENABLE, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_PULL_SELECT, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_INTERRUPT_MASK, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_INTERRUPT_STATUS, data + index);
    index += 2;
    pcal6416a_read_register_pair(PCAL6416A_REGISTER_OUTPUT_PORT_CONFIG, data + index);



}

