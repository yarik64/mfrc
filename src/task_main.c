// task_main.c


#include "task_main.h"
#include "proc_communication.h"



void task_main(__unused void *params) {
/////////////////////////////////////////////////
/// start the led blinking //////////////////////
/////////////////////////////////////////////////
    xTaskCreate(
					task_blink_white,
					"BlinkThread",
					BLINK_TASK_STACK_SIZE,
					NULL,
					BLINK_TASK_PRIORITY,
					NULL);
    xTaskCreate(
					task_blink_red,
					"BlinkThread",
					BLINK_TASK_STACK_SIZE,
					NULL,
					BLINK_TASK_PRIORITY,
					NULL);
    xTaskCreate(
					task_blink_green,
					"BlinkThread",
					BLINK_TASK_STACK_SIZE,
					NULL,
					BLINK_TASK_PRIORITY,
					NULL);
/////////////////////////////////////////////////
/// start rfid listen ///////////////////////////
/////////////////////////////////////////////////
    xTaskCreate(
					task_rfid,
					"rfidLook",
					WORKER_TASK_STACK_SIZE,
					NULL,
					RFID_TASK_PRIORITY,
					NULL);

    xTaskCreate(
					task_auth,
					"authentification",
					WORKER_TASK_STACK_SIZE,
					NULL,
					RFID_TASK_PRIORITY,
					NULL);
    xTaskCreate(
					task_door,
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

