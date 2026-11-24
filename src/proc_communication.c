// proc_communication.c

#include "proc_communication.h"
#include "task_door.h"

QueueHandle_t xRfidQueue         = NULL;
SemaphoreHandle_t xAuthSemaphore = NULL;
TimerHandle_t xDoorTimer         = NULL;


void vQueueInit(void){
	xRfidQueue = xQueueCreate(3, sizeof(uint8_t) * 4);
}

void vSemaphoreInit(void) {
	xAuthSemaphore = xSemaphoreCreateBinary();
}

void vTimersInit(void) {
	xDoorTimer = xTimerCreate(
    							"DoorTimer",
    							pdMS_TO_TICKS(1000),
    							pdFALSE, 
    							(void *) 123,
    							vDoorTimerCallback);
}
