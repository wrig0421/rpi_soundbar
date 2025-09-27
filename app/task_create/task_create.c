#include "FreeRTOS.h"
#include "task.h"

#include "FreeRTOSConfig.h"
#include "test_task.h"
#include "task_button_press.h"
#include "task_create.h"

#define TASK_CREATE_STACK_SIZE_STANDARD (2 * configMINIMAL_STACK_SIZE)

TaskHandle_t g_test_task_handle;
StaticTask_t g_test_task_buffer;
StackType_t g_test_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];

TaskHandle_t g_button_press_task_handle;
StaticTask_t g_button_press_task_buffer;
StackType_t g_button_press_task_stack[TASK_CREATE_STACK_SIZE_STANDARD];

void task_create(void)
{
    // g_test_task_handle = xTaskCreateStatic(test_task, "test_task", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_test_task_stack, &g_test_task_buffer);
    g_button_press_task_handle = xTaskCreateStatic(task_button_press, "task_button_press", TASK_CREATE_STACK_SIZE_STANDARD, (void *)1, tskIDLE_PRIORITY, g_button_press_task_stack, &g_button_press_task_buffer);
}