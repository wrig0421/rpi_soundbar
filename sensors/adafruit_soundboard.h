
# if !defined(ADAFRUIT_SOUNDBOARD_H)

#include <stdbool.h>
#include <stdint.h>
#include "pcal6416a.h"
#include "gpio.h"


typedef enum
{
    ADAFRUIT_SOUNDBOARD_MODE_INVALID,
    ADAFRUIT_SOUNDBOARD_MODE_PULSE_TRIGGER, // audio plays once for a pulse
    ADAFRUIT_SOUNDBOARD_MODE_HOLD_TRIGGER, // audio only played while held down
    // not adding support for the other two modes. 
} adafruit_soundboard_mode_e;


typedef struct
{
    bool                                in_use;
    rpi5_sport_e                        in_use_by;
    adafruit_soundboard_mode_e          mode;
} adafruit_soundboard_info_t;


void adafruit_soundboard_reset_sequence(void);
void adafruit_soundboard_volume_decrease_sequence(void);
void adafruit_soundboard_volume_increase_adjustment(void);
void adafruit_soundboard_volume_decrease_adjustment(void);

bool adafruit_soundboard_in_use(void);
void adafruit_soundboard_clear_tracking(void);
bool adafruit_sound_play_sound(pcal6416a_rpi5_sport_e pin, adafruit_soundboard_mode_e mode,
                               uint32_t active_time_ms);

void adafruit_sound_hold_trigger(pcal6416a_rpi5_sport_e pin);


void pcal6416a_soundboard_reset_sequence(void);
void pcal64164_soundboard_volume_increase_adjustment(void);
void pcal64164_soundboard_volume_decrease_adjustment(void);
void pcal6416a_soundboard_volume_decrease_sequence(void);

#endif