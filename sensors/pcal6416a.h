
#if !defined(PCAL6416A_H)

#include <stdint.h>
#include <stdbool.h>

#define PCAL6416A_H

typedef enum
{
    PCAL6416A_REGISTER_SENSED_INPUT_PIN_LEVEL = 0,
    PCAL6416A_REGISTER_OUTPUT_PIN_LEVEL = 2,
    PCAL6416A_REGISTOR_POLARITY_INVERSION = 4,
    PCAL6416A_REGISTER_CONFIG_INPUT_OUTPUT = 6,
    PCAL6416A_REGISTER_OUTPUT_DRIVE_STRENGTH_0 = 0x40,
    PCAL6416A_REGISTER_OUTPUT_DRIVE_STRENGTH_1 = 0x42,
    PCAL6416A_REGISTER_INPUT_LATCH = 0x44,
    PCAL6416A_REGISTER_PULL_ENABLE = 0x46,
    PCAL6416A_REGISTER_PULL_SELECT = 0x48,
    PCAL6416A_REGISTER_INTERRUPT_MASK = 0x4A,
    PCAL6416A_REGISTER_INTERRUPT_STATUS = 0x4C,
    PCAL6416A_REGISTER_OUTPUT_PORT_CONFIG = 0x4F
} pcal6416a_register_e;


typedef enum
{
    PCAL6416A_PORT_0_PIN_0,
    PCAL6416A_PORT_0_PIN_1,
    PCAL6416A_PORT_0_PIN_2,
    PCAL6416A_PORT_0_PIN_3,
    PCAL6416A_PORT_0_PIN_4,
    PCAL6416A_PORT_0_PIN_5,
    PCAL6416A_PORT_0_PIN_6,
    PCAL6416A_PORT_0_PIN_7,
    PCAL6416A_PORT_1_PIN_0,
    PCAL6416A_PORT_1_PIN_1,
    PCAL6416A_PORT_1_PIN_2,
    PCAL6416A_PORT_1_PIN_3,
    PCAL6416A_PORT_1_PIN_4,
    PCAL6416A_PORT_1_PIN_5,
    PCAL6416A_PORT_1_PIN_6,
    PCAL6416A_PORT_1_PIN_7,
    NUM_PCAL6416A_PINS
} pcal6416a_pins_e;


typedef enum
{
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_0   = PCAL6416A_PORT_0_PIN_0,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_1   = PCAL6416A_PORT_0_PIN_1,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_2   = PCAL6416A_PORT_0_PIN_2,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_3   = PCAL6416A_PORT_0_PIN_3,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_4   = PCAL6416A_PORT_0_PIN_4,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_5   = PCAL6416A_PORT_0_PIN_5,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_6   = PCAL6416A_PORT_0_PIN_6,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_7   = PCAL6416A_PORT_0_PIN_7,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_8   = PCAL6416A_PORT_1_PIN_0,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_9   = PCAL6416A_PORT_1_PIN_1,
    PCAL6416A_RPI5_SPORT_SOUND_TRIG_10  = PCAL6416A_PORT_1_PIN_2,
    PCAL6416A_RPI5_SPORT_SOUND_VOL_DOWN = PCAL6416A_PORT_1_PIN_3,
    PCAL6416A_RPI5_SPORT_SOUND_VOL_UP   = PCAL6416A_PORT_1_PIN_4,
    PCAL6416A_RPI5_SPORT_SOUND_RESET_N  = PCAL6416A_PORT_1_PIN_5,
    PCAL6416A_RPI5_SPORT_NC1            = PCAL6416A_PORT_1_PIN_6,
    PCAL6416A_RPI5_SPORT_LED_OUT_1      = PCAL6416A_PORT_1_PIN_7,
    NUM_PCAL6416A_RPI5_SPORT_PINS,
    PCAL6416a_INVALID_PIN
} pcal6416a_rpi5_sport_e;

typedef enum
{
    PCAL6416a_PIN_INPUT,
    PCAL6416a_PIN_OUTPUT
} pcal6416a_pin_in_out_e;


typedef enum
{
    PCAL6416A_PIN_LVL_NO_SETTING,
    PCAL6416A_PIN_LVL_LOW,
    PCAL6416A_PIN_LVL_HIGH
} pcal6416a_pin_level_e;


typedef struct
{
    pcal6416a_pin_in_out_e  io_cfg;
    pcal6416a_pin_level_e   lvl;
} pcal6416a_pin_config_t;


void pcal6416a_reset_config(void);
void pcal6416a_init(void);
void pcal6416a_write_register(pcal6416a_register_e reg, unsigned char data);
void pcal6416a_write_register_pair(pcal6416a_register_e reg, unsigned char *data);
void pcal6416a_write_register_pair_uint16(pcal6416a_register_e reg, uint16_t data);
void pcal6416a_read_register_pair(pcal6416a_register_e reg, unsigned char *data);

bool pcal6416a_pin_is_input(pcal6416a_pins_e pin);
bool pcal6416a_pin_is_output(pcal6416a_pins_e pin);
bool pcal6416a_pin_sensed_level_is_high(pcal6416a_pins_e pin);
bool pcal6416a_pin_sensed_level_is_low(pcal6416a_pins_e pin);
bool pcal6416a_pin_output_setting_is_high(pcal6416a_pins_e pin);
bool pcal6416a_pin_output_setting_is_low(pcal6416a_pins_e pin);

void pcal6416a_set_output_low(pcal6416a_pins_e pin);
void pcal6416a_set_output_high(pcal6416a_pins_e pin);
void pcal6416a_set_output(pcal6416a_pins_e pin);

void pcal6416a_set_all_inputs(void);
void pcal6416a_set_input(pcal6416a_pins_e pin);
void pcal6416a_read_all_registers(uint8_t *data );
#endif

