
#if !defined(GPIO_H)
#define GPIO_H
#include <stdbool.h>

typedef enum
{
    RPI5_GPIO_FIRST = 0,
    RPI5_GPIO_0 = RPI5_GPIO_FIRST,
    RPI5_GPIO_1,
    RPI5_GPIO_2,
    RPI5_GPIO_3,
    RPI5_GPIO_4,
    RPI5_GPIO_5,
    RPI5_GPIO_6,
    RPI5_GPIO_7,
    RPI5_GPIO_8,
    RPI5_GPIO_9,
    RPI5_GPIO_10,
    RPI5_GPIO_11,
    RPI5_GPIO_12,
    RPI5_GPIO_13,
    RPI5_GPIO_14,
    RPI5_GPIO_15,
    RPI5_GPIO_16,
    RPI5_GPIO_17,
    RPI5_GPIO_18,
    RPI5_GPIO_19,
    RPI5_GPIO_20,
    RPI5_GPIO_21,
    RPI5_GPIO_22,
    RPI5_GPIO_23,
    RPI5_GPIO_24,
    RPI5_GPIO_25,
    RPI5_GPIO_26,
    RPI5_GPIO_27,
    // RPI5_GPIO_28,
    // RPI5_GPIO_29,
    // RPI5_GPIO_30,
    // RPI5_GPIO_31,
    // RPI5_GPIO_32,
    NUM_RPI5_GPIO
} rpi5_gpio_e;


typedef enum
{
    RPI5_SPORT_BUZZER_OUT           = RPI5_GPIO_0,
    RPI5_SPORT_LED_OUT_2            = RPI5_GPIO_1,
    RPI5_SPORT_SDA                  = RPI5_GPIO_2,
    RPI5_SPORT_SCL                  = RPI5_GPIO_3,
    RPI5_SPORT_PI_MATRIX_OE         = RPI5_GPIO_4,
    RPI5_SPORT_PI_MATRIX_R1         = RPI5_GPIO_5,
    RPI5_SPORT_PI_MATRIX_B1         = RPI5_GPIO_6,
    RPI5_SPORT_WKUP1                = RPI5_GPIO_7,
    RPI5_SPORT_ADAFRUIT_PWR_EN      = RPI5_GPIO_8,
    RPI5_SPORT_RTC_INTERRUPT        = RPI5_GPIO_9,
    RPI5_SPORT_WKUP2                = RPI5_GPIO_10,
    RPI5_SPORT_LIGHT_CTRL           = RPI5_GPIO_11,
    RPI5_SPORT_PI_MATRIX_R2         = RPI5_GPIO_12,
    RPI5_SPORT_PI_MATRIX_G1         = RPI5_GPIO_13,
    RPI5_SPORT_PI_UART_TX           = RPI5_GPIO_14,
    RPI5_SPORT_PI_UART_RX           = RPI5_GPIO_15,
    RPI5_SPORT_PI_MATRIX_G2         = RPI5_GPIO_16,
    RPI5_SPORT_PI_MATRIX_CLK        = RPI5_GPIO_17,
    RPI5_SPORT_PWM0                 = RPI5_GPIO_18,
    RPI5_SPORT_SPEAKER_CTRL         = RPI5_GPIO_19,
    RPI5_SPORT_PI_MATRIX_D          = RPI5_GPIO_20,
    RPI5_SPORT_PI_MATRIX_LAT        = RPI5_GPIO_21,
    RPI5_SPORT_PI_MATRIX_A          = RPI5_GPIO_22,
    RPI5_SPORT_PI_MATRIX_B2         = RPI5_GPIO_23,
    RPI5_SPORT_PI_MATRIX_E          = RPI5_GPIO_24,
    RPI5_SPORT_ADAFRUIT_ACT         = RPI5_GPIO_25,
    RPI5_SPORT_PI_MATRIX_B          = RPI5_GPIO_26,
    RPI5_SPORT_PI_MATRIX_C          = RPI5_GPIO_27,
    RPI5_SPORT_INVALID_PIN
} rpi5_sport_e;


typedef enum
{
    GPIO_SETTING_INPUT,
    GPIO_SETTING_OUTPUT,
    GPIO_SETTING_PERIPHERAL,
    GPIO_SETTING_NO_SETTING
} gpio_setting_e;


typedef enum
{
    GPIO_PULL_SETTING_NO_PULL,
    GPIO_PULL_SETTING_PULLUP,
    GPIO_PULL_SETTING_PULLDOWN
} gpio_pull_setting_e;


typedef enum
{
    GPIO_OUTPUT_LEVEL_NO_SETTING,
    GPIO_OUTPUT_LEVEL_LOW,
    GPIO_OUTPUT_LEVEL_HIGH
} gpio_output_level_setting_e;


typedef enum
{
    GPIO_INTPUT_LEVEL_LOW,
    GPIO_INPUT_LEVEL_HIGH,
    GPIO_INPUT_LEVEL_NO_SETTING,

} gpio_input_level_setting_e;


typedef enum
{
    GPIO_INTERRUPT_NO_SETTING,
    GPIO_INTERRUPT_EDGE_HIGH,
    GPIO_INTERRUPT_EDGE_LOW,
    GPIO_INTERRUPT_EDGE_BOTH,
    GPIO_INTERRUPT_LEVEL_HIGH,
    GPIO_INTERRUPT_LEVEL_LOW,
    GPIO_INTERRUPT_LEVEL_BOTH,
    NUM_GPIO_INTERRPT_SETTINGS
} gpio_interrupt_setting_e;


typedef struct 
{
    gpio_setting_e              in_out;
    gpio_pull_setting_e         pull;
    gpio_interrupt_setting_e    interrupt;
    gpio_output_level_setting_e lvl;
    struct gpiod_line           *p_line;
} gpio_config_t;


void gpio_clear_all_latched_events(rpi5_gpio_e gpio);
void gpio_chip_access(void);
void gpio_chip_access_close(void);
void gpio_input_set_falling_edge_event(rpi5_gpio_e gpio);
bool gpio_falling_edge_event_detected_blocking(rpi5_gpio_e gpio);
bool gpio_falling_edge_event_detected(rpi5_gpio_e gpio);
void gpio_output_set_lvl(rpi5_gpio_e gpio, gpio_output_level_setting_e lvl);
void gpio_output_high(rpi5_gpio_e gpio);
void gpio_output_low(rpi5_gpio_e gpio);
void gpio_line_deinit(void);
void gpio_line_init(void);
bool gpio_input_is_low(rpi5_gpio_e gpio);



#endif