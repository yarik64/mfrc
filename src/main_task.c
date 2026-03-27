// main_task.c


#include "main_task.h"
#include "proc_communication.h"



void main_task(__unused void *params) {
/////////////////////////////////////////////////
/// start the led blinking //////////////////////
/////////////////////////////////////////////////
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
/////////////////////////////////////////////////
/// start rfid listen ///////////////////////////
/////////////////////////////////////////////////
    xTaskCreate(
					rfid_task,
					"rfidLook",
					WORKER_TASK_STACK_SIZE,
					NULL,
					RFID_TASK_PRIORITY,
					NULL);

    xTaskCreate(
					auth_task,
					"authentification",
					WORKER_TASK_STACK_SIZE,
					NULL,
					RFID_TASK_PRIORITY,
					NULL);
    xTaskCreate(
					door_task,
					"DoorControl",
					WORKER_TASK_STACK_SIZE,
					NULL,
					RFID_TASK_PRIORITY,
					NULL);
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
    int count = 0;
    for(;;) {
        printf("Hello from main task count=%u\n", count++);
        vTaskDelay(10000);
    }
}

