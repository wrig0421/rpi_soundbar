
#include <stdio.h>
#include <linux/i2c-dev.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#include "FreeRTOS.h"
#include "task.h"
#include <gpiod.h>
#include <unistd.h>
#include <stdint.h>
#include "task_create.h"


void vApplicationIRQHandler(void)
{

}

int main(int argc, char* argv[])
{
    task_create();
    vTaskStartScheduler();

    printf("hello world");
    printf("hello yo");
    return 0;
}
