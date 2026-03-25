// main_task.c


#include "main_task.h"

void main_task(__unused void *params) {
    // start the led blinking
    xTaskCreate(
					blink_task_white,
					"BlinkThread",
					BLINK_TASK_STACK_SIZE,
					NULL,
					BLINK_TASK_PRIORITY,
					NULL);

    xTaskCreate(
					blink_task_red,
					"BlinkThread",
					BLINK_TASK_STACK_SIZE,
					NULL,
					BLINK_TASK_PRIORITY,
					NULL);
    xTaskCreate(
					blink_task_green,
					"BlinkThread",
					BLINK_TASK_STACK_SIZE,
					NULL,
					BLINK_TASK_PRIORITY,
					NULL);
// start rfid looking
    xTaskCreate(
					rfid_task,
					"rfidLook",
					WORKER_TASK_STACK_SIZE,
					NULL,
					RFID_TASK_PRIORITY,
					NULL);

    int count = 0;
    while(true) {
        static int last_core_id = -1;
        if (portGET_CORE_ID() != last_core_id) {
            last_core_id = portGET_CORE_ID();
            printf("main task is on core %d\n", last_core_id);
        }
        printf("Hello from main task count=%u\n", count++);
        vTaskDelay(3000);
    }
}

