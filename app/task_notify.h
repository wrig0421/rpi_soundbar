

typedef enum
{
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_0        = (1 << 0),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_1        = (1 << 1),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_2        = (1 << 2),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_3        = (1 << 3),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_4        = (1 << 4),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_5        = (1 << 5),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_6        = (1 << 6),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_7        = (1 << 7),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_8        = (1 << 8),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_9        = (1 << 9),
    TASK_NOTIFY_SOUNDBOARD_TRIGGER_10       = (1 << 10),
    TASK_NOTIFY_SIREN_ON                    = (1 << 11),
    TASK_NOTIFY_SIREN_OFF                   = (1 << 12),
    TASK_NOTIFY_SOUNDBOARD_ON               = (1 << 13),
    TASK_NOTIFY_SOUNDBOARD_OFF              = (1 << 14),
    // DO NOT ADD ANY MORE BEFORE TRIGGER_0
} task_notify_e;



void task_create(void);