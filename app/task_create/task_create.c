#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <time.h>

#include "FreeRTOSConfig.h"
#include "test_task.h"
#include "task_button_press.h"
#include "task_button_press_enable.h"
#include "task_button_press_disable.h"
#include "task_siren_light.h"
#include "task_adafruit_soundboard.h"
#include "pcal6416a.h"
#include "gpio.h"
#include "i2c.h"
#include "task_create.h"

#define TASK_CREATE_STACK_SIZE_STANDARD (2 * configMINIMAL_STACK_SIZE)

TaskHandle_t g_test_task_handle;
StaticTask_t g_test_task_buffer;
StackType_t g_test_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];

TaskHandle_t g_button_press_a_c_task_handle;
StaticTask_t g_button_press_a_c_task_buffer;
StackType_t g_button_press_a_c_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];

TaskHandle_t g_button_press_b_d_task_handle;
StaticTask_t g_button_press_b_d_task_buffer;
StackType_t g_button_press_b_d_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];

TaskHandle_t g_adafruit_soundboard_task_handle;
StaticTask_t g_adafruit_soundboard_task_buffer;
StackType_t g_adafruit_soundboard_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];

TaskHandle_t g_siren_light_task_handle;
StaticTask_t g_siren_light_task_buffer;
StackType_t g_siren_light_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];


void task_create(void)
{



    gpio_chip_access();
    gpio_line_init();
    i2c_init();

    // g_test_task_handle = xTaskCreateStatic(test_task, "test_task", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_test_task_stack, &g_test_task_buffer);
    g_button_press_a_c_task_handle = xTaskCreateStatic(task_button_press_enable, "task_button_press_enable", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_button_press_a_c_task_stack, &g_button_press_a_c_task_buffer);
    g_button_press_b_d_task_handle = xTaskCreateStatic(task_button_press_disable, "task_button_press_disable", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_button_press_b_d_task_stack, &g_button_press_b_d_task_buffer);
    g_adafruit_soundboard_task_handle = xTaskCreateStatic(task_adafruit_soundboard, "task_adafruit_soundboard", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_adafruit_soundboard_task_stack, &g_adafruit_soundboard_task_buffer);
    g_siren_light_task_handle = xTaskCreateStatic(task_siren_light, "task_siren_light", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_siren_light_task_stack, &g_siren_light_task_buffer);
}